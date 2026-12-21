#include "tubes.h"

string baca(string isi) {
    string a;
    cout << isi;
    getline(cin, a);
    return a;
}

void tampilMenu(ListParent LP, ListChild LC) {
    cout << "\n=================== DATA SOSIAL MEDIA =====================" << endl;
    showDaftarGroup(LP);      //untuk daftar grub 
    showDaftarNetizen(LC);    //dan netizen yang telah ditambahkan(revisi)
    cout << "------------------------------------------------------------" << endl;
    cout << "1. Tambah Group" << endl;
    cout << "2. Tambah Netizen" << endl;
    cout << "3. Tambah Relasi (Netizen masuk Group)" << endl;
    cout << "4. Hapus Group" << endl;
    cout << "5. Hapus Netizen" << endl;
    cout << "6. Tampilkan Semua Group beserta Member" << endl;
    cout << "7. Tampilkan Group dari Netizen tertentu" << endl;
    cout << "8. Tampilkan Netizen (Member) dari Group tertentu" << endl;
    cout << "9. Group dengan Member Terbanyak dan Tersedikit" << endl;
    cout << "0. Keluar" << endl;
    cout << "Pilihan: ";
}

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);

    int pilih = -1;
    while (pilih != 0) {
        tampilMenu(LP,LC);
        string in;
        getline(cin, in);
        pilih = atoi(in.c_str());
        cout << endl;

        if (pilih == 1) {       
            Group g;
            g.idGroup   = baca("ID Group    : ");        //hanya memasukan id grub
            g.namaGroup = baca("Nama Group  : ");       // dan nama grub -kategori dihapus (revisi) 
            if (findGroup(LP, g.idGroup) != Nil) {
                cout << "Gagal: ID Group sudah terdaftar." << endl;
            } else {
                insertLastGroup(LP, alokasiGroup(g));
                cout << "Group berhasil ditambahkan." << endl;
            }

        } else if (pilih == 2) {
            Netizen n;
            n.idNetizen = baca("ID Netizen : ");
            n.nama      = baca("Nama        : ");
            n.username  = baca("Username    : ");
            if (findNetizen(LC, n.idNetizen) != Nil) {
                cout << "Gagal: ID Netizen sudah terdaftar." << endl;
            } else {
                insertFirstNetizen(LC, alokasiNetizen(n));
                cout << "Netizen berhasil ditambahkan." << endl;
            }

        } else if (pilih == 3) {
            string idG = baca("ID Group    : ");
            string idN = baca("ID Netizen  : ");
            int r = insertRelasi(LP, LC, idG, idN);
            if (r == 1)       cout << "Relasi berhasil dibuat." << endl;
            else if (r == 0)  cout << "Gagal: Group tidak ditemukan." << endl;
            else if (r == -1) cout << "Gagal: Netizen tidak ditemukan." << endl;
            else              cout << "Gagal: Netizen sudah menjadi member group tersebut." << endl;

        } else if (pilih == 4) {
            string idG = baca("ID Group yang dihapus : ");
            if (deleteGroup(LP, idG)) cout << "Group dan relasinya berhasil dihapus." << endl;
            else cout << "Gagal: Group tidak ditemukan." << endl;

        } else if (pilih == 5) {
            string idN = baca("ID Netizen yang dihapus : ");
            if (deleteNetizen(LP, LC, idN)) cout << "Netizen dan relasinya berhasil dihapus." << endl;
            else cout << "Gagal: Netizen tidak ditemukan." << endl;

        } else if (pilih == 6) {
            showAllGroup(LP);

        } else if (pilih == 7) {
            string idN = baca("ID Netizen : ");
            showGroupOfNetizen(LP, LC, idN);

        } else if (pilih == 8) {
            string idG = baca("ID Group : ");
            showNetizenOfGroup(LP, idG);

        } else if (pilih == 9) {
            showMaxMinGroup(LP);


        } else if (pilih == 0) {
            cout << "Terima kasih." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
    delAllGroup(LP);     // bebaskan seluruh memori sebelum keluar
    delAllNetizen(LC);
    return 0;
}
