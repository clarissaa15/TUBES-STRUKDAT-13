#include <cstdlib>
#include "perguruantinggi.h"

/* ---------- pembantu input ---------- */
string bacaTeks(string label) {
    string s;
    do {
        cout << label;
        getline(cin, s);
        if (!cin) { cout << "\nInput berakhir.\n"; exit(0); }
        if (s.empty()) cout << "  Input tidak boleh kosong.\n";
    } while (s.empty());
    return s;
}

int bacaPilihan() {
    string s;
    cout << "Pilih menu : ";
    getline(cin, s);
    if (!cin) return 0;
    if (s.empty()) return -1;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return -1;
    return atoi(s.c_str());
}

string bacaJenis() {
    string s;
    while (true) {
        s = bacaTeks("Jenis (Negeri/Swasta) : ");
        for (size_t i = 0; i < s.size(); i++) s[i] = (i == 0) ? toupper(s[i]) : tolower(s[i]);
        if (s == "Negeri" || s == "Swasta") return s;
        cout << "  Jenis harus 'Negeri' atau 'Swasta'.\n";
    }
}

void garis() { cout << "------------------------------------------------------------\n"; }

void tampilMenu() {
    cout << "\n============================================================\n";
    cout << "        SISTEM DATA PERGURUAN TINGGI & FAKULTAS\n";
    cout << "        Multi Linked List N-to-M (Model 1)\n";
    cout << "============================================================\n";
    cout << " 1. Tambah data perguruan tinggi\n";
    cout << " 2. Tambah data fakultas\n";
    cout << " 3. Tentukan relasi perguruan tinggi - fakultas\n";
    cout << " 4. Hapus data perguruan tinggi\n";
    cout << " 5. Hapus data fakultas\n";
    cout << " 6. Tampilkan seluruh perguruan tinggi beserta fakultasnya\n";
    cout << " 7. Tampilkan perguruan tinggi berdasarkan fakultas\n";
    cout << " 8. Tampilkan fakultas berdasarkan perguruan tinggi\n";
    cout << " 9. Perguruan tinggi dengan fakultas terbanyak & tersedikit\n";
    cout << "10. Tampilkan daftar fakultas (L2)\n";
    cout << " 0. Keluar\n";
    garis();
}

int main() {
    ListPT LP;
    ListFakultas LF;
    createListPT(LP);
    createListFakultas(LF);
    isiDataContoh(LP, LF);
    cout << "Data contoh dimuat: " << countPT(LP) << " perguruan tinggi, "
         << countFakultas(LF) << " fakultas.\n";

    int pilih;
    do {
        tampilMenu();
        pilih = bacaPilihan();
        cout << endl;
        switch (pilih) {
        case 1: {
            cout << "== Tambah Perguruan Tinggi ==\n";
            string kode = bacaTeks("Kode PT : ");
            string nama = bacaTeks("Nama PT : ");
            string jenis = bacaJenis();
            if (tambahPT(LP, kode, nama, jenis)) cout << "Berhasil menambahkan PT.\n";
            else cout << "Gagal: kode PT sudah digunakan.\n";
            break;
        }
        case 2: {
            cout << "== Tambah Fakultas ==\n";
            string kode = bacaTeks("Kode fakultas : ");
            string nama = bacaTeks("Nama fakultas : ");
            if (tambahFakultas(LF, kode, nama)) cout << "Berhasil menambahkan fakultas.\n";
            else cout << "Gagal: kode fakultas sudah digunakan.\n";
            break;
        }
        case 3: {
            cout << "== Tentukan Relasi PT - Fakultas ==\n";
            cout << "Daftar PT:\n";      tampilDaftarPT(LP);
            cout << "Daftar fakultas:\n"; tampilDaftarFakultas(LF);
            string kp = bacaTeks("Kode PT        : ");
            string kf = bacaTeks("Kode fakultas  : ");
            int h = buatRelasi(LP, LF, kp, kf);
            if (h == 1) cout << "Relasi berhasil dibuat.\n";
            else if (h == 0) cout << "Gagal: relasi tersebut sudah ada.\n";
            else if (h == -1) cout << "Gagal: PT tidak ditemukan.\n";
            else cout << "Gagal: fakultas tidak ditemukan.\n";
            break;
        }
        case 4: {
            cout << "== Hapus Perguruan Tinggi ==\n";
            tampilDaftarPT(LP);
            string kp = bacaTeks("Kode PT yang dihapus : ");
            adrPT p = findPT(LP, kp);
            if (p == NULL) cout << "PT tidak ditemukan.\n";
            else {
                string nama = p->nama;
                deletePT(LP, p);
                cout << "PT \"" << nama << "\" beserta seluruh relasinya telah dihapus.\n";
            }
            break;
        }
        case 5: {
            cout << "== Hapus Fakultas ==\n";
            tampilDaftarFakultas(LF);
            string kf = bacaTeks("Kode fakultas yang dihapus : ");
            adrFakultas f = findFakultas(LF, kf);
            if (f == NULL) cout << "Fakultas tidak ditemukan.\n";
            else {
                string nama = f->nama;
                deleteFakultas(LF, LP, f);
                cout << "Fakultas \"" << nama << "\" beserta relasinya di semua PT telah dihapus.\n";
            }
            break;
        }
        case 6:
            cout << "== Seluruh Perguruan Tinggi beserta Fakultasnya ==\n";
            tampilSemuaData(LP);
            break;
        case 7: {
            cout << "== PT Berdasarkan Fakultas ==\n";
            tampilDaftarFakultas(LF);
            string kf = bacaTeks("Kode fakultas : ");
            tampilPTByFakultas(LP, LF, kf);
            break;
        }
        case 8: {
            cout << "== Fakultas Berdasarkan PT ==\n";
            tampilDaftarPT(LP);
            string kp = bacaTeks("Kode PT : ");
            tampilFakultasByPT(LP, kp);
            break;
        }
        case 9:
            cout << "== PT dengan Fakultas Terbanyak dan Tersedikit ==\n";
            tampilMaxMinFakultas(LP);
            break;
        case 10:
            cout << "== Daftar Fakultas (L2) ==\n";
            tampilDaftarFakultas(LF);
            break;
        case 0:
            cout << "Terima kasih. Program selesai.\n";
            break;
        default:
            cout << "Menu tidak valid, silakan coba lagi.\n";
        }
    } while (pilih != 0);
    hapusSemua(LP, LF);
    return 0;
}
