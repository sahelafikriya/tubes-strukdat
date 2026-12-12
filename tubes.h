#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Group;
struct Netizen;
struct Relasi;
typedef Group* adrGroup;
typedef Netizen* adrNetizen;
typedef Relasi* adrRelasi;

// List parent: DOUBLE linked list, insert LAST
struct Group {
    int id;
    string nama;
    string kategori;
    adrRelasi firstRelasi;   // list relasi milik group (Model 2)
    adrGroup prev, next;
};
struct ListGroup {
    adrGroup first, last;
};

// List child: SINGLE linked list, insert FIRST
struct Netizen {
    int id;
    string nama;
    string username;
    adrNetizen next;
};
struct ListNetizen {
    adrNetizen first;
};

// List relasi: SINGLE linked list, insert AFTER (setelah relasi pertama)
struct Relasi {
    adrNetizen netizen;
    adrRelasi next;
};

// parent.cpp
void createListGroup(ListGroup &LG);
adrGroup newGroup(int id, string nama, string kategori);
void insertLastGroup(ListGroup &LG, adrGroup p);
adrGroup findGroup(ListGroup LG, int id);
void deleteGroup(ListGroup &LG, adrGroup p);
void showGroup(ListGroup LG);

// child.cpp
void createListNetizen(ListNetizen &LN);
adrNetizen newNetizen(int id, string nama, string username);
void insertFirstNetizen(ListNetizen &LN, adrNetizen c);
adrNetizen findNetizen(ListNetizen LN, int id);
void deleteNetizen(ListNetizen &LN, ListGroup LG, adrNetizen c);
void showNetizen(ListNetizen LN);

// relasi.cpp
adrRelasi findRelasi(adrGroup p, adrNetizen c);
bool insertAfterRelasi(adrGroup p, adrNetizen c);
bool deleteRelasi(adrGroup p, adrNetizen c);
void deleteAllRelasi(adrGroup p);
int countMember(adrGroup p);
void showMember(adrGroup p);
void showAll(ListGroup LG);
void showGroupOfNetizen(ListGroup LG, adrNetizen c);
void showMostAndLeast(ListGroup LG);

#endif
