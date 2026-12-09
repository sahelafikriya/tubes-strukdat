#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// ===== Tipe data =====
struct Group   { string idGroup; string namaGroup; };
struct Netizen { string idNetizen; string namaNetizen; };

typedef struct elmChild *adrChild;
typedef struct elmParent *adrParent;
typedef struct elmRelasi *adrRelasi;

struct elmChild  { Netizen info; adrChild next; };
struct elmParent { Group info; adrParent next; adrRelasi firstRelasi; };
struct elmRelasi { adrChild child; adrRelasi next; };

struct ListParent { adrParent first; };
struct ListChild  { adrChild first; };

// ===== parent.cpp (Sahela) : fungsi group =====
void createListParent(ListParent &L);
adrParent newElmParent(Group x);
void insertParent(ListParent &L, adrParent P);
void deleteParent(ListParent &L, string idGroup);
void showParent(ListParent L);

// ===== child.cpp (Berliane) : fungsi netizen =====
void createListChild(ListChild &L);
adrChild newElmChild(Netizen x);
void insertChild(ListChild &L, adrChild C);
void deleteChild(ListChild &L, string idNetizen);
void showChild(ListChild L);

// ===== relasi.cpp (Fatma) : relasi, pencarian, statistik =====
void insertRelasi(adrParent P, adrChild C);
void deleteRelasi(adrParent P, string idNetizen);
adrParent findParent(ListParent L, string idGroup);
adrChild findChild(ListChild L, string idNetizen);
void showRelasi(ListParent L);
int countChildOfParent(adrParent P);

#endif
