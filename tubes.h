#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

// ===== Info (data) =====
struct Group {
    string idGroup;
    string namaGroup;
    string kategori;
};

struct Netizen {
    string idNetizen;
    string nama;
    string username;
};

struct elmParent;
struct elmChild;
struct Relasi;
typedef elmParent* adrParent;
typedef elmChild* adrChild;
typedef Relasi* adrRelasi;

// List parent: DOUBLE linked list, insert LAST
struct elmParent {
    Group info;
    adrRelasi firstRelasi;      // list relasi milik group (Model 2)
    adrParent next, prev;
};
struct ListParent {
    adrParent first, last;
};

// List child: SINGLE linked list, insert FIRST
struct elmChild {
    Netizen info;
    adrChild next;
};
struct ListChild {
    adrChild first;
};

// List relasi: SINGLE linked list, insert AFTER (setelah relasi pertama)
struct Relasi {
    adrChild child;
    adrRelasi next;
};

// ===== parent.cpp =====
void createListParent(ListParent &LP);
adrParent findGroup(ListParent LP, string idGroup);
bool insertLastGroup(ListParent &LP, Group g);   // false jika ID sudah ada
bool deleteGroup(ListParent &LP, string idGroup); // false jika tidak ditemukan

// ===== child.cpp =====
void createListChild(ListChild &LC);
adrChild findNetizen(ListChild LC, string idNetizen);
bool insertFirstNetizen(ListChild &LC, Netizen n); // false jika ID sudah ada
bool deleteNetizen(ListParent &LP, ListChild &LC, string idNetizen);
void showAllNetizen(ListChild LC, ListParent LP);

// ===== relasi.cpp =====
adrRelasi findRelasi(adrParent p, adrChild c);
int insertRelasi(ListParent &LP, ListChild LC, string idGroup, string idNetizen);
bool deleteRelasi(adrParent p, adrChild c);
void deleteAllRelasi(adrParent p);
int countMember(adrParent p);
void showAllGroup(ListParent LP);
void showGroupOfNetizen(ListParent LP, ListChild LC, string idNetizen);
void showNetizenOfGroup(ListParent LP, string idGroup);
void showMaxMinGroup(ListParent LP);

#endif
