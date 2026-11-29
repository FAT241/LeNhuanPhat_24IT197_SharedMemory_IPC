
Shared Memory IPC - Cinema Ticket Booking System
Student: Le Nhuan Phat
Student ID: 24IT197
Course: Advanced Programming in the UNIX Environment
Topic: Implement and Demo for Shared Memory in IPC

1. Project Description
This project demonstrates Inter-Process Communication (IPC) using POSIX Shared Memory and POSIX Semaphores.
The application simulates a real-world Flash Sale scenario: A cinema ticket booking system. Multiple independent customer processes attempt to book the same seat simultaneously. To prevent data races (over-booking) and ensure data integrity, semaphores are used as mutex locks.

2. Architecture
Shared Memory (/cinema_shm): Stores an array of 50 integers representing the seats (0 = Available, 1 = Booked). It allows all processes to read and write the seat status instantly without kernel overhead.

Semaphore (/cinema_sem): Acts as a binary lock to protect the Critical Section. Only one process can check and update the seat status at a time.

init_cinema.c: Initializes the shared memory, sets all 50 seats to '0', and creates the semaphore.

book_ticket.c: The customer process. It locks the semaphore, checks if the requested seat is available, updates it to '1', and unlocks the semaphore.

3. Project Structure
text
.
 Makefile          # Build automation
 init_cinema.c     # Shared memory & Semaphore initialization
 book_ticket.c     # Customer booking process
 README.md         # Documentation
4. Build Instructions
Use the provided Makefile to compile the programs:

bash
make
To clean up the executables:

bash
make clean
5. Demo Instructions
To see the synchronization in action (preventing Race Condition):

Open Terminal 1 and initialize the system:

bash
./init_cinema
Open Terminal 2, Terminal 3, and Terminal 4.

In all 3 terminals, run the booking program simultaneously:

bash
./book_ticket
Enter the same seat number (e.g., 10) in all terminals at the same time.

Result: Due to the Semaphore lock, only ONE process will successfully book the seat ([THANH CONG]). The other processes will wait for the lock to be released, realize the seat is already taken, and print [THAT BAI].

6. GitHub Repository
https://github.com/FAT241/LeNhuanPhat_24IT197_SharedMemory_IPC
