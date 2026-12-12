// berliane
#include "tubes.h"

void createListNetizen(ListNetizen &LN) {
    LN.first = NULL;
}

adrNetizen newNetizen(int id, string nama, string username) {
    adrNetizen c = new Netizen;
    c->id = id;
    c->nama = nama;
    c->username = username;
    c->next = NULL;
    return c;
}

void insertFirstNetizen(ListNetizen &LN, adrNetizen c) {
    c->next = LN.first;
    LN.first = c;
}

adrNetizen findNetizen(ListNetizen LN, int id) {
    adrNetizen c = LN.first;
    while (c != NULL && c->id != id) {
        c = c->next;
    }
    return c;
}

void deleteNetizen(ListNetizen &LN, ListGroup LG, adrNetizen c) {
    // putuskan relasi netizen ini di semua group
    for (adrGroup p = LG.first; p != NULL; p = p->next) {
        deleteRelasi(p, c);
    }
    if (LN.first == c) {
        LN.first = c->next;
    } else {
        adrNetizen prec = LN.first;
        while (prec->next != c) {
            prec = prec->next;
        }
        prec->next = c->next;
    }
    delete c;
}

void showNetizen(ListNetizen LN) {
    if (LN.first == NULL) {
        cout << "Belum ada data netizen." << endl;
    }
    for (adrNetizen c = LN.first; c != NULL; c = c->next) {
        cout << "[" << c->id << "] " << c->nama << " (@" << c->username << ")" << endl;
    }
}
