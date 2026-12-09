// fatma
#include "tubes.h"

void insertRelasi(adrParent P, adrChild C) {
    adrRelasi R = new elmRelasi;
    R->child = C; R->next = P->firstRelasi;
    P->firstRelasi = R;
}

void deleteRelasi(adrParent P, string idNetizen) {
    // TODO: Fatma
}

adrParent findParent(ListParent L, string idGroup) {
    for (adrParent P = L.first; P != NULL; P = P->next)
        if (P->info.idGroup == idGroup) return P;
    return NULL;
}

adrChild findChild(ListChild L, string idNetizen) {
    for (adrChild C = L.first; C != NULL; C = C->next)
        if (C->info.idNetizen == idNetizen) return C;
    return NULL;
}

void showRelasi(ListParent L) {
    for (adrParent P = L.first; P != NULL; P = P->next) {
        cout << P->info.namaGroup << ":" << endl;
        for (adrRelasi R = P->firstRelasi; R != NULL; R = R->next)
            cout << "  - " << R->child->info.namaNetizen << endl;
    }
}

int countChildOfParent(adrParent P) {
    int n = 0;
    for (adrRelasi R = P->firstRelasi; R != NULL; R = R->next) n++;
    return n;
}
