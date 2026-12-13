// fatma
#include "tubes.h"

bool isEmptyRelasi(adrParent p) {
    return p->firstRelasi == Nil;
}

adrRelasi alokasiRelasi(adrChild c) {
    adrRelasi r = new Relasi;
    r->child = c;
    r->next = Nil;
    return r;
}

void dealokasiRelasi(adrRelasi r) {
    delete r;
}

void insertFirstRelasi(adrParent p, adrRelasi r) {
    r->next = p->firstRelasi;
    p->firstRelasi = r;
}

// insert after: r disisipkan sesudah prec
void insertAfterRelasi(adrRelasi r, adrRelasi prec) {
    r->next = prec->next;
    prec->next = r;
}

adrRelasi findRelasi(adrParent p, adrChild c) {
    adrRelasi r = p->firstRelasi;
    while (r != Nil && r->child != c) {
        r = r->next;
    }
    return r;
}

adrRelasi findBeforeRelasi(adrParent p, adrRelasi r) {
    if (r == p->firstRelasi) return Nil;
    adrRelasi prec = p->firstRelasi;
    while (prec != Nil && prec->next != r) {
        prec = prec->next;
    }
    return prec;
}

void delFirstRelasi(adrParent p, adrRelasi &r) {
    r = p->firstRelasi;
    p->firstRelasi = r->next;
    r->next = Nil;
}

void delAfterRelasi(adrRelasi &r, adrRelasi prec) {
    r = prec->next;
    prec->next = r->next;
    r->next = Nil;
}

bool deleteRelasi(adrParent p, adrChild c) {
    adrRelasi r = findRelasi(p, c);
    if (r == Nil) return false;
    adrRelasi x;
    if (r == p->firstRelasi) {
        delFirstRelasi(p, x);
    } else {
        delAfterRelasi(x, findBeforeRelasi(p, r));
    }
    dealokasiRelasi(x);
    return true;
}

void deleteAllRelasi(adrParent p) {
    while (!isEmptyRelasi(p)) {
        adrRelasi r;
        delFirstRelasi(p, r);
        dealokasiRelasi(r);
    }
}

// membentuk relasi: cek group, netizen, dan duplikat, lalu sisipkan
int insertRelasi(ListParent &LP, ListChild LC, string idGroup, string idNetizen) {
    adrParent p = findGroup(LP, idGroup);
    if (p == Nil) return 0;
    adrChild c = findNetizen(LC, idNetizen);
    if (c == Nil) return -1;
    if (findRelasi(p, c) != Nil) return -2;

    adrRelasi r = alokasiRelasi(c);
    if (isEmptyRelasi(p)) {
        insertFirstRelasi(p, r);
    } else {
        insertAfterRelasi(r, p->firstRelasi);   // sesudah relasi pertama
    }
    return 1;
}

int countMember(adrParent p) {
    int n = 0;
    for (adrRelasi r = p->firstRelasi; r != Nil; r = r->next) {
        n++;
    }
    return n;
}

static void printMember(adrParent p) {
    if (isEmptyRelasi(p)) {
        cout << "   (belum ada member)" << endl;
    }
    for (adrRelasi r = p->firstRelasi; r != Nil; r = r->next) {
        cout << "   - [" << r->child->info.idNetizen << "] " << r->child->info.nama
             << " (@" << r->child->info.username << ")" << endl;
    }
}

void showAllGroup(ListParent LP) {
    if (isEmptyParent(LP)) {
        cout << "Belum ada data group." << endl;
        return;
    }
    for (adrParent p = LP.first; p != Nil; p = p->next) {
        cout << "[" << p->info.idGroup << "] " << p->info.namaGroup
             << " (" << p->info.kategori << ") - " << countMember(p) << " member" << endl;
        printMember(p);
    }
}

void showGroupOfNetizen(ListParent LP, ListChild LC, string idNetizen) {
    adrChild c = findNetizen(LC, idNetizen);
    if (c == Nil) {
        cout << "Netizen tidak ditemukan." << endl;
        return;
    }
    cout << "Group yang diikuti " << c->info.nama << ":" << endl;
    bool ada = false;
    for (adrParent p = LP.first; p != Nil; p = p->next) {
        if (findRelasi(p, c) != Nil) {
            cout << "   - [" << p->info.idGroup << "] " << p->info.namaGroup
                 << " (" << p->info.kategori << ")" << endl;
            ada = true;
        }
    }
    if (!ada) {
        cout << "   (belum bergabung di group manapun)" << endl;
    }
}

void showNetizenOfGroup(ListParent LP, string idGroup) {
    adrParent p = findGroup(LP, idGroup);
    if (p == Nil) {
        cout << "Group tidak ditemukan." << endl;
        return;
    }
    cout << "Member group " << p->info.namaGroup << ":" << endl;
    printMember(p);
}

void showMaxMinGroup(ListParent LP) {
    if (isEmptyParent(LP)) {
        cout << "Belum ada data group." << endl;
        return;
    }
    int maks = countMember(LP.first);
    int mins = maks;
    for (adrParent p = LP.first->next; p != Nil; p = p->next) {
        int n = countMember(p);
        if (n > maks) maks = n;
        if (n < mins) mins = n;
    }
    cout << "Member paling banyak (" << maks << "):" << endl;
    for (adrParent p = LP.first; p != Nil; p = p->next) {
        if (countMember(p) == maks) cout << "   - " << p->info.namaGroup << endl;
    }
    cout << "Member paling sedikit (" << mins << "):" << endl;
    for (adrParent p = LP.first; p != Nil; p = p->next) {
        if (countMember(p) == mins) cout << "   - " << p->info.namaGroup << endl;
    }
}
