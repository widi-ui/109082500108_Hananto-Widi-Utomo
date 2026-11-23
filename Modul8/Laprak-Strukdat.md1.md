# <h1 align="center">Laporan Praktikum Modul 8 - Queue</h1>
<p align="center">Hananto Widi Utomo - 109082500108 </p>

## Dasar Teori

### A. Queue<br/>
Queue adalah struktur data yang meniru antrean. Orang yang pertama masuk antrean menerima layanan pertama, dan orang yang terakhir masuk menerima layanan terakhir. Prinsip ini disebut FIFO (First In First Out) [1]. Triase menjelaskan bahwa penambahan elemen selalu terjadi di urutan paling belakang (rear), sedangkan pelayanan selalu terjadi di urutan depan (front) [2]. Queue dapat diimplementasikan dengan array atau linked list [1].

### B. Queue dengan Representasi Pointer<br/>
#### 1. Struktur dan Primitif
Pada linked list, proses delete dilakukan di bagian head (depan list) dan proses insert selalu dilakukan di bagian tail (belakang list), atau sebaliknya sesuai persepsi masing-masing [1]. Penerapannya bisa memakai singly linked list maupun doubly linked list [1]. Elemen queue berbentuk `struct` dengan field `info` dan `next`, sedangkan `struct queue` menyimpan dua pointer, yaitu `head` dan `tail` [1]. Queue kosong bila `head` bernilai `Nil` [1]. Primitif queue tersimpan pada ADT queue dalam file `*.h` dan `*.c` [1]. Primitif yang dicontohkan meliputi `isEmpty`, `CreateQueue`, `alokasi`, `dealokasi`, `findElm`, `fFindElm`, `insert`, `delete`, `printInfo`, `nbList`, dan `delAll` [1].

#### 2. Insert (Enqueue)
Operasi insert selalu dilakukan di tail [1]. Elemen baru dialokasikan dengan `next` bernilai `Nil`, lalu `next` dari tail lama diarahkan ke elemen baru, dan `tail` pindah ke elemen baru [1].

#### 3. Delete (Dequeue)
Operasi delete dilakukan di head [1]. Pointer `P` menampung `head`, lalu `head` pindah ke `next` milik `P`, dan `next` dari `P` diisi `Nil` [1].

### C. Queue dengan Representasi Tabel<br/>
#### 1. Perbedaan dengan Representasi Pointer dan Operasi Dasar
Representasi tabel memakai array berindeks dengan jumlah antrean terbatas dan tanpa manajemen memori. Representasi pointer punya jumlah antrean tak terbatas dan memerlukan manajemen memori [1]. Triase mendeklarasikan queue dengan `struct` yang berisi array `data` berukuran 5, `head`, dan `tail` [2]. Operasi dasarnya sebagai berikut [2]:
- `Create` mengisi `head` dan `tail` dengan -1.
- `IsEmpty` memeriksa `tail`, dan antrean kosong bila `tail = -1`. `head` tidak diperiksa.
- `IsFull` memeriksa `tail`, dan antrean penuh bila `tail >= MAX-1`.
- `Enqueue` menambah elemen di belakang dengan menaikkan `tail` lebih dulu.
- `Dequeue` menghapus elemen terdepan dengan menggeser semua elemen ke depan lewat looping, lalu mengurangi `tail` dengan 1.

Contoh ADT tabel pada materi memakai `head = -1` dan `tail = -1` untuk queue kosong [1].

#### 2. Alternatif 1 (Head Diam, Tail Bergerak)
Pada alternatif 1, representasi `tail` adalah indeks elemen terakhir, dan `head` selalu bernilai awal tabel bila queue tidak kosong [1]. Penambahan elemen memajukan `tail`. Penghapusan mengambil elemen `head`, menggeser semua elemen setelahnya ke depan, lalu memundurkan `tail` [1]. Algoritma ini mencerminkan pergeseran orang yang mengantre di dunia nyata, tetapi tidak efisien [1].

