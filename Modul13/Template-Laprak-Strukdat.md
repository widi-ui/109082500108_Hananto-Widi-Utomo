# <h1 align="center">Laporan Praktikum Modul 13 - Multi Linked List</h1>
<p align="center">Hananto Widi Utomo - 109082500108 </p>

## Dasar Teori

### A. Linked List dan Multi Linked List<br/>
Linked list adalah sejumlah node yang dihubungkan secara linier dengan bantuan pointer [2]. Linked list memakai alokasi penyimpanan dinamis, dan penyisipan serta penghapusan datanya lebih efisien daripada array [2]. Operasi dasarnya meliputi menambah simpul, menghapus simpul, mencari informasi, dan mencetak simpul [2]. Triase menyebut list linier (linked list) beserta variasinya, multilist, sebagai struktur data standar di bidang informatika [2].

Multi list adalah sekumpulan list yang berbeda dan saling berhubungan. Tiap elemen dalam multi linked list dapat membentuk list sendiri, dan biasanya ada list induk serta list anak [1]. Contoh pada materi memakai list pegawai sebagai list induk, dan tiap elemen pegawai menunjuk satu list anak [1].

### B. Struktur Multi Linked List<br/>
Double linked list menambahkan pointer `prev` di samping `next`, sehingga lebih fleksibel daripada single linked list, tetapi memakai memori tambahan [2]. Multilist pada materi memakai bentuk doubly linked list ini untuk list induk maupun list anak [1]. Elemen anak (`elemen_list_anak`) berisi `info`, `next`, dan `prev`, dan `listanak` menyimpan pointer `first` dan `last` [1]. Elemen induk (`elemen_list_induk`) berisi `info`, satu `listanak`, `next`, dan `prev`, dan `listinduk` menyimpan pointer `first` dan `last` [1]. List kosong bila `first` bernilai `Nil` [1]. Primitif yang dicontohkan meliputi `ListEmpty`, `CreateList`, `alokasi`, `dealokasi`, `findElm`, `fFindElm`, `findBefore`, fungsi insert dan delete untuk induk dan anak, `printInfo`, `nbList`, dan `delAll` [1].

### C. Operasi Insert<br/>
#### 1. Insert Anak
Penambahan elemen anak memerlukan elemen induknya lebih dulu [1]. Pada insert last, elemen anak baru berada di posisi terakhir list anak milik induk itu [1]. Langkahnya: mengalokasikan elemen anak dengan `next` dan `prev` bernilai `Nil`, mencari elemen induk dengan `findElm`, lalu menelusuri list anak sampai elemen terakhir dan menyambungkan elemen baru di sana [1].

#### 2. Insert Induk
Insert elemen induk memakai konsep yang sama dengan insert pada singly, doubly, dan circular linked list [1].

### D. Operasi Delete<br/>
#### 1. Delete Anak
Seperti insert anak, delete anak memerlukan induknya lebih dulu [1]. Materi mencontohkan delete last pada elemen anak milik induk peg 1 [1].

#### 2. Delete Induk
Saat elemen induk dihapus, seluruh anak dari induk tersebut ikut dihapus [1]. Pada double linked list, prosedur penghapusan semua data menelusuri list dan menghapus node satu per satu [2].

### E. Circular Linked List<br/>
Materi menyebut circular linked list sebagai salah satu jenis list, bersama singly dan doubly linked list [1]. Triase menyebut double linked list punya dua jenis, yaitu non circular dan circular [2]. Pada double linked list non circular, kedua ujung list menunjuk ke NULL [2]. Gambar 13-8 pada materi memperlihatkan list sirkular: `First` menunjuk elemen pertama, dan elemen terakhir menunjuk kembali ke elemen pertama [1]. Elemen list pada soal hanya punya pointer `next`, dan `List` hanya menyimpan `First` [1].

### F. ADT dan Pemisahan File<br/>
Menurut Triase, ADT mengemas struktur data sekaligus operasi yang dapat dilakukan terhadapnya [2]. Pembuatan dan pemakaian ADT dapat dilakukan secara terpisah [2]. Pada praktikum ini ADT dibagi menjadi file header (`.h`) untuk tipe dan prototype, file implementasi (`.cpp`) untuk isi prosedur, dan file `main` untuk program utama.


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
Program ini membuat multi linked list untuk menu restoran. List induk menyimpan kategori makanan, dan tiap kategori punya list anak berisi menu makanan. Program terbagi menjadi tiga file: `mll.h` berisi struct dan prototype, `mll.cpp` berisi isi prosedur, dan `main.cpp` berisi program utama.

