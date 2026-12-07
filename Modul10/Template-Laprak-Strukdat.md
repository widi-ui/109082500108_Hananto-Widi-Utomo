# <h1 align="center">Laporan Praktikum Modul 10 - Tree (Bagian Pertama)</h1>
<p align="center">Hananto Widi Utomo - 109082500108</p>

## Dasar Teori

### A. Rekursif<br/>
Rekursif adalah proses perulangan yang memanggil sub program (fungsi atau prosedur) dirinya sendiri selama kondisi tertentu masih terpenuhi [1]. Prinsipnya mengikuti induksi matematika dan membutuhkan dua syarat mutlak: kondisi berhenti (*special condition*) agar proses tidak berjalan tanpa henti, serta pemanggilan diri sendiri dengan parameter yang diperbarui [1].

#### 1. Cara Kerja Sub Program Rekursif
Sub program rekursif memecah masalah besar menjadi sub-masalah identik yang lebih kecil hingga mencapai kondisi berhenti [1]. Sebagai contoh pada perhitungan pangkat dua ($2^x$), fungsi akan mengalikan $2$ dengan hasil pemanggilan fungsi untuk $x - 1$, lalu berhenti saat nilai $x$ mencapai $0$ dan mengembalikan nilai $1$ [1].

#### 2. Kelebihan dan Kekurangan Rekursif
Rekursif membuat penulisan kode jauh lebih ringkas dan mudah dibaca untuk kasus berpola seperti penelusuran struktur pohon (*tree*) [1]. Namun, secara algoritmis rekursif memakan memori lebih besar dan waktu eksekusi ekstra karena sistem harus menyimpan *activation record* serta variabel lokal di setiap pemanggilan fungsi [1].

### B. Tree dan Binary Search Tree (BST)<br/>
*Tree* adalah struktur data non-linear yang berbentuk graf tak berarah, terhubung, dan tidak memiliki sirkuit [1]. Sebuah *tree* hanya memiliki satu simpul paling atas tanpa pendahulu yang disebut akar (*root*), sedangkan simpul lainnya masing-masing memiliki tepat satu pendahulu (*parent*) [1].

#### 1. Terminologi Dasar Tree
Simpul yang terhubung di bawah suatu *parent* disebut anak (*child*), sedangkan simpul dengan *parent* yang sama disebut saudara kandung (*sibling*) [1]. Simpul yang tidak memiliki anak sama sekali disebut daun (*leaf*), sementara simpul yang memiliki anak disebut simpul dalam (*internal node*) [1]. Tinggi (*height*) atau kedalaman (*depth*) dihitung dari jumlah maksimum simpul yang berada di satu cabang *tree* [1].

#### 2. Binary Search Tree (BST)
*Binary Tree* membatasi setiap simpul agar maksimal hanya mempunyai dua anak (*left child* dan *right child*) [1]. *Binary Search Tree* (BST) mengatur urutan data di dalamnya dengan aturan ketat: nilai pada *left child* selalu lebih kecil dari *parent*-nya, sedangkan nilai pada *right child* selalu lebih besar dari *parent*-nya [1, 2].

#### 3. Operasi dan Traversal pada BST
Operasi dasar pada BST meliputi penyisipan simpul baru (*insert*), pencarian data (*search*), penghapusan simpul (*delete*), serta pencarian nilai terkecil (*most-left*) dan terbesar (*most-right*) [1]. Untuk menelusuri seluruh simpul di dalam BST, digunakan tiga metode *traversal* rekursif [1]:
- **Pre-order** : mengunjungi *root* terlebih dahulu, lalu *subtree* kiri, kemudian *subtree* kanan.
- **In-order** : mengunjungi *subtree* kiri terlebih dahulu, lalu *root*, kemudian *subtree* kanan (menghasilkan urutan data dari kecil ke besar).
- **Post-order** : mengunjungi *subtree* kiri terlebih dahulu, lalu *subtree* kanan, kemudian *root* di akhir.


