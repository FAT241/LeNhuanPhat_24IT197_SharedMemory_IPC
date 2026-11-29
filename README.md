# Do an: Implement and Demo for Shared Memory in IPC

**Sinh vien thuc hien:** Le Nhuan Phat
**MSSV:** 24IT197
**Mon hoc:** Lap trinh nang cao trong moi truong UNIX (Advanced Programming in the UNIX Environment)

## 1. Gioi thieu bai toan
De tai mo phong mot he thong **Dat ve xem phim (Flash Sale)** thuc te. Trong he thong nay, hang ngan khach hang (duoc mo phong bang cac tien trinh doc lap) co the cung luc gui yeu cau mua mot cho ngoi.

Muc tieu cua bai toan la lam sao cac tien trinh nay co the chia se trang thai cua 50 ghe ngoi voi toc do nhanh nhat, nhung dong thoi phai ngan chan triet de loi **"Ban lo" (Over-booking / Race Condition)** - tuc la 1 chiec ghe khong the bi ban cho 2 nguoi khac nhau trong cung mot thoi diem.

## 2. Kien truc va Co che hoat dong
Du an su dung 2 co che cot loi cua IPC (Inter-Process Communication):

*   **Bo nho dung chung (POSIX Shared Memory - /cinema_shm):**
    *   Chua mot mang 50 so nguyen `int seats[50]` dai dien cho 50 ghe.
    *   Trang thai `0` la ghe trong, `1` la ghe da duoc dat.
    *   Nho Shared Memory, tat ca cac tien trinh deu doc/ghi truc tiep tren cung mot vung RAM ma khong can copy du lieu qua lai Kernel. Toc do truy xuat dat muc toi da (zero-copy).
*   **Den hieu (POSIX Semaphore - /cinema_sem):**
    *   Dong vai tro nhu mot "o khoa" (Mutex).
    *   Chi co duy nhat 1 tien trinh duoc phep di vao vung nguy hiem (Critical Section) de kiem tra va cap nhat trang thai ghe tai mot thoi diem. Cac tien trinh khac phai xep hang doi.

## 3. Cau truc thu muc
```text
.
 Makefile          # File cau hinh bien dich tu dong
 init_cinema.c     # Chuong trinh khoi tao vung nho chung va 50 ghe trong
 book_ticket.c     # Chuong trinh dat ve (hien thi so do ghe va xu ly dong bo)
 README.md         # Tai lieu huong dan du an
```

## 4. Luong hoat dong cua chuong trinh
1.  `init_cinema`: Khoi tao vung nho chung, gan toan bo 50 ghe ve trang thai trong (0) va tao Semaphore.
2.  `book_ticket`: Khach hang khoi chay chuong trinh, so do 50 ghe se hien ra (ghe trong in so, ghe da dat in chu `X`).
3.  Khach hang nhap so ghe muon mua. Chuong trinh goi `sem_wait()` de khoa he thong lai.
4.  Chuong trinh kiem tra trang thai ghe trong Shared Memory:
    *   Neu trong: Cap nhat thanh `1` (da dat), in ra thong bao THANH CONG.
    *   Neu da dat: In ra thong bao THAT BAI.
5.  Chuong trinh goi `sem_post()` de mo khoa cho cac tien trinh khac vao, sau do ve lai so do ghe moi nhat.

## 5. Huong dan bien dich va Demo
**Buoc 1: Bien dich**
Su dung Makefile de bien dich toan bo du an:
```bash
make
```

**Buoc 2: Khoi tao rap phim**
Chay lenh sau de tao 50 ghe trong trong bo nho:
```bash
./init_cinema
```

**Buoc 3: Demo dat ve (Chong tranh chap)**
1. Mo 3 cua so Terminal (CMD) khac nhau.
2. O ca 3 cua so, cung chay lenh:
   ```bash
   ./book_ticket
   ```
3. Ca 3 cua so cung nhap mot so ghe (vi du: `10`) va an Enter cung luc.
4. **Ket qua:** Do co Semaphore khoa lai, chi duy nhat 1 cua so dat ve thanh cong (`[THANH CONG]`). 2 cua so con lai se bi block (cho) cho den khi cua so kia dat xong, sau do kiem tra thay ghe da bi doi sang `[ X]` nen se bao `[THAT BAI]`.

## 6. Ket luan
*   **Shared Memory** la co che IPC co toc do nhanh nhat do cac tien trinh chia se chung vung nho vat ly.
*   Tuy nhien, vi cac tien trinh truy cap dong thoi, bat buoc phai su dung **Semaphore** de dong bo hoa, bao ve du lieu, tranh hien tuong tranh chap (Race Condition) lam hong du lieu he thong.

## 7. Duong dan GitHub
https://github.com/FAT241/LeNhuanPhat_24IT197_SharedMemory_IPC
