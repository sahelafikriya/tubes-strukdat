// berliane
#include "tubes.h"

void createListChild(ListChild &LC) {
    LC.first = NULL;
}

adrChild findNetizen(ListChild LC, string idNetizen) {
    adrChild c = LC.first;
    while (c != NULL && c->info.idNetizen != idNetizen) {
        c = c->next;
    }
    return c;
}

// insert first pada single linked list
bool insertFirstNetizen(ListChild &LC, Netizen n) {
    if (findNetizen(LC, n.idNetizen) != NULL) {
        return false;
    }
    adrChild c = new elmChild;
    c->info = n;
    c->next = LC.first;
    LC.first = c;
    return true;
}

bool deleteNetizen(ListParent &LP, ListChild &LC, string idNetizen) {
    adrChild c = findNetizen(LC, idNetizen);
    if (c == NULL) {
        return false;
    }
    // putuskan relasi di semua group dulu agar tidak ada dangling pointer
    for (adrParent p = LP.first; p != NULL; p = p->next) {
        deleteRelasi(p, c);
    }
    if (LC.first == c) {
        LC.first = c->next;
    } else {
        adrChild prec = LC.first;
        while (prec->next != c) {
            prec = prec->next;
        }
        prec->next = c->next;
    }
    delete c;
    return true;
}

void showAllNetizen(ListChild LC, ListParent LP) {
    if (LC.first == NULL) {
        cout << "Belum ada data netizen." << endl;
        return;
    }
    for (adrChild c = LC.first; c != NULL; c = c->next) {
        int jml = 0;
        for (adrParent p = LP.first; p != NULL; p = p->next) {
            if (findRelasi(p, c) != NULL) jml++;
        }
        cout << "[" << c->info.idNetizen << "] " << c->info.nama
             << " (@" << c->info.username << ") - " << jml << " group" << endl;
    }
}
