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
    int seats[50];
} CinemaData;

int main() {
    // 1. MM Shared Memory v Semaphore
    int fd = shm_open(SHM_NAME, O_RDWR, 0666);
    if (fd == -1) { perror("shm_open"); exit(1); }
    CinemaData *cinema = mmap(NULL, sizeof(CinemaData), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    close(fd);

    sem_t *sem = sem_open(SEM_NAME, 0);
    if (sem == SEM_FAILED) { perror("sem_open"); exit(1); }

    // 2. Nhp gh mun mua
    int seat_choice;
    printf("[Khach hang PID: %d] Nhap so ghe muon mua (1-50): ", getpid());
    scanf("%d", &seat_choice);
    seat_choice--; // a v index mng (0-49)

    if (seat_choice < 0 || seat_choice >= 50) {
        printf("So ghe khong hop le!\n");
        exit(1);
    }

    // 3. Vo vng nguy him (Critical Section)
    sem_wait(sem); // KHA LI

    printf("[Khach PID: %d] Dang kiem tra ghe %d...\n", getpid(), seat_choice + 1);
    sleep(2); // Gi lp  tr ( d thy tranh chp khi demo)

    if (cinema->seats[seat_choice] == 0) {
        // Gh trng -> t thnh cng
        cinema->seats[seat_choice] = 1;
        printf(">>> [THANH CONG] Khach PID %d da dat duoc ghe %d!\n", getpid(), seat_choice + 1);
    } else {
        // Gh  b t
        printf(">>> [THAT BAI] Ghe %d da co nguoi dat! Khach PID %d vui long chon ghe khac.\n", seat_choice + 1, getpid());
    }

    sem_post(sem); // M KHA

    // Dn dp
    munmap(cinema, sizeof(CinemaData));
    sem_close(sem);
    return 0;
}
