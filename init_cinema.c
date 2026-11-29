#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <unistd.h>

#define SHM_NAME "/cinema_shm"
#define SEM_NAME "/cinema_sem"

typedef struct {
    int seats[50]; // Mng 50 gh: 0 = Trng, 1 =  t
} CinemaData;

int main() {
    // 1. To Shared Memory
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (fd == -1) { perror("shm_open"); exit(1); }
    ftruncate(fd, sizeof(CinemaData));
    CinemaData *cinema = mmap(NULL, sizeof(CinemaData), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    close(fd);

    // KhKhi to 50 gh u trng
    for (int i = 0; i < 50; i++) {
        cinema->seats[i] = 0;
    }

    // 2. To Semaphore ( kha)
    sem_t *sem = sem_open(SEM_NAME, O_CREAT, 0666, 1);
    if (sem == SEM_FAILED) { perror("sem_open"); exit(1); }
    sem_close(sem);

    printf("[He Thong] Da tao rap chieu phim voi 50 ghe trong. San sang dat ve!\n");
    return 0;
}