## Guided

### 1. Implementasi ADT Binary Search Tree Lengkap (Menu Interaktif)

#### File: `bst.h`
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

#### File: `bst.cpp`
```C++
#include "bst.h"
#include <iostream>

using namespace std;

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false;
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            else
            {
                node successor = mostLeft(tree->right);
                tree->angka = successor->angka;
                return deleteNode(tree->right, successor->angka);
            }
            return true;
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
}

int height(BinTree tree)
{
    if (isEmpty(tree) == true)
    {
        return -1;
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
}
```

#### File: `main.cpp`
```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```
Program ini memisahkan struktur ADT ke dalam tiga file (`bst.h`, `bst.cpp`, dan `main.cpp`). Setiap simpul `BST` menyimpan bilangan bulat `angka` serta dua pointer `left` dan `right`.

Saat menyisipkan data lewat `insertNode`, program membandingkan angka baru dengan simpul yang sedang ditunjuk. Angka yang lebih kecil diarahkan ke cabang kiri, sedangkan angka yang lebih besar diarahkan ke cabang kanan secara rekursif sampai menemukan posisi `Nil`.

Fitur pencarian `searchByData` melacak simpul sekaligus mencatat `parent`-nya selama bergerak turun. Begitu angka ditemukan, program langsung menampilkan informasi *parent*, *sibling*, serta kedua anak simpul tersebut. Untuk penghapusan data di `deleteNode`, program menangani tiga kondisi: menghapus *leaf* langsung, mengganti simpul beranak satu dengan anaknya, dan mengganti simpul beranak dua menggunakan nilai terkecil dari *subtree* kanan (`mostLeft(tree->right)`).

Program juga menyediakan penelusuran `preOrder`, `inOrder`, dan `postOrder`, penghitungan jumlah node lewat `size`, penghitungan tinggi level lewat `height` (bernilai `-1` jika *tree* kosong), serta penghapusan seluruh isi *tree* menggunakan `deleteTree` dengan urutan *post-order* agar memori anak dibersihkan sebelum *parent*-nya.

Kesimpulan: program ini menunjukkan penerapan lengkap ADT *Binary Search Tree* menggunakan *linked list* dinamis beserta seluruh operasi dasar pengelolaan dan penelusurannya.

### 2. Implementasi Fungsi Rekursif Pangkat 2

#### File: `rekursif.h`
```C++
#ifndef REKURSIF_H
#define REKURSIF_H

// Deklarasi fungsi rekursif pangkat 2.
int pangkat_2(int x);

#endif
```

#### File: `rekursif.cpp`
```C++
#include "rekursif.h"

// implementasi fungsi rekrusif pangkat 2.
int pangkat_2(int x) {
    // kondisi khusus (base case).
    if (x == 0) {
        return 1;
    }// Pemanggilan fungsi itu sendiri (recursive case).
    else {
        return 2 * pangkat_2(x - 1);
    }
}
```

#### File: `main.cpp`
```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }

    return 0;
}
```
Program ini memisahkan deklarasi dan implementasi fungsi rekursif untuk menghitung nilai $2^x$ ke dalam file `rekursif.h`, `rekursif.cpp`, dan `main.cpp`.

Di dalam `rekursif.cpp`, fungsi `pangkat_2(int x)` memiliki dua bagian utama:
- *Base case*: `if (x == 0) return 1;` yang menghentikan pemanggilan berulang saat nilai pangkat mencapai nol, sesuai sifat matematika $2^0 = 1$.
- *Recursive case*: `return 2 * pangkat_2(x - 1);` yang memecah perhitungan dengan mengalikan angka `2` terhadap pemanggilan fungsi dengan parameter `x - 1`.

Pada `main.cpp`, program meminta pengguna memasukkan nilai `x` dan melakukan validasi `if (x < 0)` agar fungsi tidak berjalan menuju bilangan negatif tanpa batas. Jika input bernilai nol atau positif, program memanggil `pangkat_2(x)` dan mencetak hasil perpangkatannya.

