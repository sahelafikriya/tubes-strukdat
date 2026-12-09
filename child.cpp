// berliane
#include "tubes.h"

void createListChild(ListChild &L) { L.first = NULL; }

adrChild newElmChild(Netizen x) {
    adrChild C = new elmChild;
    C->info = x; C->next = NULL;
    return C;
}

void insertChild(ListChild &L, adrChild C) {
    C->next = L.first;
    L.first = C;
}

void deleteChild(ListChild &L, string idNetizen) {
    // TODO: Berliane
}

void showChild(ListChild L) {
    for (adrChild C = L.first; C != NULL; C = C->next)
        cout << C->info.idNetizen << " - " << C->info.namaNetizen << endl;
}
