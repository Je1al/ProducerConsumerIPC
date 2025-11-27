#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <errno.h>
#include <time.h>
#include <semaphore.h>
#include <signal.h>
#include <sys/wait.h>

// Функция сна в миллисекундах
static void ms_sleep(unsigned int ms) {
    usleep((useconds_t)ms * 1000);
}

#endif