#### 3. Alternatif 2 (Head Bergerak, Tail Bergerak)
Pada alternatif 2, `head` bergerak maju ketika elemen dihapus [1]. Penghapusan mengambil elemen `head` lalu memajukan `head`. Algoritma ini efisien, tetapi bisa menghasilkan keadaan penuh semu, yaitu `tail` sudah di ujung tabel padahal ada ruang kosong di depan `head` [1]. Pergeseran elemen untuk membuat ruang kosong hanya dilakukan jika dan hanya jika `tail` sudah mencapai indeks maksimum [1].

#### 4. Alternatif 3 (Head dan Tail Berputar)
Pada alternatif 3, `head` dan `tail` berputar mengelilingi indeks tabel dari awal sampai akhir, lalu kembali ke awal [1]. Representasi ini tidak memerlukan pergeseran elemen seperti alternatif 2 [1]. Bila `tail` sudah mencapai indeks maksimum, successor-nya adalah indeks pertama, dan aturan yang sama berlaku untuk `head` pada penghapusan [1]. Strategi ini sering disebut circular buffer [1].

### D. ADT Queue<br/>
Menurut Triase, ADT mengemas struktur data sekaligus operasi yang dapat dilakukan terhadapnya [2]. Pembuatan dan pemakaian ADT bisa dilakukan terpisah, dan yang perlu disepakati hanyalah interface-nya [2]. Pada queue, primitif disimpan dalam file `*.h` untuk tipe dan prototype, serta file `*.c` untuk isi prosedur [1]. Pada praktikum ini file `*.c` berekstensi `.cpp`.


## Guided 

### 1. Queue Representasi Pointer (queue.h, queue.cpp, main.cpp)

**queue.h**
```C++
#ifndef QUEUE_H_INCLUDE
#define QUEUE_H_INCLUDE

#include <iostream>
using namespace std;

#define Nil NULL
#define boolean bool

typedef int infotype;
typedef struct elmQ *address;

struct elmQ {
    infotype info;
    address next;
};

struct queue {
    address head, tail;
};

boolean isEmpty (queue Q);
void CreateQueue (queue &Q);
address alokasi (infotype X);
void dealokasi (address P);
address findElm (queue Q, infotype X);
boolean fFindElm (queue Q, address P);
void insert (queue &Q, address P);
void deleteQueue (queue &Q, address &P);
void printInfo (queue Q);
int nbList (queue Q);
void delAll (queue &Q);

#endif
```

**queue.cpp**
```C++
#include "queue.h"

boolean isEmpty(queue Q) {
    return (Q.head == Nil);
}

void CreateQueue(queue &Q) {
    Q.head = Nil;
    Q.tail = Nil;
}

address alokasi(infotype X) {
    address P = new (nothrow) elmQ;
    if (P != Nil) {
        P->info = X;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address P) {
    delete P;
}

address findElm(queue Q, infotype X) {
    address P = Q.head;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(queue Q, address P) {
    address R = Q.head;
    while (R != Nil) {
        if (R == P) {
            return true;
        }
        R = R->next;
    }
    return false;
}

void insert(queue &Q, address P) {
    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        (Q.tail)->next = P;
        Q.tail = P;
    }
}

void deleteQueue(queue &Q, address &P) {
    P = Q.head;
    if (Q.head == Q.tail) {
        Q.head = Nil;
        Q.tail = Nil;
    } else {
        Q.head = P->next;
    }
    P->next = Nil;
}

void printInfo(queue Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong" << endl;
    } else {
        address P = Q.head;
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }
        cout << endl;
    }
}

int nbList(queue Q) {
    int jumlah = 0;
    address P = Q.head;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(queue &Q) {
    address P;
    while (!isEmpty(Q)) {
        deleteQueue(Q, P);
        dealokasi(P);
    }
}
```

