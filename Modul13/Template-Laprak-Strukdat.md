# <h1 align="center">Laporan Praktikum Modul 13 - Multi Linked List</h1>
<p align="center">Hananto Widi Utomo - 109082500108 </p>

## Dasar Teori

### A. Linked List dan Multi Linked List<br/>
Node-node pada *linked list* terhubung satu sama lain melalui pointer dalam satu rangkaian linier [2]. Karena memakai alokasi memori dinamis, proses penyisipan dan penghapusan data pada *linked list* berjalan lebih efisien dibandingkan pada *array* [2]. Menurut Triase, *linked list* dan variasinya seperti *multilist* termasuk struktur data standar di bidang informatika, dengan empat operasi dasar berupa penambahan, penghapusan, pencarian, dan pencetakan simpul [2].

*Multi linked list* merupakan sekumpulan *list* berbeda yang saling terhubung, di mana setiap elemen dapat membentuk *list* tersendiri [1]. Umumnya satu *list* berperan sebagai *list* induk dan *list* lainnya sebagai *list* anak [1]. Pada modul praktikum, hubungan ini dicontohkan lewat *list* pegawai sebagai *list* induk, dengan setiap elemen pegawai menunjuk ke satu *list* anak [1].

### B. Struktur Multi Linked List<br/>
*Double linked list* menambahkan pointer `prev` di samping `next` sehingga penelusuran dua arah menjadi lebih fleksibel daripada *single linked list*, meskipun membutuhkan alokasi memori ekstra [2]. Pada modul praktikum, struktur *multilist* menggunakan *doubly linked list* baik untuk *list* induk maupun *list* anak [1]. Setiap `elemen_list_anak` menyimpan `info`, `next`, dan `prev` yang dikelola oleh `listanak` melalui pointer `first` dan `last`, sedangkan `elemen_list_induk` menyimpan `info`, sebuah `listanak`, `next`, dan `prev` dengan pointer `first` dan `last` pada `listinduk` [1]. Suatu *list* dinyatakan kosong apabila `first` bernilai `Nil`, dan operasi primitifnya mencakup `ListEmpty`, `CreateList`, `alokasi`, `dealokasi`, `findElm`, `fFindElm`, `findBefore`, fungsi *insert* serta *delete* untuk induk maupun anak, `printInfo`, `nbList`, dan `delAll` [1].

### C. Operasi Insert<br/>
#### 1. Insert Anak
Sebelum menambahkan elemen anak, elemen induknya harus ditemukan terlebih dahulu [1]. Pada operasi *insert last*, elemen anak baru dialokasikan dengan `next` dan `prev` bernilai `Nil`, lalu elemen induknya dicari menggunakan `findElm` sebelum menelusuri *list* anak hingga elemen terakhir untuk menyambungkan elemen baru tersebut [1].

#### 2. Insert Induk
Penyisipan elemen induk menggunakan mekanisme yang sama dengan operasi *insert* pada *singly*, *doubly*, dan *circular linked list* [1].

### D. Operasi Delete<br/>
#### 1. Delete Anak
Penghapusan elemen anak juga memerlukan alamat elemen induknya seperti pada operasi *insert*, misalnya saat menghapus elemen terakhir pada *list* anak milik induk `peg 1` [1].

#### 2. Delete Induk
Menghapus sebuah elemen induk ikut menghapus seluruh elemen anak yang terhubung dengannya [1]. Prosesnya bekerja dengan menelusuri setiap node dalam *list* dan mendealokasinya satu per satu [2].

### E. Circular Linked List<br/>
Selain *singly* dan *doubly linked list*, struktur *list* juga mencakup *circular linked list* yang ujungnya saling terhubung kembali membentuk lingkaran [1, 2]. Berbeda dengan *double linked list* non-circular yang kedua ujungnya menunjuk ke `NULL` [2], pada *circular single linked list* pointer `First` menunjuk ke elemen pertama dan pointer `next` pada elemen terakhir menunjuk kembali ke `First` [1]. Pada implementasi di soal praktikum, setiap elemen *list* memiliki satu pointer `next`, sementara struktur `List` menyimpan satu pointer `First` [1].

### F. ADT dan Pemisahan File<br/>
Triase menjelaskan bahwa *Abstract Data Type* (ADT) mengemas struktur data beserta operasi yang berlaku di dalamnya sehingga pembuat dan pengguna ADT dapat bekerja terpisah melalui kesepakatan *interface* [2]. Dalam praktikum ini, implementasi ADT dipisahkan ke dalam tiga file, yaitu file *header* (`.h`) untuk deklarasi tipe data dan prototipe fungsi, file implementasi (`.cpp`) untuk definisi prosedur, serta file `main` untuk program utama.


