// sahela
#include "tubes.h"

void createListParent(ListParent &LP) {
    LP.first = NULL;
    LP.last = NULL;
}

adrParent findGroup(ListParent LP, string idGroup) {
    adrParent p = LP.first;
    while (p != NULL && p->info.idGroup != idGroup) {
        p = p->next;
    }
    return p;
}

// insert last pada double linked list
bool insertLastGroup(ListParent &LP, Group g) {
    if (findGroup(LP, g.idGroup) != NULL) {
        return false;
    }
    adrParent p = new elmParent;
    p->info = g;
    p->firstRelasi = NULL;
    p->next = NULL;
    p->prev = NULL;
    if (LP.first == NULL) {
        LP.first = p;
        LP.last = p;
    } else {
        p->prev = LP.last;
        LP.last->next = p;
        LP.last = p;
    }
    return true;
}

bool deleteGroup(ListParent &LP, string idGroup) {
    adrParent p = findGroup(LP, idGroup);
    if (p == NULL) {
        return false;
    }
    deleteAllRelasi(p);          // netizen TIDAK ikut terhapus
    if (p->prev != NULL) {
        p->prev->next = p->next;
    } else {
        LP.first = p->next;
    }
    if (p->next != NULL) {
        p->next->prev = p->prev;
    } else {
        LP.last = p->prev;
    }
    delete p;
    return true;
}
