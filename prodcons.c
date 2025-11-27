#include "common.h"

#define BUF_SIZE 50
#define PRODUCE_COUNT 100

typedef struct {
    int buffer[BUF_SIZE];
    int in;              // индекс записи
    int out_console;     // индекс чтения консоли
    int out_file;        // индекс чтения файла
    pthread_mutex_t mutex;
} shared_buf_t;

shared_buf_t* buf;

// Имена семафоров (POSIX named semaphores)
const char* SEM_EMPTY_NAME = "/sem_empty_pc";
const char* SEM_FULL_CONSOLE_NAME = "/sem_full_console_pc";
const char* SEM_FULL_FILE_NAME = "/sem_full_file_pc";

sem_t *sem_empty, *sem_full_console, *sem_full_file;

// Производитель
void produce(void) {
    srand((unsigned int)time(NULL));
    for (int i = 0; i < PRODUCE_COUNT; i++) {
        sem_wait(sem_empty);

        pthread_mutex_lock(&buf->mutex);
        int val = rand() % 1000;
        buf->buffer[buf->in] = val;
        buf->in = (buf->in + 1) % BUF_SIZE;
        pthread_mutex_unlock(&buf->mutex);

        sem_post(sem_full_console);
        sem_post(sem_full_file);

        ms_sleep(50); // имитация работы
    }
}

// Консюмер: вывод в консоль
void consume_console(void) {
    for (int i = 0; i < PRODUCE_COUNT; i++) {
        sem_wait(sem_full_console);

        pthread_mutex_lock(&buf->mutex);
        int val = buf->buffer[buf->out_console];
        buf->out_console = (buf->out_console + 1) % BUF_SIZE;
        pthread_mutex_unlock(&buf->mutex);

        sem_post(sem_empty);

        printf("Console: %d\n", val);
        fflush(stdout);
    }
}

// Консюмер: вывод в файл
void consume_file(void) {
    FILE* f = fopen("/Users/jelaletdinseytjanov/Desktop/крипта/third/third/out.txt", "w");
    if (!f) { perror("fopen"); return; }

    for (int i = 0; i < PRODUCE_COUNT; i++) {
        sem_wait(sem_full_file);

        pthread_mutex_lock(&buf->mutex);
        int val = buf->buffer[buf->out_file];
        buf->out_file = (buf->out_file + 1) % BUF_SIZE;
        pthread_mutex_unlock(&buf->mutex);

        sem_post(sem_empty);

        fprintf(f, "%d\n", val);
    }

    fclose(f);
}

int main(void) {
    // Создаем разделяемую память
    int shm_fd = shm_open("/pc_shm", O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) { perror("shm_open"); exit(1); }
    ftruncate(shm_fd, sizeof(shared_buf_t));

    buf = mmap(NULL, sizeof(shared_buf_t),
               PROT_READ | PROT_WRITE,
               MAP_SHARED, shm_fd, 0);
    if (buf == MAP_FAILED) { perror("mmap"); exit(1); }

    // Инициализация буфера
    buf->in = buf->out_console = buf->out_file = 0;

    // Mutex для процессов
    pthread_mutexattr_t mattr;
    pthread_mutexattr_init(&mattr);
    pthread_mutexattr_setpshared(&mattr, PTHREAD_PROCESS_SHARED);
    pthread_mutex_init(&buf->mutex, &mattr);

    // POSIX named semaphores
    sem_unlink(SEM_EMPTY_NAME);
    sem_unlink(SEM_FULL_CONSOLE_NAME);
    sem_unlink(SEM_FULL_FILE_NAME);

    sem_empty = sem_open(SEM_EMPTY_NAME, O_CREAT, 0666, BUF_SIZE);
    sem_full_console = sem_open(SEM_FULL_CONSOLE_NAME, O_CREAT, 0666, 0);
    sem_full_file = sem_open(SEM_FULL_FILE_NAME, O_CREAT, 0666, 0);

    if (sem_empty == SEM_FAILED || sem_full_console == SEM_FAILED || sem_full_file == SEM_FAILED) {
        perror("sem_open");
        exit(1);
    }

    // Создание дочерних процессов
    pid_t p1 = fork();
    if (p1 == 0) { consume_console(); return 0; }

    pid_t p2 = fork();
    if (p2 == 0) { consume_file(); return 0; }

    // Производитель
    produce();

    // Ожидание дочерних процессов
    wait(NULL);
    wait(NULL);

    // Очистка ресурсов
    pthread_mutex_destroy(&buf->mutex);
    munmap(buf, sizeof(shared_buf_t));
    shm_unlink("/pc_shm");

    sem_close(sem_empty);
    sem_close(sem_full_console);
    sem_close(sem_full_file);
    sem_unlink(SEM_EMPTY_NAME);
    sem_unlink(SEM_FULL_CONSOLE_NAME);
    sem_unlink(SEM_FULL_FILE_NAME);

    return 0;
}