## Guided 

### 1. Multi Linked List Menu Restoran (mll.h, mll.cpp, main.cpp)

**mll.h**
```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

**mll.cpp**
```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

**main.cpp**
```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02");
    cout << "---------------------------" << endl;
    findChildByID(L, "M01");
    cout << "---------------------------" << endl;
    findChildByID(L, "X99");
    cout << "---------------------------" << endl;
    cout << endl;

    cout << "=== TEST UPDATE ===" << endl;
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    printListInduk(L);
    cout << endl;
    printListAnak(L, Kat1);
    cout << endl;

    cout << "=== TEST DELETE ===" << endl;

    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```

### Output Guided :

##### Output 1
![Screenshot Output Guided 1](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul13/Output/Screenshot_Guided.png?raw=true)

penjelasan guided
Program ini mengimplementasikan *multi linked list* untuk mengelola daftar menu restoran ke dalam tiga file terpisah: `mll.h` untuk *struct* dan prototipe fungsi, `mll.cpp` untuk definisi prosedur, serta `main.cpp` untuk pengujian. *List* induk menyimpan data kategori makanan (`KategoriMakanan`), sedangkan tiap node kategori memiliki *list* anak (`L_Anak`) berisi daftar menu (`DataMakanan`).

Di dalam `mll.h`, `nodeChild` menyimpan `isidata`, `next`, dan `prev` di bawah `listAnak`, sementara `nodeParent` menyimpan `isidata`, `next`, `prev`, dan satu `listAnak` di bawah `listInduk` sesuai konsep *multilist* pada modul [1]. Status kekosongan kedua *list* diperiksa oleh `isEmptyInduk` dan `isEmptyAnak` ketika `first` bernilai `NULL`, sedangkan inisialisasinya dilakukan oleh `createListInduk` dan `createListAnak`. Alokasi node baru dijalankan lewat `alokasiNodeParent` (yang sekaligus menginisialisasi `L_Anak` kosong) dan `alokasiNodeChild`, lalu dibersihkan dari memori menggunakan `dealokasiNodeParent` serta `dealokasiNodeChild`.

Operasi pada *list* induk meliputi penyisipan (`insertFirstParent`, `insertLastParent`, dan `insertAfterParent` yang otomatis memanggil `insertLastParent` jika *node* sebelumnya adalah `last`), penghapusan (`deleteFirstParent`, `deleteLastParent`, `deleteAfterParent`), pencarian (`findParentByID`), dan pembaruan nama kategori (`updateDataParentByID`). Saat menghapus node induk, program memanggil `hapusListAnak` terlebih dahulu agar seluruh menu di bawah kategori tersebut ikut terhapus sebelum node induknya didealokasi [1]. Operasi serupa juga tersedia untuk *list* anak melalui `insertFirstChild`, `insertLastChild`, `insertAfterChild`, `deleteFirstChild`, `deleteLastChild`, `deleteAfterChild`, `findChildByID`, dan `updateDataChildByID` yang menerima parameter `L_Anak` milik induk terkait [1].

Untuk menampilkan data, program menyediakan `printStrukturMLL` untuk mencetak seluruh kategori beserta menunya, `printListInduk` untuk daftar kategori saja, dan `printListAnak` untuk daftar menu pada satu kategori tertentu. Adapun `hapusListAnak` dan `hapusListInduk` bertugas mengosongkan seluruh isi *list* secara bertahap sebagaimana prosedur penghapusan *double linked list* [2].

Pada `main()`, program memasukkan tiga kategori: `K01` Makanan Berat (`insertFirstParent`), `K02` Minuman (`insertAfterParent` setelah `K01`, yang mencetak pesan urutan terakhir karena `K01` saat itu merupakan `last`), dan `K03` Dessert (`insertLastParent`). Menu `M01` dan `M02` dimasukkan ke `K01`, `D01` dan `D02` ke `K02`, serta `S01` ke `K03`. Karena `D02` (Jus Alpukat) disisipkan menggunakan `insertFirstChild`, urutannya tampil sebelum `D01` (Es Teh Manis). Pengujian pencarian berhasil menemukan `K02` di posisi ke-2 dan `M01` pada `K01` di posisi ke-1, sementara `X99` tidak ditemukan. Selanjutnya, `K03` diperbarui menjadi Makanan Penutup dan `M01` diubah menjadi Nasgor Gila seharga `28000`. Di akhir eksekusi, `deleteFirstChild` menghapus `D02` dari `K02` dan `deleteLastParent` menghapus `K03` beserta anaknya, sehingga menyisakan `K01` dengan dua menu dan `K02` dengan satu menu (`D01`).