`mll.h` mendefinisikan `DataMakanan` (id, nama, dan harga) dan `KategoriMakanan` (id dan nama). `nodeChild` berisi `isidata`, `next`, dan `prev`, dan `listAnak` menyimpan `first` dan `last`. `nodeParent` berisi `isidata`, `next`, `prev`, dan satu `listAnak` bernama `L_Anak`, dan `listInduk` menyimpan `first` dan `last`. Susunan ini mengikuti ADT multilist pada materi, yang memberi tiap elemen induk satu list anak [1].

`isEmptyInduk` dan `isEmptyAnak` mengembalikan `true` bila `first` bernilai `NULL`. `createListInduk` dan `createListAnak` mengisi `first` dan `last` dengan `NULL`. `alokasiNodeParent` dan `alokasiNodeChild` membuat node baru dengan `new`, mengisi datanya, dan mengisi `next` serta `prev` dengan `NULL`. `alokasiNodeParent` juga membuat list anak yang kosong untuk node itu. `dealokasiNodeParent` dan `dealokasiNodeChild` menghapus node dan mengisi pointer dengan `NULL`.

Pada list induk, `insertFirstParent` dan `insertLastParent` memasang node di awal dan di akhir list. `insertAfterParent` menyisipkan node setelah node tertentu, dan memanggil `insertLastParent` bila node tersebut adalah `last`. `deleteFirstParent`, `deleteLastParent`, dan `deleteAfterParent` melepas node dari list induk, memanggil `hapusListAnak` untuk menghapus seluruh anaknya, lalu mendealokasi node itu. Aturan ini sama dengan delete induk pada materi [1]. `findParentByID` menelusuri list induk dan menampilkan posisi serta nama kategori yang cocok dengan ID. `updateDataParentByID` mengganti nama kategori dari ID yang dicari.

Pada list anak, `insertFirstChild`, `insertLastChild`, `insertAfterChild`, `deleteFirstChild`, `deleteLastChild`, dan `deleteAfterChild` bekerja dengan cara yang sama pada `listAnak`. Prosedur ini menerima `L_Anak` milik induk, sehingga program harus memegang induknya lebih dulu, sesuai materi [1]. `findChildByID` menelusuri semua induk beserta list anaknya sampai ID cocok, lalu menampilkan data anak dan data induknya. `updateDataChildByID` mencari anak dengan cara yang sama dan mengganti nama serta harga.

`printStrukturMLL` menampilkan semua induk beserta anak-anaknya. `printListInduk` menampilkan induk saja, dan `printListAnak` menampilkan anak dari satu induk. `hapusListAnak` menghapus semua node anak satu per satu, mirip prosedur `clear` pada double linked list di Triase [2]. `hapusListInduk` menghapus anak tiap induk dengan `hapusListAnak`, lalu menghapus induknya.

Di `main()`, program membuat list induk dan tiga kategori: K01 Makanan Berat (`insertFirstParent`), K02 Minuman (`insertAfterParent` setelah K01), dan K03 Dessert (`insertLastParent`). Karena K01 adalah node terakhir saat K02 masuk, pesan yang muncul menyebut K02 masuk di urutan terakhir. Menu M01 dan M02 masuk ke K01, D01 dan D02 masuk ke K02, dan S01 masuk ke K03. D02 (Jus Alpukat) masuk dengan `insertFirstChild`, jadi tampil sebelum D01 (Es Teh Manis). `printStrukturMLL` menampilkan seluruh struktur. Pada bagian pencarian, `findParentByID` menemukan K02 di posisi ke-2, `findChildByID` menemukan M01 di K01 posisi ke-1, dan ID X99 menghasilkan pesan tidak ditemukan. Pada bagian update, K03 berganti nama menjadi Makanan Penutup, dan M01 berganti menjadi Nasgor Gila dengan harga 28000. Pada bagian delete, `deleteFirstChild` menghapus D02 dari K02, dan `deleteLastParent` menghapus K03 beserta anaknya. Tampilan akhir menyisakan K01 dengan dua menu dan K02 dengan satu menu, yaitu D01.

## Unguided 

### 2. (Perhatikan multilist.h, buat multilist.cpp untuk implementasi semua fungsi pada multilist.h, dan buat main.cpp untuk memanggil fungsi-fungsi tersebut)

Soal 2 dan soal 3 memakai ADT yang berbeda, jadi masing-masing punya file header, file implementasi, dan `main` sendiri, dan keduanya dikompilasi terpisah.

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
![Screenshot Output Unguided 2_1](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul13/Output/Screenshot_2.png?raw=true)

