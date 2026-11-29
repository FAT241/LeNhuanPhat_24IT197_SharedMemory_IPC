
 n: Implement and Demo for Shared Memory in IPC
Sinh vin thc hin: L Nhun Pht
MSSV: 24IT197
Mn hc: Lp trnh nng cao trong mi trng UNIX (Advanced Programming in the UNIX Environment)

1. Gii thiu bi ton
 ti m phng mt h thng t v xem phim (Flash Sale) thc t. Trong h thng ny, hng ngn khch hng (c m phng bng cc tin trnh c lp) c th cng lc gi yu cu mua mt ch ngi.

Mc tiu ca bi ton l lm sao  cc tin trnh ny c th chia s trng thi ca 50 gh ngi vi tc  nhanh nht, nhng ng thi phi ngn chn trit  li "Bn l" (Over-booking / Race Condition) - tc l 1 chic gh khng th b bn cho 2 ngi khc nhau trong cng mt thi im.

2. Kin trc v C ch hot ng
D n s dng 2 c ch ct li ca IPC (Inter-Process Communication):

B nh dng chung (POSIX Shared Memory - /cinema_shm):

Cha mt mng 50 s nguyn int seats[50] i din cho 50 gh.

Trng thi 0 l gh trng, 1 l gh  c t.

Nh Shared Memory, tt c cc tin trnh u c/ghi trc tip trn cng mt vng RAM m khng cn copy d liu qua li Kernel. Tc  truy xut t mc ti a (zero-copy).

n hiu (POSIX Semaphore - /cinema_sem):

ng vai tr nh mt " kha" (Mutex).

Ch c duy nht 1 tin trnh c php i vo vng nguy him (Critical Section)  kim tra v cp nht trng thi gh ti mt thi im. Cc tin trnh khc phi xp hng i.

3. Cu trc th mc
text
.
 Makefile          # File cu hnh bin dch t ng
 init_cinema.c     # Chng trnh khkhi to vng nh chung v 50 gh trng
 book_ticket.c     # Chng trnh t v (hin th s  gh v x l ng b)
 README.md         # Ti liu hng dn d n
4. Lung hot ng ca chng trnh
init_cinema: KhKhi to vng nh chung, gn ton b 50 gh v trng thi trng (0) v to Semaphore.

book_ticket: Khch hng khkhi chy chng trnh, s  50 gh s hin ra (gh trng in s, gh  t in ch X).

Khch hng nhp s gh mun mua. Chng trnh gi sem_wait()  kha h thng li.

Chng trnh kim tra trng thi gh trong Shared Memory:

Nu trng: Cp nht thnh 1 ( t), in ra thng bo THNH CNG.

Nu  t: In ra thng bo THT BI.

Chng trnh gi sem_post()  mm kha cho cc tin trnh khc vo, sau  v li s  gh mi nht.

5. Hng dn bin dch v Demo
Bc 1: Bin dch
S dng Makefile  bin dch ton b d n:

bash
make
Bc 2: KhKhi to rp phim
Chy lnh sau  to 50 gh trng trong b nh:

bash
./init_cinema
Bc 3: Demo t v (Chng tranh chp)

MM 3 ca s Terminal (CMD) khc nhau.

 c 3 ca s, cng chy lnh:

bash
./book_ticket
C 3 ca s cng nhp mt s gh (v d: 10) v n Enter cng lc.

Kt qu: Do c Semaphore kha li, ch duy nht 1 ca s t v thnh cng ([THANH CONG]). 2 ca s cn li s b block (ch) cho n khi ca s kia t xong, sau  kim tra thy gh  b i sang [ X] nn s bo [THAT BAI].

6. Kt lun
Shared Memory l c ch IPC c tc  nhanh nht do cc tin trnh chia s chung vng nh vt l.

Tuy nhin, v cc tin trnh truy cp ng thi, bt buc phi s dng Semaphore  ng b ha, bo v d liu, trnh hin tng tranh chp (Race Condition) lm hng d liu h thng.

7. ng dn GitHub
https://github.com/FAT241/LeNhuanPhat_24IT197_SharedMemory_IPC