Kesimpulan: program ini menunjukkan cara kerja fungsi rekursif menggunakan *base case* dan *recursive case* serta validasi input untuk mencegah rekursi tak terbatas.


## Unguided

### File Pendukung ADT (`bstree.h` & `bstree.cpp` untuk Soal 1, 2, dan 3)

#### File: `bstree.h`
```C++
#ifndef BSTREE_H
#define BSTREE_H

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

// Latihan 1
address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

// Latihan 2
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

// Latihan 3
void printPreorder(address root);
void printPostorder(address root);

#endif
```

#### File: `bstree.cpp`
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    } else if (root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return 0;
    }
    return root->info + hitungTotalInfo(root->left, start) + hitungTotalInfo(root->right, start);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```

### 1. (Buatlah ADT Binary Search Tree menggunakan Linked list di dalam file `bstree.h`, implementasikan di `bstree.cpp`, dan uji pada `main.cpp` dengan menampilkan hasil traversal In-order)

#### File: `main1.cpp`
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    printInorder(root);

    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 10_1](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul10/Output/Output1.png?raw=true)

penjelasan unguided 1
Pada soal pertama, dibuat struktur dasar ADT *Binary Search Tree* yang mencakup fungsi alokasi memori `alokasi`, penyisipan simpul `insertNode`, pencarian simpul `findNode`, dan tampilan data `printInorder`.

Di dalam `main1.cpp`, program memasukkan urutan angka `1, 2, 6, 4, 5, 3, 6, 7`. Angka `1` menjadi *root*, lalu `2` masuk ke anak kanan `1`, dan `6` masuk ke anak kanan `2`. Angka `4` yang lebih kecil dari `6` ditempatkan di anak kiri `6`, kemudian `5` masuk ke anak kanan `4`, dan `3` masuk ke anak kiri `4`. Saat angka `6` dimasukkan untuk kedua kalinya, fungsi `insertNode` mengabaikannya karena nilai tersebut sudah ada di dalam *tree*. Terakhir, angka `7` ditempatkan di anak kanan `6`.

Ketika `printInorder(root)` dipanggil, fungsi menelusuri cabang kiri terlebih dahulu, mencetak nilai simpul saat ini, lalu menelusuri cabang kanan. Hasilnya berupa deretan angka terurut dari terkecil ke terbesar: `1 - 2 - 3 - 4 - 5 - 6 - 7 - `.

Intinya: soal ini melatih pembuatan ADT BST dasar beserta penyisipan data tanpa duplikasi dan penelusuran *in-order*.

### 2. (Buatlah fungsi untuk menghitung jumlah node, total info dari seluruh node, dan kedalaman maksimal pada Binary Search Tree)

#### File: `main2.cpp`
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node: " << hitungJumlahNode(root) << endl;
    cout << "total: " << hitungTotalInfo(root, 0) << endl;

    return 0;
}
```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 10_2](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul10/Output/Output2.png?raw=true)

penjelasan unguided 2
Pada soal kedua, ADT BST ditambahkan tiga fungsi rekursif untuk menghitung statistik struktur *tree*, yaitu `hitungJumlahNode`, `hitungTotalInfo`, dan `hitungKedalaman`.

Fungsi `hitungJumlahNode` bekerja dengan menambahkan `1` setiap kali mengunjungi simpul yang tidak `Nil`, lalu menjumlahkannya dengan hasil rekursi cabang kiri dan kanan. Karena angka `6` yang duplikat tidak dimasukkan, total simpul yang terbentuk adalah `7`.

Fungsi `hitungTotalInfo` memakai pola rekursi yang sama, tetapi nilai yang dijumlahkan adalah `root->info` dari setiap simpul ($1 + 2 + 3 + 4 + 5 + 6 + 7$), sehingga menghasilkan `28`.