penjelasan unguided 2
Soal ini meminta implementasi semua fungsi pada `multilist.h`, dan `main.cpp` yang memanggil fungsi-fungsi itu. `multilist.h` mengikuti program 46 pada materi [1] dengan tiga penyesuaian: tipe `boolean` diganti `bool`, `printInfo` dan `nbList` menerima `listinduk` karena tipe `list` pada materi tidak terdefinisi, dan `info` induk bertipe `infotypeinduk`.

`ListEmpty` dan `ListEmptyAnak` mengembalikan `true` bila `first` bernilai `Nil`, dan `CreateList` serta `CreateListAnak` mengisi `first` dan `last` dengan `Nil`. `alokasi` membuat elemen induk dengan list anak yang kosong, dan `alokasiAnak` membuat elemen anak. Kedua fungsi mengisi `next` dan `prev` dengan `Nil`. `dealokasi` menghapus seluruh anak dari elemen induk lebih dulu, baru menghapus elemen induknya, sedangkan `dealokasiAnak` menghapus satu elemen anak.

`findElm` menelusuri list induk atau list anak dan mengembalikan alamat elemen dengan `info` yang sama dengan `X`, atau `Nil` bila tidak ada. `fFindElm` dan `fFindElmanak` mengecek apakah ada elemen dengan alamat `P`. `findBefore` mengembalikan elemen sebelum `P`, dan `Nil` bila `P` berada di awal list. `findBeforeAnak` bekerja sama pada list anak dan hanya mengembalikan hasil bila `info` dari `P` sama dengan `X`.

`insertFirst`, `insertLast`, dan `insertAfter` memasang elemen induk dengan mengatur `next` dan `prev`, dan `insertAfter` memperbarui `last` bila `Prec` adalah elemen terakhir. Prosedur `insertFirstAnak`, `insertLastAnak`, dan `insertAfterAnak` bekerja sama pada list anak. `delFirst`, `delLast`, dan `delAfter` melepas elemen induk dari list dan menyimpan alamatnya di `P`, sedangkan `delFirstAnak`, `delLastAnak`, dan `delAfterAnak` melakukan hal yang sama pada list anak. `delP` mencari induk dengan `info` sama dengan `X`, melepasnya dari list dengan prosedur delete di atas, lalu memanggil `dealokasi` sehingga anak-anaknya ikut terhapus, sesuai aturan delete induk pada materi [1]. `delPAnak` mencari dan menghapus anak dengan `info` sama dengan `X`.

`printInfo` menampilkan tiap induk beserta isi list anaknya lewat `printInfoAnak`, atau pesan bila list kosong. `nbList` dan `nbListAnak` menghitung elemen dengan menelusuri list. `delAll` menghapus induk pertama berulang kali dengan `delFirst` dan `dealokasi` sampai list kosong.

Di `main.cpp`, program meng-insert induk 1, 2, dan 3 dengan `insertLast`. Induk 1 mendapat anak 11, 12, dan 13 lewat `insertLastAnak`. Induk 3 mendapat anak 31 dengan `insertFirstAnak`, anak 33 dengan `insertLastAnak`, dan anak 32 dengan `insertAfterAnak` setelah 31, sehingga urutannya 31, 32, 33. `printInfo` menampilkan ketiga induk, dan `nbList` menghasilkan 3. `nbListAnak` menghasilkan 3 untuk induk 1 dan induk 3. Pada bagian pencarian, `fFindElm` untuk induk 2 menghasilkan 1, `findElm` untuk induk 9 menghasilkan `Nil`, `fFindElmanak` untuk anak 12 menghasilkan 1, `findBeforeAnak` untuk anak 12 menghasilkan anak 11, dan `findBefore` untuk induk 3 menghasilkan induk 2. Pada bagian hapus anak, `delFirstAnak` membuang 11 dari induk 1, `delLastAnak` membuang 33 dari induk 3, dan `delPAnak` membuang 32 dari induk 3. Induk 1 tersisa dengan anak 12 dan 13, dan induk 3 tersisa dengan anak 31. `delP` untuk induk 1 menghapus induk itu beserta anak 12 dan 13, dan `nbList` menghasilkan 2. `delAll` mengosongkan list, sehingga `printInfo` menampilkan "List induk kosong" dan `nbList` menghasilkan 0.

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

