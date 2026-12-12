// fatma
#include "tubes.h"

adrRelasi findRelasi(adrParent p, adrChild c) {
    adrRelasi r = p->firstRelasi;
    while (r != NULL && r->child != c) {
        r = r->next;
    }
    return r;
}

// insert after: relasi baru disisipkan setelah relasi pertama
int insertRelasi(ListParent &LP, ListChild LC, string idGroup, string idNetizen) {
    adrParent p = findGroup(LP, idGroup);
    if (p == NULL) return 0;
    adrChild c = findNetizen(LC, idNetizen);
    if (c == NULL) return -1;
    if (findRelasi(p, c) != NULL) return -2;

    adrRelasi r = new Relasi;
    r->child = c;
    if (p->firstRelasi == NULL) {
        r->next = NULL;
        p->firstRelasi = r;
    } else {
        r->next = p->firstRelasi->next;
        p->firstRelasi->next = r;
    }
    return 1;
}

bool deleteRelasi(adrParent p, adrChild c) {
    adrRelasi r = p->firstRelasi;
    adrRelasi prec = NULL;
    while (r != NULL && r->child != c) {
        prec = r;
        r = r->next;
    }
    if (r == NULL) return false;
    if (prec == NULL) {
        p->firstRelasi = r->next;
    } else {
        prec->next = r->next;
    }
    delete r;
    return true;
}

void deleteAllRelasi(adrParent p) {
    while (p->firstRelasi != NULL) {
        adrRelasi r = p->firstRelasi;
        p->firstRelasi = r->next;
        delete r;
    }
}

int countMember(adrParent p) {
    int n = 0;
    for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next) {
        n++;
    }
    return n;
}

static void printMember(adrParent p) {
    if (p->firstRelasi == NULL) {
        cout << "   (belum ada member)" << endl;
    }
    for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next) {
        cout << "   - [" << r->child->info.idNetizen << "] " << r->child->info.nama
             << " (@" << r->child->info.username << ")" << endl;
    }
}

void showAllGroup(ListParent LP) {
    if (LP.first == NULL) {
        cout << "Belum ada data group." << endl;
        return;
    }
    for (adrParent p = LP.first; p != NULL; p = p->next) {
        cout << "[" << p->info.idGroup << "] " << p->info.namaGroup
             << " (" << p->info.kategori << ") - " << countMember(p) << " member" << endl;
        printMember(p);
    }
}

void showGroupOfNetizen(ListParent LP, ListChild LC, string idNetizen) {
    adrChild c = findNetizen(LC, idNetizen);
    if (c == NULL) {
        cout << "Netizen tidak ditemukan." << endl;
        return;
    }
    cout << "Group yang diikuti " << c->info.nama << ":" << endl;
    bool ada = false;
    for (adrParent p = LP.first; p != NULL; p = p->next) {
        if (findRelasi(p, c) != NULL) {
            cout << "   - [" << p->info.idGroup << "] " << p->info.namaGroup
                 << " (" << p->info.kategori << ")" << endl;
            ada = true;
        }
    }
    if (!ada) {
        cout << "   (belum bergabung di group mana pun)" << endl;
    }
}

void showNetizenOfGroup(ListParent LP, string idGroup) {
    adrParent p = findGroup(LP, idGroup);
    if (p == NULL) {
        cout << "Group tidak ditemukan." << endl;
        return;
    }
    cout << "Member group " << p->info.namaGroup << ":" << endl;
    printMember(p);
}

void showMaxMinGroup(ListParent LP) {
    if (LP.first == NULL) {
        cout << "Belum ada data group." << endl;
        return;
    }
    int maks = countMember(LP.first);
    int mins = maks;
    for (adrParent p = LP.first->next; p != NULL; p = p->next) {
        int n = countMember(p);
        if (n > maks) maks = n;
        if (n < mins) mins = n;
    }
    cout << "Member paling banyak (" << maks << "):" << endl;
    for (adrParent p = LP.first; p != NULL; p = p->next) {
        if (countMember(p) == maks) cout << "   - " << p->info.namaGroup << endl;
    }
    cout << "Member paling sedikit (" << mins << "):" << endl;
    for (adrParent p = LP.first; p != NULL; p = p->next) {
        if (countMember(p) == mins) cout << "   - " << p->info.namaGroup << endl;
    }
}