**main.cpp**
```C++
#include <iostream>
#include "queue.h"
using namespace std;

int main() {
    queue Q;
    address P;

    CreateQueue(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;
    printInfo(Q);

    insert(Q, alokasi(5));
    insert(Q, alokasi(2));
    insert(Q, alokasi(7));
    cout << "Setelah insert 5, 2, 7" << endl;
    printInfo(Q);
    cout << "nbList  : " << nbList(Q) << endl;

    P = findElm(Q, 2);
    if (P != Nil) {
        cout << "findElm(2) ketemu, info = " << P->info << endl;
        cout << "fFindElm : " << fFindElm(Q, P) << endl;
    }
    if (findElm(Q, 9) == Nil) {
        cout << "findElm(9) tidak ketemu" << endl;
    }

    deleteQueue(Q, P);
    cout << "Setelah delete, elemen yang keluar = " << P->info << endl;
    dealokasi(P);
    printInfo(Q);

    delAll(Q);
    cout << "Setelah delAll" << endl;
    printInfo(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;

    return 0;
}
```

### Output Guided 1 :

##### Output 1
![Screenshot Output Guided 1](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul8/Output/Screenshot_Guided1.png?raw=true)

penjelasan guided 1
Program ini membuat ADT queue dengan representasi pointer dalam tiga file. `queue.h` berisi `struct elmQ` (field `info` dan `next`), `struct queue` (pointer `head` dan `tail`), dan prototype semua prosedur. `queue.cpp` berisi isi prosedur, dan `main.cpp` berisi program utama. Materi memakai tipe `boolean` untuk hasil pengecekan [1], jadi `queue.h` mendefinisikan `boolean` sebagai `bool`. Prosedur penghapusan pada materi bernama `delete` [1]. Kode ini menamainya `deleteQueue` karena `delete` adalah kata kunci C++.

`CreateQueue` mengisi `head` dan `tail` dengan `Nil`, dan `isEmpty` mengembalikan `true` bila `head` bernilai `Nil`. `alokasi` membuat elemen baru dengan `new (nothrow)`, mengisi `info` dengan `X` dan `next` dengan `Nil`, lalu mengembalikan alamatnya. Bila alokasi gagal, hasilnya `Nil`. `dealokasi` mengembalikan memori elemen ke sistem dengan `delete`. `findElm` menelusuri queue dari `head` dan mengembalikan alamat elemen yang `info`-nya sama dengan `X`, atau `Nil` bila tidak ada. `fFindElm` juga menelusuri dari `head`, dan mengembalikan `true` bila ada elemen dengan alamat `P`. `insert` memasang elemen `P` di akhir queue. Pada queue kosong, `head` dan `tail` sama-sama menunjuk `P`. Pada queue berisi, `next` dari `tail` lama diarahkan ke `P`, lalu `tail` pindah ke `P`. `deleteQueue` menampung `head` di `P`. Bila `head` sama dengan `tail`, queue menjadi kosong. Bila tidak, `head` pindah ke `next` milik `P`. Setelah itu `next` dari `P` diisi `Nil`. `printInfo` menampilkan isi queue dari `head` sampai `Nil`, atau pesan "Queue kosong". `nbList` menghitung elemen dengan menelusuri queue. `delAll` memanggil `deleteQueue` dan `dealokasi` berulang sampai queue kosong.

Di `main()`, queue dibuat dan `isEmpty` menghasilkan 1, artinya kosong. Program meng-insert 5, 2, dan 7, sehingga `printInfo` menampilkan `5 2 7` dan `nbList` menghasilkan 3. `findElm(Q, 2)` menemukan elemennya, dan `fFindElm` menghasilkan 1. `findElm(Q, 9)` menghasilkan `Nil`, jadi program menampilkan pesan tidak ketemu. `deleteQueue` mengeluarkan 5, elemen yang masuk paling awal, sesuai FIFO, dan sisa queue menjadi `2 7`. `delAll` mengosongkan queue, lalu `printInfo` menampilkan "Queue kosong" dan `isEmpty` menghasilkan 1.

### 2. Queue Representasi Tabel (queue.h, queue.cpp, main.cpp)

**queue.h**
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

struct queue {
    string nama[MAKSIMAL];
    int head;
    int tail;
};

bool isFull(queue Q);
bool isEmpty(queue Q);
void CreateQueue(queue &Q);
void enQueue(queue &Q, string nama);
void deQueue(queue &Q);
void viewQueue(queue Q);

