// fatma
#include "tubes.h"

adrRelasi findRelasi(adrGroup p, adrNetizen c) {
    adrRelasi r = p->firstRelasi;
    while (r != NULL && r->netizen != c) {
        r = r->next;
    }
    return r;
}

bool insertRelasi(adrGroup p, adrNetizen c) {
    if (findRelasi(p, c) != NULL) {
        return false; 
    }
    adrRelasi r = new Relasi;
    r->netizen = c;
    if (p->firstRelasi == NULL || c->id < p->firstRelasi->netizen->id) {
        r->next = p->firstRelasi;
        p->firstRelasi = r;
    } else {
        adrRelasi prec = p->firstRelasi;
        while (prec->next != NULL && prec->next->netizen->id < c->id) {
            prec = prec->next;
        }
        r->next = prec->next;
        prec->next = r;
    }
    return true;
}

bool deleteRelasi(adrGroup p, adrNetizen c) {
    adrRelasi r = p->firstRelasi;
    adrRelasi prec = NULL;
    while (r != NULL && r->netizen != c) {
        prec = r;
        r = r->next;
    }
    if (r == NULL) {
        return false;
    }
    if (prec == NULL) {
        p->firstRelasi = r->next;
    } else {
        prec->next = r->next;
    }
    delete r;
    return true;
}

void deleteAllRelasi(adrGroup p) {
    while (p->firstRelasi != NULL) {
        deleteRelasi(p, p->firstRelasi->netizen);
    }
}

int countMember(adrGroup p) {
    int n = 0;
    for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next) {
        n++;
    }
    return n;
}

void showMember(adrGroup p) {
    if (p->firstRelasi == NULL) {
        cout << "   (belum ada member)" << endl;
    }
    for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next) {
        cout << "   - [" << r->netizen->id << "] " << r->netizen->nama << endl;
    }
}

void showAll(ListGroup LG) {
    if (LG.first == NULL) {
        cout << "Belum ada data group." << endl;
    }
    for (adrGroup p = LG.first; p != NULL; p = p->next) {
        cout << "[" << p->id << "] " << p->nama << endl;
        showMember(p);
    }
}

void showGroupOfNetizen(ListGroup LG, adrNetizen c) {
    bool ada = false;
    for (adrGroup p = LG.first; p != NULL; p = p->next) {
        if (findRelasi(p, c) != NULL) {
            cout << "   - [" << p->id << "] " << p->nama << endl;
            ada = true;
        }
    }
    if (!ada) {
        cout << "   (belum bergabung di group mana pun)" << endl;
    }
}

void showMostAndLeast(ListGroup LG) {
    if (LG.first == NULL) {
        cout << "Belum ada data group." << endl;
        return;
    }
    int maks = countMember(LG.first);
    int mins = maks;
    for (adrGroup p = LG.first->next; p != NULL; p = p->next) {
        int n = countMember(p);
        if (n > maks) maks = n;
        if (n < mins) mins = n;
    }
    cout << "Member paling banyak (" << maks << "):" << endl;
    for (adrGroup p = LG.first; p != NULL; p = p->next) {
        if (countMember(p) == maks) cout << "   - " << p->nama << endl;
    }
    cout << "Member paling sedikit (" << mins << "):" << endl;
    for (adrGroup p = LG.first; p != NULL; p = p->next) {
        if (countMember(p) == mins) cout << "   - " << p->nama << endl;
    }
}
