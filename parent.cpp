// sahela
#include "tubes.h"

void createListParent(ListParent &L) { L.first = NULL; }

adrParent newElmParent(Group x) {
    adrParent P = new elmParent;
    P->info = x; P->next = NULL; P->firstRelasi = NULL;
    return P;
}

void insertParent(ListParent &L, adrParent P) {
    P->next = L.first;
    L.first = P;
}

void deleteParent(ListParent &L, string idGroup) {
    // TODO: Sahela
}

void showParent(ListParent L) {
    for (adrParent P = L.first; P != NULL; P = P->next)
        cout << P->info.idGroup << " - " << P->info.namaGroup << endl;
}
