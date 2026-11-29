#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <unistd.h>

#define SHM_NAME "/cinema_shm"
#define SEM_NAME "/cinema_sem"
#define NUM_SEATS 50

typedef struct {
int seats[NUM_SEATS];
} CinemaData;

// Hm v s  gh vi mu sc
void print_seat_map(CinemaData *cinema) {
printf("\n--- SO DO GHE NGOI ---\n");
for (int i = 0; i < NUM_SEATS; i++) {
if (cinema->seats[i] == 0) {
// Mu xanh l cho gh trng (\033[0;32m)
printf("\033[0;32m[%02d]\033[0m ", i + 1);
} else {
// Mu  cho gh  t (\033[0;31m)
printf("\033[0;31m[XX]\033[0m ");
}
if ((i + 1) % 10 == 0) printf("\n"); // Xung dng mi 10 gh
}
printf("----------------------\n");
printf("Chu thich: [XX] = Da dat (Mau do), [So] = Trong (Mau xanh)\n\n");
}

int main() {
int fd = shm_open(SHM_NAME, O_RDWR, 0666);
if (fd == -1) { perror("shm_open"); exit(1); }
CinemaData *cinema = mmap(NULL, sizeof(CinemaData), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
close(fd);

sem_t *sem = sem_open(SEM_NAME, 0);
if (sem == SEM_FAILED) { perror("sem_open"); exit(1); }

// Hin th s  hin ti (Phi kha  c an ton)
sem_wait(sem);
print_seat_map(cinema);
sem_post(sem);

int seat_choice;
printf("[Khach hang PID: %d] Nhap so ghe muon mua (1-50): ", getpid());
scanf("%d", &seat_choice);
seat_choice--;

if (seat_choice < 0 || seat_choice >= NUM_SEATS) {
printf("So ghe khong hop le!\n");
exit(1);
}

// Vo vng nguy him
sem_wait(sem);

printf("[Khach PID: %d] Dang kiem tra ghe %d...\n", getpid(), seat_choice + 1);
sleep(1); // Gim thi gian ch xung 1s cho demo nhanh

if (cinema->seats[seat_choice] == 0) {
cinema->seats[seat_choice] = 1;
printf("\033[0;32m>>> [THANH CONG] Khach PID %d da dat duoc ghe %d!\033[0m\n", getpid(), seat_choice + 1);
} else {
printf("\033[0;31m>>> [THAT BAI] Ghe %d da co nguoi dat! Khach PID %d phai chon ghe khac.\033[0m\n", seat_choice + 1, getpid());
}

// V li s  sau khi t
print_seat_map(cinema);

sem_post(sem);

munmap(cinema, sizeof(CinemaData));
sem_close(sem);
return 0;
}
