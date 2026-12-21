#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

#define Nil NULL

// data
struct Group {
    string idGroup;
    string namaGroup;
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
    adrRelasi firstRelasi;      // list relasi milik group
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

// parent.cpp (group)
void createListParent(ListParent &LP);      // I.S. sembarang, F.S. list kosong
bool isEmptyParent(ListParent LP);
adrParent alokasiGroup(Group g);            // mengembalikan address elemen group baru
void dealokasiGroup(adrParent p);
void insertLastGroup(ListParent &LP, adrParent p);        // F.S. p jadi elemen terakhir
adrParent findGroup(ListParent LP, string idGroup);       // Nil jika tidak ada
void delFirstGroup(ListParent &LP, adrParent &p);         // I.S. list tidak kosong
void delAfterGroup(ListParent &LP, adrParent &p, adrParent prec);  // p = prec->next dilepas
bool deleteGroup(ListParent &LP, string idGroup);         // false jika tidak ditemukan
void delAllGroup(ListParent &LP);
void showDaftarGroup(ListParent LP); //list daftar grub di menu (revisi)

//child.cpp  (netizen)
void createListChild(ListChild &LC);
bool isEmptyChild(ListChild LC);
adrChild alokasiNetizen(Netizen n);
void dealokasiNetizen(adrChild c);
void insertFirstNetizen(ListChild &LC, adrChild c);       // F.S. c jadi elemen pertama
adrChild findNetizen(ListChild LC, string idNetizen);     // Nil jika tidak ada
adrChild findBeforeNetizen(ListChild LC, adrChild c);     // elemen sebelum c
void delFirstNetizen(ListChild &LC, adrChild &c);
void delAfterNetizen(ListChild &LC, adrChild &c, adrChild prec);
bool deleteNetizen(ListParent &LP, ListChild &LC, string idNetizen);
void delAllNetizen(ListChild &LC);
void showDaftarNetizen(ListChild LC); //list daftar netizen dimenu (revisi)

// relasi.cpp 
bool isEmptyRelasi(adrParent p);
adrRelasi alokasiRelasi(adrChild c);
void dealokasiRelasi(adrRelasi r);
void insertFirstRelasi(adrParent p, adrRelasi r);         // dipakai jika list relasi kosong
void insertAfterRelasi(adrRelasi r, adrRelasi prec);      // F.S. r ditempatkan sesudah prec
adrRelasi findRelasi(adrParent p, adrChild c);
adrRelasi findBeforeRelasi(adrParent p, adrRelasi r);
void delFirstRelasi(adrParent p, adrRelasi &r);
void delAfterRelasi(adrRelasi &r, adrRelasi prec);
bool deleteRelasi(adrParent p, adrChild c);
void deleteAllRelasi(adrParent p);
int insertRelasi(ListParent &LP, ListChild LC, string idGroup, string idNetizen);
// 1 = berhasil, 0 = group tidak ada, -1 = netizen tidak ada, -2 = sudah menjadi member
int countMember(adrParent p);
void showAllGroup(ListParent LP);
void showGroupOfNetizen(ListParent LP, ListChild LC, string idNetizen);
void showNetizenOfGroup(ListParent LP, string idGroup);
void showMaxMinGroup(ListParent LP);

#endif