Sedangkan fungsi `hitungKedalaman` menghitung jumlah simpul pada lintasan terpanjang dari *root* ke *leaf* dengan menaikkan nilai `start + 1` setiap turun satu tingkat, lalu mengambil nilai terbesar antara cabang kiri dan kanan. Lintasan terpanjang berada pada jalur `1 -> 2 -> 6 -> 4 -> 3` (atau `5`), sehingga kedalaman maksimalnya bernilai `5`.

Intinya: soal ini melatih penerapan fungsi rekursif untuk menghitung banyak simpul, akumulasi nilai data, dan kedalaman maksimum *tree*.

### 3. (Print tree secara pre-order dan post-order)

#### File: `main3.cpp`
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    cout << "In-order   : ";
    printInorder(root);
    cout << "\n";

    cout << "Pre-order  : ";
    printPreorder(root);
    cout << "\n";

    cout << "Post-order : ";
    printPostorder(root);
    cout << "\n";

    return 0;
}
```
### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 10_3](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul10/Output/Output3.png?raw=true)

penjelasan unguided 3
Pada soal ketiga, program menampilkan isi *tree* menggunakan dua metode penelusuran lain, yaitu `printPreorder` dan `printPostorder`.

Pada `printPreorder`, program mencetak `root->info` terlebih dahulu sebelum turun ke anak kiri dan anak kanan. Urutan pembacaan dimulai dari *root* `1`, turun ke `2`, lalu `6`, masuk ke cabang kiri `4`, mencetak anak kirinya `3`, anak kanannya `5`, dan terakhir cabang kanan dari `6` yaitu `7`. Hasilnya adalah `1 - 2 - 6 - 4 - 3 - 5 - 7 - `.

Sebaliknya, `printPostorder` menelusuri cabang kiri dan cabang kanan sampai ke daun terbawah terlebih dahulu sebelum mencetak simpul *parent*-nya. Oleh karena itu, angka yang dicetak lebih dulu adalah `3` dan `5` sebelum parent-nya `4`, dilanjutkan cabang kanan `7` sebelum parent-nya `6`, lalu naik hingga *root* `1` dicetak paling akhir: `3 - 5 - 4 - 7 - 6 - 2 - 1 - `.

Intinya: soal ini menunjukkan perbedaan urutan pembacaan simpul antara traversal *pre-order* (akar di awal) dan *post-order* (akar di akhir) pada struktur pohon yang sama.

## Kesimpulan
Praktikum Modul 10 menunjukkan cara menerapkan konsep rekursif dan struktur data non-linear *Binary Search Tree* (BST) dengan alokasi memori dinamis (*linked list*). Pada bagian rekursif, penggunaan *base case* dan *recursive case* menyelesaikan perhitungan pangkat dua ($2^x$) secara terpola. Pada bagian *tree*, pemisahan file header (`bstree.h`), implementasi (`bstree.cpp`), dan program utama (`main.cpp`) membuat kode terstruktur. Operasi penyisipan menjaga aturan urutan BST dengan meletakkan nilai lebih kecil di cabang kiri dan nilai lebih besar di cabang kanan tanpa duplikasi. Penelusuran rekursif menghasilkan urutan berbeda: *in-order* mengurutkan data (`1 - 2 - 3 - 4 - 5 - 6 - 7`), *pre-order* membaca dari akar (`1 - 2 - 6 - 4 - 3 - 5 - 7`), dan *post-order* membaca dari daun (`3 - 5 - 4 - 7 - 6 - 2 - 1`), sekaligus menghitung jumlah node (`7`), total nilai (`28`), dan kedalaman pohon (`5`).

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: Universitas Islam Negeri Sumatera Utara. Diakses melalui http://repository.uinsu.ac.id/9717/.
<br>[2] Indahyanti, U., & Rahmawati, Y. (2020). Buku Ajar Algoritma dan Pemrograman dalam Bahasa C++. Sidoarjo: Umsida Press. Diakses melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