#endif
```

**queue.cpp**
```C++
#include "queue.h"
#include <iostream>

using namespace std;

bool isEmpty(queue Q){
    if(Q.head == -1 && Q.tail == -1){
        return true;
    } else {
        return false;
    }
}

bool isFull(queue Q){
    if(Q.tail == MAKSIMAL - 1){
        return true;
    } else {
        return false;
    }
}

void CreateQueue(queue &Q){
    Q.head = -1;
    Q.tail = -1;
}

void enQueue(queue &Q, string nama){
    if(isFull(Q) == true){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmpty(Q) == true){
            Q.head = Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.nama[Q.tail] = nama;
        cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
    }
}

void deQueue(queue &Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
        for(int i = 0; i < Q.tail; i++){
            Q.nama[i] =  Q.nama[i+1];
        }
        Q.tail--;
        if(Q.tail < 0){
            Q.head = -1;
            Q.tail = -1;
        }
    }
}

void viewQueue(queue Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        for(int i = Q.head; i <= Q.tail; i++){
            cout << i -  Q.head + 1 << ". " << Q.nama[i] << endl;
        }
    }
    cout << endl;
}
```

**main.cpp**
```C++
#include "queue.h"
#include <iostream>

using namespace std;

int main(){
    queue Q;

    CreateQueue(Q);
    enQueue(Q, "Dimas");
    enQueue(Q, "Arvin");
    enQueue(Q, "Rizal");
    enQueue(Q, "Hafizh");
    enQueue(Q, "Fathur");
    enQueue(Q, "Daffa");
    cout << endl;

    cout << "--- Isi Queue Setelah enQueue ---" << endl;
    viewQueue(Q);
    cout << endl;

    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    cout << endl;

    cout << "--- Isi Queue Setelah deQueue ---" << endl;
    viewQueue(Q);

    return 0;
}
```

### Output Guided 2 :

##### Output 1
![Screenshot Output Guided 2](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul8/Output/Screenshot_Guided2.png?raw=true)

penjelasan guided 2
Program ini membuat ADT queue dengan representasi tabel untuk menyimpan nama. `queue.h` berisi konstanta `MAKSIMAL` bernilai 5, `struct queue` (array `nama` berukuran `MAKSIMAL`, `head`, dan `tail`), dan prototype prosedur. File `queue.cpp` asli menyimpan tiga implementasi sebagai alternatif untuk `isFull`, `enQueue`, `deQueue`, dan `viewQueue`: implementasi 1 (head diam, tail bergerak), implementasi 2 (head dan tail bergerak), dan implementasi 3 (circular). Laporan ini memakai implementasi 1, yang aktif pada program.

`CreateQueue` mengisi `head` dan `tail` dengan -1, sesuai contoh materi [1]. `isEmpty` mengembalikan `true` bila `head` dan `tail` sama-sama -1. `isFull` mengembalikan `true` bila `tail` sudah di indeks `MAKSIMAL - 1`, sesuai aturan Triase [2]. `enQueue` mengecek `isFull` lebih dulu dan menampilkan pesan bila queue penuh. Pada queue kosong, `head` dan `tail` diisi 0. Pada queue berisi, `tail` naik 1. Nama baru lalu disimpan di `nama[tail]`. `deQueue` menampilkan nama di `head`, lalu menggeser semua elemen satu indeks ke depan dengan looping dan menurunkan `tail` sebanyak 1, sesuai mekanisme dequeue Triase [2]. Bila `tail` menjadi kurang dari 0, `head` dan `tail` kembali ke -1. `viewQueue` menampilkan isi dari `head` sampai `tail` dengan nomor urut, atau pesan "Queue kosong!".

Di `main()`, program mem-`enQueue` enam nama. Lima nama pertama (Dimas, Arvin, Rizal, Hafizh, Fathur) masuk dan `tail` mencapai indeks 4. Nama keenam, Daffa, ditolak dengan pesan "Queue sudah penuh!", karena `isFull` bernilai `true`. `viewQueue` menampilkan lima nama sesuai urutan masuk. Empat kali `deQueue` mengeluarkan Dimas, Arvin, Rizal, dan Hafizh berurutan, sesuai FIFO. Setelah tiap penghapusan, elemen sisa bergeser ke depan, sehingga Fathur tersisa di urutan 1 pada `viewQueue` terakhir.

## Unguided 

### 1. (Buatlah ADT Queue menggunakan ARRAY di dalam file queue.h, dan implementasikan di queue.cpp dengan mekanisme queue Alternatif 1 (head diam, tail bergerak))

Pada praktikum ini ADT unguided saya beri nama `queueU.h` agar tidak bentrok dengan `queue.h` milik guided. Isinya sesuai spesifikasi soal: `info` berupa array 5 integer, serta `head` dan `tail` bertipe integer. Ketiga soal unguided memakai `queueU.h` dan `mainU.cpp` yang sama. Implementasi tiap alternatif berada di `queue1.cpp`, `queue2.cpp`, dan `queue3.cpp`.

**queueU.h**
```C++
#ifndef QUEUEU_H_INCLUDED
#define QUEUEU_H_INCLUDED