## Unguided 

### 2. (Perhatikan multilist.h, buat multilist.cpp untuk implementasi semua fungsi pada multilist.h, dan buat main.cpp untuk memanggil fungsi-fungsi tersebut)

Soal 2 dan soal 3 memakai ADT berbeda. Tiap soal punya file header, file implementasi, dan `main` sendiri, dan dikompilasi sendiri.

**multilist.h**
```C++
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

bool ListEmpty(listinduk L);
bool ListEmptyAnak(listanak L);

void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
bool fFindElm(listinduk L, address P);
bool fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

void delAll(listinduk &L);

#endif
```

**multilist.cpp**
```C++
#include "multilist.h"

bool ListEmpty(listinduk L) {
    return L.first == Nil;
}

bool ListEmptyAnak(listanak L) {
    return L.first == Nil;
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P) {
    address Q = new elemen_list_induk;
    Q->info = P;
    CreateListAnak(Q->lanak);
    Q->next = Nil;
    Q->prev = Nil;
    return Q;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak Q = new elemen_list_anak;
    Q->info = P;
    Q->next = Nil;
    Q->prev = Nil;
    return Q;
}

void dealokasi(address P) {
    address_anak Q;
    while (P->lanak.first != Nil) {
        delFirstAnak(P->lanak, Q);
        dealokasiAnak(Q);
    }
    delete P;
}

void dealokasiAnak(address_anak P) {
    delete P;
}

address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

bool fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

bool fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil) {
        if (Q->next == P) {
            return Q;
        }
        Q = Q->next;
    }
    return Nil;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if (Q->next == P && P->info == X) {
            return Q;
        }
        Q = Q->next;
    }
    return Nil;
}

void insertFirst(listinduk &L, address P) {
    if (L.first == Nil) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (Prec != Nil) {
        P->next = Prec->next;
        P->prev = Prec;
        if (Prec->next != Nil) {
            Prec->next->prev = P;
        } else {
            L.last = P;
        }
        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P) {
    if (L.first == Nil) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (L.first == Nil) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (Prec != Nil) {
        P->next = Prec->next;
        P->prev = Prec;
        if (Prec->next != Nil) {
            Prec->next->prev = P;
        } else {
            L.last = P;
        }
        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (L.first == Nil) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P) {
    if (L.first == Nil) {
        P = Nil;
    } else {
        P = L.first;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.first = P->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
    }
}

void delLast(listinduk &L, address &P) {
    if (L.first == Nil) {
        P = Nil;
    } else {
        P = L.last;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.last = P->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    if (Prec != Nil && Prec->next != Nil) {
        P = Prec->next;
        Prec->next = P->next;
        if (P->next != Nil) {
            P->next->prev = Prec;
        } else {
            L.last = Prec;
        }
        P->next = Nil;
        P->prev = Nil;
    } else {
        P = Nil;
    }
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    address Q = Nil;
    if (P != Nil) {
        if (P == L.first) {
            delFirst(L, Q);
        } else if (P == L.last) {
            delLast(L, Q);
        } else {
            delAfter(L, Q, P->prev);
        }
        dealokasi(Q);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    if (L.first == Nil) {
        P = Nil;
    } else {
        P = L.first;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.first = P->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    if (L.first == Nil) {
        P = Nil;
    } else {
        P = L.last;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.last = P->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    if (Prec != Nil && Prec->next != Nil) {
        P = Prec->next;
        Prec->next = P->next;
        if (P->next != Nil) {
            P->next->prev = Prec;
        } else {
            L.last = Prec;
        }
        P->next = Nil;
        P->prev = Nil;
    } else {
        P = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    address_anak Q = Nil;
    if (P != Nil) {
        if (P == L.first) {
            delFirstAnak(L, Q);
        } else if (P == L.last) {
            delLastAnak(L, Q);
        } else {
            delAfterAnak(L, Q, P->prev);
        }
        dealokasiAnak(Q);
    }
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "List induk kosong" << endl;
    } else {
        address P = L.first;
        while (P != Nil) {
            cout << "Induk : " << P->info << endl;
            cout << "  Anak : ";
            printInfoAnak(P->lanak);
            P = P->next;
        }
    }
}

int nbList(listinduk L) {
    int jumlah = 0;
    address P = L.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "(tidak ada anak)" << endl;
    } else {
        address_anak P = Lanak.first;
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }
        cout << endl;
    }
}

int nbListAnak(listanak Lanak) {
    int jumlah = 0;
    address_anak P = Lanak.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(listinduk &L) {
    address P;
    while (L.first != Nil) {
        delFirst(L, P);
        dealokasi(P);
    }
}
```