**main.cpp**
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
![Screenshot Output Unguided 3_1](https://github.com/widi-ui/109082500108_Hananto-Widi-Utomo/blob/main/Modul13/Output/Screenshot_3.png?raw=true)

penjelasan unguided 3
Soal ini meminta ADT circular list untuk data mahasiswa dengan 11 prosedur dan fungsi, serta fungsi `createData` dan `main` untuk mengujinya. `circularlist.h` berisi `struct mahasiswa` (nama, nim, jenis kelamin, dan ipk), `typedef` untuk `infotype` dan `address`, `struct ElmList` (field `info` dan `next`), dan `struct List` yang menyimpan `First`. `circularlist.cpp` berisi isi prosedur. Pada list sirkular, `next` elemen terakhir menunjuk ke `First` (Gambar 13-8) [1].

`createList` mengisi `First` dengan `Nil`. `alokasi` membuat elemen baru dengan `info` dari `x` dan `next` bernilai `Nil`, dan `dealokasi` menghapus elemen lalu mengisi pointer dengan `Nil`. `insertFirst` pada list kosong menjadikan elemen baru sebagai `First` dan mengarahkan `next` elemen itu ke dirinya sendiri. Pada list berisi, prosedur menelusuri sampai elemen terakhir, yaitu elemen yang `next`-nya sama dengan `First`. Prosedur lalu mengisi `next` elemen baru dengan `First` lama, mengarahkan `next` elemen terakhir ke elemen baru, dan memindahkan `First` ke elemen baru. `insertLast` pada list kosong bekerja seperti `insertFirst`. Pada list berisi, prosedur menelusuri sampai elemen terakhir, mengarahkan `next` elemen terakhir ke elemen baru, dan mengisi `next` elemen baru dengan `First`. `insertAfter` menyisipkan `P` setelah `Prec` dengan mengisi `next` dari `P` dengan `next` milik `Prec`, lalu mengarahkan `next` dari `Prec` ke `P`.

`deleteFirst` menangani tiga kasus. List kosong menghasilkan `P` bernilai `Nil`. List satu elemen menjadi kosong. Pada list yang lebih panjang, prosedur menelusuri sampai elemen terakhir, memindahkan `First` ke elemen berikutnya, dan mengarahkan `next` elemen terakhir ke `First` yang baru. `deleteLast` menangani kasus kosong dan satu elemen dengan cara yang sama. Pada list yang lebih panjang, prosedur mencari elemen sebelum elemen terakhir, lalu mengarahkan `next` elemen itu ke `First`. `deleteAfter` melepas elemen setelah `Prec`. Bila elemen itu adalah `First`, prosedur memanggil `deleteFirst` supaya `First` ikut berpindah. `findElm` menelusuri list dari `First` sampai kembali ke `First`, membandingkan `nim`, dan mengembalikan alamat elemen yang cocok atau `Nil` bila tidak ada. `printInfo` menampilkan nama, NIM, jenis kelamin, dan IPK tiap mahasiswa dari `First` sampai kembali ke `First`, atau pesan bila list kosong.

`createData` mengisi `infotype` dari parameternya, lalu memanggil `alokasi` dan mengembalikan alamat elemen. Di `main()`, Danu masuk dengan `insertFirst`, Fahmi dengan `insertLast`, Bobi dengan `insertFirst`, Ali dengan `insertFirst`, dan Gita dengan `insertLast`, sehingga urutan list menjadi Ali, Bobi, Danu, Fahmi, Gita. Tiga elemen berikutnya masuk dengan `insertAfter` setelah elemen yang dicari lewat `findElm`. Cindi masuk setelah NIM 07 (Gita), Hilmi setelah NIM 02 (Bobi), dan Eli setelah NIM 04 (Danu). `printInfo` menampilkan urutan akhir: Ali, Bobi, Hilmi, Danu, Eli, Fahmi, Gita, Cindi.

## Kesimpulan
Praktikum Modul 13 membahas multi linked list, yaitu sekumpulan list yang saling berhubungan dengan list induk dan list anak. Di guided, saya membuat multi linked list menu restoran. Tiap kategori makanan (induk) punya list menu (anak), dan penghapusan kategori ikut menghapus semua menunya. Di soal 2, saya mengimplementasikan seluruh fungsi pada `multilist.h`: insert, delete, pencarian, dan penghitungan pada list induk dan list anak. `delP` dan `delAll` menghapus anak bersama induknya. Di soal 3, saya mengimplementasikan circular list mahasiswa, tempat `next` elemen terakhir menunjuk ke `First`. Prosedurnya mencakup insert, delete, pencarian berdasarkan NIM, dan tampil data. `deleteFirst` dan `deleteLast` menangani tiga kasus: list kosong, satu elemen, dan lebih dari satu elemen.


## Referensi
[1] Modul Praktikum Struktur Data. (t.t.). Modul 13: Multi Linked List. Purwokerto: Telkom University Purwokerto.
<br>[2] Triase. (2020). Struktur Data: Diktat Edisi Revisi. Medan: Fakultas Sains dan Teknologi, Universitas Islam Negeri Sumatera Utara. Diakses pada 14 Desember 2026 melalui http://repository.uinsu.ac.id/9717/.
