// berliane (singgle linked list)
#include "tubes.h"

void createListChild(ListChild &LC) {
    LC.first = Nil;
}

bool isEmptyChild(ListChild LC) {
    return LC.first == Nil;
}

adrChild alokasiNetizen(Netizen n) {
    adrChild c = new elmChild;
    c->info = n;
    c->next = Nil;
    return c;
}

void dealokasiNetizen(adrChild c) {
    delete c;
}

// insert first pada single linked list
void insertFirstNetizen(ListChild &LC, adrChild c) {
    c->next = LC.first;
    LC.first = c;
}

adrChild findNetizen(ListChild LC, string idNetizen) {
    adrChild c = LC.first;
    while (c != Nil && c->info.idNetizen != idNetizen) {
        c = c->next;
    }
    return c;
}

adrChild findBeforeNetizen(ListChild LC, adrChild c) {
    if (c == LC.first) return Nil;
    adrChild prec = LC.first;
    while (prec != Nil && prec->next != c) {
        prec = prec->next;
    }
    return prec;
}

void delFirstNetizen(ListChild &LC, adrChild &c) {
    c = LC.first;
    LC.first = c->next;
    c->next = Nil;
}

void delAfterNetizen(ListChild &LC, adrChild &c, adrChild prec) {
    c = prec->next;
    prec->next = c->next;
    c->next = Nil;
}

bool deleteNetizen(ListParent &LP, ListChild &LC, string idNetizen) {
    adrChild c = findNetizen(LC, idNetizen);
    if (c == Nil) {
        return false;
    }
    // putuskan relasi di semua group dulu agar tidak ada dangling pointer
    for (adrParent p = LP.first; p != Nil; p = p->next) {
        deleteRelasi(p, c);
    }
    adrChild x;
    if (c == LC.first) {
        delFirstNetizen(LC, x);
    } else {
        delAfterNetizen(LC, x, findBeforeNetizen(LC, c));
    }
    dealokasiNetizen(x);
    return true;
}

void delAllNetizen(ListChild &LC) {
    while (!isEmptyChild(LC)) {
        adrChild c;
        delFirstNetizen(LC, c);
        dealokasiNetizen(c);
    }
}
//untuk menampilkan daftar netizen di awal( revisi)
void showDaftarNetizen(ListChild LC) {
    cout << "DAFTAR NETIZEN :" << endl;
    if (isEmptyChild(LC)) {
        cout << "   (belum ada netizen)" << endl;
    }
    for (adrChild c = LC.first; c != Nil; c = c->next) {
        cout << "   [" << c->info.idNetizen << "] " << c->info.nama
             << " (@" << c->info.username << ")" << endl;
    }
}
    

