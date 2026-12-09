#include "tubes.h"

void baca(ListParent &LP, ListChild &LC) {
    // TODO: baca data awal
}

int main() {
    ListParent LP; ListChild LC;
    createListParent(LP); createListChild(LC);
    baca(LP, LC);

    int pilih = -1;
    while (pilih != 0) {
        cout << "\n=== MENU ===\n1. Tampil group\n2. Tampil netizen\n3. Tampil relasi\n0. Keluar\nPilih: ";
        cin >> pilih;
        switch (pilih) {
            case 1: showParent(LP); break;
            case 2: showChild(LC); break;
            case 3: showRelasi(LP); break;
        }
    }
    return 0;
}