#include <iostream>
using namespace std;

#define MAX 5

typedef int infotype;

struct Queue {
    infotype info[MAX];
    int head;
    int tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```

**queue1.cpp**
```C++
#include "queueU.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == -1 && Q.tail == -1;
}

bool isFullQueue(Queue Q) {
    return Q.tail == MAX - 1;
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "queue penuh" << endl;
    } else {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "queue kosong" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) {
        Q.head = -1;
        Q.tail = -1;
    } else {
        for (int i = Q.head; i < Q.tail; i++) {
            Q.info[i] = Q.info[i + 1];
        }
        Q.tail--;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << "\t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue" << endl;
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i];
            if (i < Q.tail) {
                cout << " ";
            }
        }
        cout << endl;
    }
}
```

**mainU.cpp**
```C++
#include "queueU.h"

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q); printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);

    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul8/Output/Screenshot_1.png?raw=true)

penjelasan unguided 1
Soal ini meminta ADT Queue berbasis array dengan prosedur `createQueue`, `isEmptyQueue`, `isFullQueue`, `enqueue`, `dequeue`, dan `printInfo`, yang diimplementasikan dengan alternatif 1 (head diam, tail bergerak). `queueU.h` berisi konstanta `MAX` bernilai 5, `typedef int infotype`, `struct Queue`, dan prototype semua prosedur. `queue1.cpp` berisi isi prosedur, dan `mainU.cpp` berisi program utama dari soal.

`createQueue` mengisi `head` dan `tail` dengan -1 sehingga queue kosong. `isEmptyQueue` mengembalikan `true` bila keduanya -1. `isFullQueue` mengembalikan `true` bila `tail` sudah di indeks `MAX - 1`. `enqueue` menampilkan pesan bila queue penuh. Pada queue kosong, `head` dan `tail` diisi 0, dan pada queue berisi `tail` naik 1. Nilai `x` lalu disimpan di `info[tail]`. `head` tetap di indeks 0 selama queue berisi, karena itu ciri alternatif 1 [1]. Materi memakai indeks mulai dari 1 [1], sedangkan soal latihan memakai indeks C++ yang mulai dari 0, jadi `head` bernilai 0. `dequeue` menyimpan `info[head]`, lalu menggeser semua elemen berikutnya satu indeks ke depan dengan looping dan menurunkan `tail` sebanyak 1. Mekanisme ini sama dengan penghapusan pada alternatif 1 [1] dan dequeue Triase [2]. Bila `head` sama dengan `tail`, queue hanya berisi satu elemen, jadi `head` dan `tail` kembali ke -1. Pada queue kosong, `dequeue` menampilkan pesan dan mengembalikan -1. `printInfo` menampilkan `head - tail`, lalu isi queue dari `head` sampai `tail`, atau tulisan "empty queue".