**main.cpp**
```C++
#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    insertLast(L, alokasi(1));
    insertLast(L, alokasi(2));
    insertLast(L, alokasi(3));

    address P1 = findElm(L, 1);
    insertLastAnak(P1->lanak, alokasiAnak(11));
    insertLastAnak(P1->lanak, alokasiAnak(12));
    insertLastAnak(P1->lanak, alokasiAnak(13));

    address P3 = findElm(L, 3);
    insertFirstAnak(P3->lanak, alokasiAnak(31));
    insertLastAnak(P3->lanak, alokasiAnak(33));
    address_anak A = findElm(P3->lanak, 31);
    insertAfterAnak(P3->lanak, alokasiAnak(32), A);

    cout << "--- ISI LIST SETELAH INSERT ---" << endl;
    printInfo(L);
    cout << "jumlah induk : " << nbList(L) << endl;
    cout << "jumlah anak induk 1 : " << nbListAnak(P1->lanak) << endl;
    cout << "jumlah anak induk 3 : " << nbListAnak(P3->lanak) << endl;
    cout << endl;

    cout << "--- PENCARIAN ---" << endl;
    cout << "induk 2 ada : " << fFindElm(L, findElm(L, 2)) << endl;
    cout << "induk 9 ada : " << (findElm(L, 9) != Nil) << endl;
    cout << "anak 12 ada di induk 1 : " << fFindElmanak(P1->lanak, findElm(P1->lanak, 12)) << endl;
    address_anak B = findElm(P1->lanak, 12);
    address_anak sebelum = findBeforeAnak(P1->lanak, 12, B);
    cout << "anak sebelum 12 : " << sebelum->info << endl;
    cout << "induk sebelum 3 : " << findBefore(L, P3)->info << endl;
    cout << endl;

    cout << "--- HAPUS ANAK ---" << endl;
    address_anak hapus;
    delFirstAnak(P1->lanak, hapus);
    dealokasiAnak(hapus);
    delLastAnak(P3->lanak, hapus);
    dealokasiAnak(hapus);
    delPAnak(P3->lanak, 32);
    printInfo(L);
    cout << endl;

    cout << "--- HAPUS INDUK 1 ---" << endl;
    delP(L, 1);
    printInfo(L);
    cout << "jumlah induk : " << nbList(L) << endl;
    cout << endl;

    delAll(L);
    cout << "--- SETELAH delAll ---" << endl;
    printInfo(L);
    cout << "jumlah induk : " << nbList(L) << endl;

    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul13/Output/1.png?raw=true)

penjelasan unguided 2
Implementasi pada `multilist.cpp` dan `main.cpp` mengikuti spesifikasi `multilist.h` yang mengacu pada Program 46 di modul praktikum dengan tiga penyesuaian: tipe `boolean` diubah menjadi `bool`, parameter `printInfo` dan `nbList` menggunakan `listinduk`, serta field `info` induk bertipe `infotypeinduk` [1].

Pengecekan kekosongan dan inisialisasi ditangani oleh `ListEmpty`, `ListEmptyAnak`, `CreateList`, dan `CreateListAnak` dengan memanfaatkan nilai `Nil`. Untuk manajemen memori, `alokasi` membentuk elemen induk beserta *list* anak kosong di dalamnya dan `alokasiAnak` membentuk elemen anak dengan pointer `next` serta `prev` bernilai `Nil`. Ketika node induk dihapus melalui `dealokasi`, seluruh elemen anak di dalamnya dibersihkan lebih dulu menggunakan `delFirstAnak` dan `dealokasiAnak` sebelum memori induk dibebaskan [1].

Operasi pencarian terbagi menjadi `findElm` untuk mencari elemen berdasarkan nilai `X`, `fFindElm` dan `fFindElmanak` untuk memverifikasi keberadaan alamat `P`, serta `findBefore` dan `findBeforeAnak` untuk mendapatkan elemen tepat sebelum `P` (mengembalikan `Nil` jika `P` merupakan elemen pertama). Untuk memanipulasi urutan node, `insertFirst`, `insertLast`, dan `insertAfter` mengatur keterkaitan pointer `next` dan `prev` pada *list* induk sekaligus memperbarui `last` bila penyisipan dilakukan di ujung akhir, sedangkan `insertFirstAnak`, `insertLastAnak`, dan `insertAfterAnak` menjalankan mekanisme yang sama pada *list* anak. Penghapusan node dikerjakan lewat `delFirst`, `delLast`, `delAfter`, dan versi anaknya (`delFirstAnak`, `delLastAnak`, `delAfterAnak`), lalu dibungkus oleh `delP` serta `delPAnak` agar elemen dapat dihapus langsung berdasarkan nilai `X`. Sementara itu, `printInfo` dan `printInfoAnak` menampilkan seluruh isi struktur, `nbList` dan `nbListAnak` menghitung jumlah node, dan `delAll` menghapus semua elemen induk beserta anaknya hingga *list* kosong.

Pada `main.cpp`, program menyisipkan induk `1`, `2`, dan `3` lewat `insertLast`. Induk `1` diisi anak `11`, `12`, dan `13` menggunakan `insertLastAnak`, sedangkan induk `3` diisi `31` (`insertFirstAnak`), `33` (`insertLastAnak`), dan `32` (`insertAfterAnak` setelah `31`) sehingga tersusun menjadi `31 32 33`. Hasil `nbList` menunjukkan `3` induk, dan `nbListAnak` menghasilkan `3` untuk induk `1` maupun induk `3`. Pada tahap pencarian, `fFindElm` untuk induk `2` dan `fFindElmanak` untuk anak `12` bernilai `1` (`true`), pencarian induk `9` bernilai `0` (`Nil`), `findBeforeAnak` sebelum `12` menghasilkan `11`, dan `findBefore` sebelum induk `3` menghasilkan `2`. Setelah anak `11` (`delFirstAnak`), `33` (`delLastAnak`), dan `32` (`delPAnak`) dihapus, induk `1` menyisakan anak `12` dan `13`, sedangkan induk `3` menyisakan `31`. Pemanggilan `delP(L, 1)` menghapus induk `1` beserta sisa anaknya sehingga jumlah induk berkurang menjadi `2`, dan `delAll(L)` mengosongkan seluruh *list* hingga jumlah induk menjadi `0`.

### 3. (Buatlah ADT Multi Linked List di dalam file circularlist.h, implementasikan di circularlist.cpp, lalu tambahkan fungsi createData dan coba di main.cpp)

Soal ini memakai ADT circular list untuk data mahasiswa. Fungsi `createData` berasal dari soal dan berada di `main.cpp`.

**circularlist.h**
```C++
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address First;
};

