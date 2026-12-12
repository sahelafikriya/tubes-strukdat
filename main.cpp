#include <cstdlib>
#include <limits>
#include "tubes.h"

int bacaAngka(string pesan) {
    int x;
    cout << pesan;
    while (!(cin >> x)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Harus angka. " << pesan;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

string bacaTeks(string pesan) {
    string s;
    do {
        cout << pesan;
        if (!getline(cin, s)) exit(0);
    } while (s.empty());
    return s;
}

adrGroup pilihGroup(ListGroup LG) {
    showGroup(LG);
    if (LG.first == NULL) return NULL;
    adrGroup p = findGroup(LG, bacaAngka("ID group: "));
    if (p == NULL) cout << "Group tidak ditemukan." << endl;
    return p;
}

adrNetizen pilihNetizen(ListNetizen LN) {
    showNetizen(LN);
    if (LN.first == NULL) return NULL;
    adrNetizen c = findNetizen(LN, bacaAngka("ID netizen: "));
    if (c == NULL) cout << "Netizen tidak ditemukan." << endl;
    return c;
}

void tambahRelasi(adrGroup p, adrNetizen c) {
    if (insertAfterRelasi(p, c)) {
        cout << c->nama << " bergabung ke " << p->nama << "." << endl;
    } else {
        cout << c->nama << " sudah menjadi member " << p->nama << "." << endl;
    }
}

int main() {
    ListGroup LG;
    ListNetizen LN;
    createListGroup(LG);
    createListNetizen(LN);
    int pilih;

    do {
        cout << "\n===== DATA SOSIAL MEDIA =====\n"
             << " 1. Tambah group\n"
             << " 2. Tambah netizen\n"
             << " 3. Tambah member ke group\n"
             << " 4. Gabungkan netizen ke group\n"
             << " 5. Hapus group\n"
             << " 6. Hapus netizen\n"
             << " 7. Tampilkan semua group dan member\n"
             << " 8. Cari group yang diikuti netizen\n"
             << " 9. Cari member suatu group\n"
             << "10. Group member terbanyak dan tersedikit\n"
             << "11. Keluarkan member dari group\n"
             << " 0. Keluar\n";
        pilih = bacaAngka("Pilih menu: ");

        if (pilih == 1) {
            int id = bacaAngka("ID group: ");
            if (findGroup(LG, id) != NULL) {
                cout << "ID sudah dipakai." << endl;
            } else {
                string nama = bacaTeks("Nama group: ");
                string kategori = bacaTeks("Kategori: ");
                insertLastGroup(LG, newGroup(id, nama, kategori));
                cout << "Group ditambahkan." << endl;
            }
        } else if (pilih == 2) {
            int id = bacaAngka("ID netizen: ");
            if (findNetizen(LN, id) != NULL) {
                cout << "ID sudah dipakai." << endl;
            } else {
                string nama = bacaTeks("Nama netizen: ");
                string username = bacaTeks("Username: ");
                insertFirstNetizen(LN, newNetizen(id, nama, username));
                cout << "Netizen ditambahkan." << endl;
            }
        } else if (pilih == 3) {
            adrGroup p = pilihGroup(LG);
            if (p != NULL) {
                adrNetizen c = pilihNetizen(LN);
                if (c != NULL) tambahRelasi(p, c);
            }
        } else if (pilih == 4) {
            adrNetizen c = pilihNetizen(LN);
            if (c != NULL) {
                adrGroup p = pilihGroup(LG);
                if (p != NULL) tambahRelasi(p, c);
            }
        } else if (pilih == 5) {
            adrGroup p = pilihGroup(LG);
            if (p != NULL) {
                deleteGroup(LG, p);
                cout << "Group dihapus." << endl;
            }
        } else if (pilih == 6) {
            adrNetizen c = pilihNetizen(LN);
            if (c != NULL) {
                deleteNetizen(LN, LG, c);
                cout << "Netizen dihapus." << endl;
            }
        } else if (pilih == 7) {
            showAll(LG);
        } else if (pilih == 8) {
            adrNetizen c = pilihNetizen(LN);
            if (c != NULL) {
                cout << "Group yang diikuti " << c->nama << ":" << endl;
                showGroupOfNetizen(LG, c);
            }
        } else if (pilih == 9) {
            adrGroup p = pilihGroup(LG);
            if (p != NULL) {
                cout << "Member " << p->nama << ":" << endl;
                showMember(p);
            }
        } else if (pilih == 10) {
            showMostAndLeast(LG);
        } else if (pilih == 11) {
            adrGroup p = pilihGroup(LG);
            if (p != NULL) {
                showMember(p);
                adrNetizen c = findNetizen(LN, bacaAngka("ID netizen: "));
                if (c != NULL && deleteRelasi(p, c)) {
                    cout << "Member dikeluarkan." << endl;
                } else {
                    cout << "Netizen tersebut bukan member." << endl;
                }
            }
        } else if (pilih != 0) {
            cout << "Menu tidak tersedia." << endl;
        }
    } while (pilih != 0);

    return 0;
}
