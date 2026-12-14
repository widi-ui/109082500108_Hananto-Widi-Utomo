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