Di `mainU.cpp`, queue kosong tampil `-1 - -1`. `enqueue` 5, 2, dan 7 menghasilkan `0 - 0 | 5`, `0 - 1 | 5 2`, dan `0 - 2 | 5 2 7`. `dequeue` pertama mengeluarkan 5, elemen lain bergeser ke depan, dan tampil `0 - 1 | 2 7`. `enqueue` 4 menghasilkan `0 - 2 | 2 7 4`. `dequeue` kedua mengeluarkan 2 dan tampil `0 - 1 | 7 4`. `dequeue` ketiga mengeluarkan 7 dan tampil `0 - 0 | 4`. Nilai `head` tetap 0 pada setiap baris, dan urutan keluar mengikuti FIFO.

### 2. (Implementasikan ADT Queue dengan mekanisme queue Alternatif 2 (head bergerak, tail bergerak))

Soal ini memakai `queueU.h` dan `mainU.cpp` yang sama dengan soal 1. Isi prosedur berada di `queue2.cpp`.

**queue2.cpp**
```C++
#include "queueU.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == -1 && Q.tail == -1;
}

bool isFullQueue(Queue Q) {
    return Q.head == 0 && Q.tail == MAX - 1;
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "queue penuh" << endl;
    } else {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            if (Q.tail == MAX - 1) {
                int n = Q.tail - Q.head + 1;
                for (int i = 0; i < n; i++) {
                    Q.info[i] = Q.info[Q.head + i];
                }
                Q.head = 0;
                Q.tail = n - 1;
            }
            Q.tail++;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "queue kosong" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) {
        Q.head = -1;
        Q.tail = -1;
    } else {
        Q.head++;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << "\t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue" << endl;
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i];
            if (i < Q.tail) {
                cout << " ";
            }
        }
        cout << endl;
    }
}
```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul8/Output/Screenshot_2.png?raw=true)

penjelasan unguided 2
Soal kedua meminta alternatif 2, yaitu `head` dan `tail` sama-sama bergerak. `createQueue`, `isEmptyQueue`, dan `printInfo` sama dengan soal 1. Perbedaannya ada di `isFullQueue`, `enqueue`, dan `dequeue`.

`dequeue` menyimpan `info[head]` lalu menaikkan `head` sebanyak 1, tanpa menggeser elemen [1]. Bila `head` sama dengan `tail`, queue menjadi kosong dan keduanya kembali ke -1. Karena `head` ikut bergerak, ruang di depan `head` bisa kosong sementara `tail` sudah di ujung array. Keadaan ini disebut penuh semu [1]. `isFullQueue` hanya bernilai `true` bila `head` di indeks 0 dan `tail` di indeks `MAX - 1`, yaitu bila array benar-benar terisi penuh. Pada `enqueue`, bila `tail` sudah di indeks `MAX - 1` dan `head` lebih besar dari 0, program menggeser semua elemen dari `head` sampai `tail` ke awal array, mengatur `head` ke 0, dan menghitung `tail` baru sebelum menambah elemen. Aturan ini sesuai materi, yaitu pergeseran hanya dilakukan jika `tail` sudah mencapai indeks maksimum [1].

Di `mainU.cpp`, `enqueue` 5, 2, dan 7 menghasilkan `0 - 0 | 5`, `0 - 1 | 5 2`, dan `0 - 2 | 5 2 7`. `dequeue` pertama mengeluarkan 5 dan hanya memajukan `head`, sehingga tampil `1 - 2 | 2 7`. `enqueue` 4 menghasilkan `1 - 3 | 2 7 4`. `dequeue` kedua tampil `2 - 3 | 7 4`, dan `dequeue` ketiga tampil `3 - 3 | 4`. Elemen tidak berpindah indeks, hanya `head` yang bergerak. `tail` paling jauh sampai indeks 3 dan tidak mencapai indeks 4, jadi pergeseran elemen tidak terjadi pada program ini.

### 3. (Implementasikan ADT Queue dengan mekanisme queue Alternatif 3 (head dan tail berputar))

Soal ini memakai `queueU.h` dan `mainU.cpp` yang sama dengan soal 1. Isi prosedur berada di `queue3.cpp`.

