// sahela
#include "tubes.h"

void createListGroup(ListGroup &LG) {
    LG.first = NULL;
    LG.last = NULL;
}

adrGroup newGroup(int id, string nama, string kategori) {
    adrGroup p = new Group;
    p->id = id;
    p->nama = nama;
    p->kategori = kategori;
    p->firstRelasi = NULL;
    p->prev = NULL;
    p->next = NULL;
    return p;
}

void insertLastGroup(ListGroup &LG, adrGroup p) {
    if (LG.first == NULL) {
        LG.first = p;
        LG.last = p;
    } else {
        p->prev = LG.last;
        LG.last->next = p;
        LG.last = p;
    }
}

adrGroup findGroup(ListGroup LG, int id) {
    adrGroup p = LG.first;
    while (p != NULL && p->id != id) {
        p = p->next;
    }
    return p;
}

void deleteGroup(ListGroup &LG, adrGroup p) {
    deleteAllRelasi(p);
    if (p->prev != NULL) {
        p->prev->next = p->next;
    } else {
        LG.first = p->next;
    }
    if (p->next != NULL) {
        p->next->prev = p->prev;
    } else {
        LG.last = p->prev;
    }
    delete p;
}

void showGroup(ListGroup LG) {
    if (LG.first == NULL) {
        cout << "Belum ada data group." << endl;
    }
    for (adrGroup p = LG.first; p != NULL; p = p->next) {
        cout << "[" << p->id << "] " << p->nama << " (" << p->kategori << ")" << endl;
    }
}
