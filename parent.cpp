// sahela ( double linked list)
#include "tubes.h"

void createListParent(ListParent &LP) {
    LP.first = Nil;
    LP.last = Nil;
}

bool isEmptyParent(ListParent LP) {
    return LP.first == Nil;
}

adrParent alokasiGroup(Group g) {
    adrParent p = new elmParent;
    p->info = g;
    p->firstRelasi = Nil;
    p->next = Nil;
    p->prev = Nil;
    return p;
}

void dealokasiGroup(adrParent p) {
    delete p;
}

// insert last pada double linked list
void insertLastGroup(ListParent &LP, adrParent p) {
    if (isEmptyParent(LP)) {
        LP.first = p;
    } else {
        p->prev = LP.last;
        LP.last->next = p;
    }
    LP.last = p;
}

adrParent findGroup(ListParent LP, string idGroup) {
    adrParent p = LP.first;
    while (p != Nil && p->info.idGroup != idGroup) {
        p = p->next;
    }
    return p;
}

void delFirstGroup(ListParent &LP, adrParent &p) {
    p = LP.first;
    LP.first = p->next;
    if (LP.first != Nil) {
        LP.first->prev = Nil;
    } else {
        LP.last = Nil;
    }
    p->next = Nil;
}

// melepas elemen sesudah prec (bisa elemen tengah atau terakhir)
void delAfterGroup(ListParent &LP, adrParent &p, adrParent prec) {
    p = prec->next;
    prec->next = p->next;
    if (p->next != Nil) {
        p->next->prev = prec;
    } else {
        LP.last = prec;
    }
    p->next = Nil;
    p->prev = Nil;
}

bool deleteGroup(ListParent &LP, string idGroup) {
    adrParent p = findGroup(LP, idGroup);
    if (p == Nil) {
        return false;
    }
    deleteAllRelasi(p);          // netizen TIDAK ikut terhapus
    adrParent x;
    if (p == LP.first) {
        delFirstGroup(LP, x);
    } else {
        delAfterGroup(LP, x, p->prev);
    }
    dealokasiGroup(x);
    return true;
}

void delAllGroup(ListParent &LP) {
    while (!isEmptyParent(LP)) {
        adrParent p;
        delFirstGroup(LP, p);
        deleteAllRelasi(p);
        dealokasiGroup(p);
    }
}
//untuk menampilkan daftar grub di awal( revisi)
void showDaftarGroup (ListParent LP){
    cout << "DAFTAR GROUP :" << endl;
    if (isEmptyParent(LP)){
        cout << "  (belum ada daftar group )" << endl;
    }
    for (adrParent p= LP.first; p!= Nil; p =p->next){
        cout<< " [" << p->info.idGroup<<"]" << p->info.namaGroup<< endl;
    }
}