**queue3.cpp**
```C++
#include "queueU.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return Q.head == -1 && Q.tail == -1;
}

bool isFullQueue(Queue Q) {
    return !isEmptyQueue(Q) && (Q.tail + 1) % MAX == Q.head;
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "queue penuh" << endl;
    } else {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            Q.tail = (Q.tail + 1) % MAX;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "queue kosong" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) {
        Q.head = -1;
        Q.tail = -1;
    } else {
        Q.head = (Q.head + 1) % MAX;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << "\t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue" << endl;
    } else {
        int i = Q.head;
        while (true) {
            cout << Q.info[i];
            if (i == Q.tail) {
                break;
            }
            cout << " ";
            i = (i + 1) % MAX;
        }
        cout << endl;
    }
}
```
### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul8/Output/Screenshot_3.png?raw=true)

penjelasan unguided 3
Soal ketiga meminta alternatif 3, yaitu `head` dan `tail` berputar mengelilingi array. Materi menyebut strategi ini circular buffer [1]. `createQueue` dan `isEmptyQueue` sama dengan soal sebelumnya. Perbedaannya ada di `isFullQueue`, `enqueue`, `dequeue`, dan `printInfo`.

Indeks berikutnya dihitung dengan `(indeks + 1) % MAX`. Rumus ini mengembalikan indeks ke 0 saat indeks sudah di ujung array. Materi menyebut successor dari indeks maksimum adalah indeks pertama [1], dan indeks pertama pada C++ adalah 0. `enqueue` memakai rumus itu untuk `tail`, dan `dequeue` memakainya untuk `head`. `isFullQueue` mengembalikan `true` bila queue tidak kosong dan posisi sesudah `tail` sama dengan `head`. Dengan aturan ini, ruang kosong di depan `head` tetap bisa dipakai, sehingga keadaan penuh semu tidak terjadi dan pergeseran elemen tidak diperlukan [1]. `printInfo` mulai dari `head` dan maju dengan rumus yang sama sampai bertemu `tail`, jadi urutan tampil tetap benar walaupun `tail` berada di depan `head`.

Di `mainU.cpp`, `tail` paling jauh sampai indeks 3 dan tidak pernah melewati ujung array, jadi perputaran belum terjadi. Output soal 3 sama dengan soal 2: `0 - 0 | 5`, `0 - 1 | 5 2`, `0 - 2 | 5 2 7`, `1 - 2 | 2 7`, `1 - 3 | 2 7 4`, `2 - 3 | 7 4`, dan `3 - 3 | 4`. Perbedaan dengan alternatif 2 baru muncul bila queue diisi sampai ujung array.

## Kesimpulan
Praktikum Modul 8 membahas queue, struktur data FIFO yang menambah elemen di tail dan menghapus elemen di head. Di guided 1, saya membuat queue dengan representasi pointer, yang punya pointer `head` dan `tail` serta primitif `alokasi`, `dealokasi`, `insert`, `deleteQueue`, `findElm`, `nbList`, dan `delAll`. Di guided 2, saya membuat queue dengan representasi tabel untuk menyimpan nama, dan nama keenam ditolak karena array berkapasitas 5 sudah penuh. Di unguided, saya mengimplementasikan ADT Queue berbasis array dengan tiga mekanisme. Alternatif 1 menjaga `head` tetap di indeks 0 dan menggeser elemen tiap `dequeue`. Alternatif 2 memajukan `head` tanpa menggeser elemen, dan menggeser elemen hanya saat `tail` sudah di ujung array. Alternatif 3 memutar `head` dan `tail` dengan operasi modulo sehingga ruang kosong di depan `head` bisa dipakai. Pada program soal, alternatif 2 dan 3 menghasilkan output yang sama karena `tail` tidak pernah mencapai ujung array.


## Referensi
[1] Modul Praktikum Struktur Data. (t.t.). Modul 8: Queue. Purwokerto: Telkom University Purwokerto.
<br>[2] Triase. (2020). Struktur Data: Diktat Edisi Revisi. Medan: Fakultas Sains dan Teknologi, Universitas Islam Negeri Sumatera Utara. Diakses pada 23 November 2026 melalui http://repository.uinsu.ac.id/9717/.