void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#endif
```

**circularlist.cpp**
```C++
#include "circularlist.h"

void createList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    } else {
        address Q = L.First;
        while (Q->next != L.First) {
            Q = Q->next;
        }
        P->next = L.First;
        Q->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (Prec != Nil) {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void insertLast(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    } else {
        address Q = L.First;
        while (Q->next != L.First) {
            Q = Q->next;
        }
        Q->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
    } else if (L.First->next == L.First) {
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    } else {
        address Q = L.First;
        while (Q->next != L.First) {
            Q = Q->next;
        }
        P = L.First;
        L.First = P->next;
        Q->next = L.First;
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    if (Prec == Nil || L.First == Nil) {
        P = Nil;
    } else if (Prec->next == L.First) {
        deleteFirst(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
    } else if (L.First->next == L.First) {
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    } else {
        address Q = L.First;
        while (Q->next->next != L.First) {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = L.First;
        P->next = Nil;
    }
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }
    address P = L.First;
    do {
        if (P->info.nim == x.nim) {
            return P;
        }
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) {
        cout << "List kosong" << endl;
    } else {
        address P = L.First;
        do {
            cout << "Nama : " << P->info.nama << endl;
            cout << "NIM  : " << P->info.nim << endl;
            cout << "L/P  : " << P->info.jenis_kelamin << endl;
            cout << "IPK  : " << P->info.ipk << endl;
            cout << endl;
            P = P->next;
        } while (P != L.First);
    }
}
```

**main2.cpp**
```C++
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk) {
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main() {
    List L, A, B, L2;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout << "coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);
    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);
    printInfo(L);
    return 0;
}
```

### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul13/Output/2.png?raw=true)

penjelasan unguided 3
Pada bagian ini, struktur *circular single linked list* dibangun dalam tiga file (`circularlist.h`, `circularlist.cpp`, dan `main.cpp`) untuk menyimpan data mahasiswa (`nama`, `nim`, `jenis_kelamin`, dan `ipk`). Setiap node `ElmList` memiliki pointer `next`, sementara struktur `List` menyimpan pointer `First`, dengan pointer `next` dari elemen terakhir selalu diarahkan kembali ke `First` sesuai Gambar 13-8 pada modul [1].

Inisialisasi `List` dilakukan oleh `createList` dengan mengisi `First` bernilai `Nil`, sedangkan `alokasi` dan `dealokasi` mengelola pembuatan serta penghapusan node di memori. Pada operasi penyisipan, jika *list* masih kosong, `insertFirst` dan `insertLast` sama-sama menjadikan elemen baru sebagai `First` sekaligus mengarahkan pointer `next`-nya ke dirinya sendiri. Jika *list* sudah berisi, kedua prosedur tersebut menelusuri elemen terakhir terlebih dahulu (node dengan `next == L.First`) agar sambungan sirkular tetap terjaga saat `First` diperbarui (`insertFirst`) atau elemen baru diletakkan di akhir (`insertLast`). Sementara itu, `insertAfter` menyisipkan node `P` tepat setelah `Prec` dengan memindahkan pointer `next` secara langsung.

Untuk penghapusan, `deleteFirst` dan `deleteLast` menangani tiga kondisi: *list* kosong menghasilkan `P = Nil`, *list* berisi satu elemen dikosongkan kembali menjadi `Nil`, dan *list* dengan lebih dari satu elemen memperbarui pointer `next` pada elemen terakhir (atau elemen sebelum terakhir pada `deleteLast`) agar tetap menunjuk ke `First`. Pada `deleteAfter`, jika node yang dihapus setelah `Prec` kebetulan merupakan `First`, fungsi langsung memanggil `deleteFirst` supaya pointer `First` ikut bergeser dengan benar. Penelusuran pada `findElm` dan `printInfo` menggunakan perulangan `do-while` dari `First` hingga kembali ke `First` untuk mencocokkan `nim` atau mencetak seluruh data mahasiswa.

Fungsi `createData` di `main.cpp` membungkus data parameter ke dalam `infotype` lalu memanggil `alokasi`. Selama eksekusi `main()`, Danu dimasukkan lewat `insertFirst`, Fahmi lewat `insertLast`, Bobi dan Ali lewat `insertFirst`, serta Gita lewat `insertLast`, menghasilkan urutan awal Ali, Bobi, Danu, Fahmi, dan Gita. Tiga data berikutnya disisipkan dengan `insertAfter` setelah posisi yang ditemukan `findElm`, yaitu Cindi setelah NIM `07` (Gita), Hilmi setelah NIM `02` (Bobi), dan Eli setelah NIM `04` (Danu), sehingga `printInfo` menampilkan urutan akhir Ali, Bobi, Hilmi, Danu, Eli, Fahmi, Gita, dan Cindi.

## Kesimpulan
Praktikum Modul 13 memperlihatkan penerapan *multi linked list* untuk memodelkan hubungan antara *list* induk dan *list* anak, serta *circular linked list* untuk pengelolaan data berantai tanpa ujung `NULL`. Pada bagian *guided*, setiap kategori menu restoran berperan sebagai node induk yang menyimpan *list* anak berisi daftar makanan, sehingga penghapusan kategori ikut menghapus seluruh menu di bawahnya. Pada Soal 2, seluruh primitif `multilist.h` berhasil diimplementasikan untuk operasi *insert*, *delete*, pencarian, dan penghitungan elemen pada kedua level *list*, termasuk pembebasan memori anak secara otomatis saat induk dihapus lewat `delP` dan `delAll`. Pada Soal 3, struktur *circular single linked list* data mahasiswa berjalan sesuai aturan pointer sirkular (`next` elemen terakhir menunjuk ke `First`), dengan `deleteFirst` dan `deleteLast` menangani kondisi *list* kosong, satu elemen, maupun banyak elemen.


## Referensi
[1] Modul Praktikum Struktur Data. (t.t.). Modul 13: Multi Linked List. Purwokerto: Telkom University Purwokerto.
<br>[2] Triase. (2020). Struktur Data: Diktat Edisi Revisi. Medan: Fakultas Sains dan Teknologi, Universitas Islam Negeri Sumatera Utara. Diakses pada 14 Desember 2026 melalui http://repository.uinsu.ac.id/9717/.
