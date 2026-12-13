#include "perguruantinggi.h"

/* ================== konstruktor ================== */
void createListPT(ListPT &L)       { L.first = NULL; }
void createListFakultas(ListFakultas &L) { L.first = NULL; }

adrPT alokasiPT(string kode, string nama, string jenis) {
    adrPT p = new PerguruanTinggi;
    p->kode = kode;
    p->nama = nama;
    p->jenis = jenis;
    p->firstRelasi = NULL;
    p->prev = NULL;
    p->next = NULL;
    return p;
}

adrFakultas alokasiFakultas(string kode, string nama) {
    adrFakultas f = new Fakultas;
    f->kode = kode;
    f->nama = nama;
    f->next = NULL;
    return f;
}

adrRelasi alokasiRelasi(adrFakultas f) {
    adrRelasi r = new Relasi;
    r->fakultas = f;
    r->next = NULL;
    return r;
}

/* ================== insert ================== */
// L1 (double linked list) : insert first
void insertFirstPT(ListPT &L, adrPT p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        p->next = L.first;
        L.first->prev = p;
        L.first = p;
    }
}

// L2 (single linked list) : insert last
void insertLastFakultas(ListFakultas &L, adrFakultas f) {
    if (L.first == NULL) {
        L.first = f;
    } else {
        adrFakultas q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = f;
    }
}

// sub-list relasi (single linked list) : insert last
void insertLastRelasi(adrPT p, adrRelasi r) {
    if (p->firstRelasi == NULL) {
        p->firstRelasi = r;
    } else {
        adrRelasi q = p->firstRelasi;
        while (q->next != NULL) q = q->next;
        q->next = r;
    }
}

/* ================== pencarian ================== */
adrPT findPT(ListPT L, string kode) {
    adrPT p = L.first;
    while (p != NULL) {
        if (p->kode == kode) return p;
        p = p->next;
    }
    return NULL;
}

adrFakultas findFakultas(ListFakultas L, string kode) {
    adrFakultas f = L.first;
    while (f != NULL) {
        if (f->kode == kode) return f;
        f = f->next;
    }
    return NULL;
}

adrRelasi findRelasi(adrPT p, adrFakultas f) {
    adrRelasi r = p->firstRelasi;
    while (r != NULL) {
        if (r->fakultas == f) return r;
        r = r->next;
    }
    return NULL;
}

/* ================== delete ================== */
// hapus relasi PT p -> fakultas f (jika ada). Fakultas di L2 TIDAK ikut terhapus.
void deleteRelasiByFakultas(adrPT p, adrFakultas f) {
    adrRelasi r = p->firstRelasi, prec = NULL;
    while (r != NULL && r->fakultas != f) {
        prec = r;
        r = r->next;
    }
    if (r == NULL) return;                 // tidak ada relasi
    if (prec == NULL) p->firstRelasi = r->next;   // hapus first
    else              prec->next = r->next;       // hapus tengah / last
    delete r;
}

// hapus PT beserta seluruh relasinya (fakultas di L2 tetap ada)
void deletePT(ListPT &L, adrPT p) {
    // 1. bersihkan sub-list relasi
    while (p->firstRelasi != NULL) {
        adrRelasi r = p->firstRelasi;
        p->firstRelasi = r->next;
        delete r;
    }
    // 2. lepas dari double linked list
    if (p->prev == NULL) {                 // elemen pertama
        L.first = p->next;
        if (p->next != NULL) p->next->prev = NULL;
    } else {
        p->prev->next = p->next;
        if (p->next != NULL) p->next->prev = p->prev;
    }
    delete p;
}

// hapus fakultas dari L2 + semua relasi yang menunjuk ke fakultas tsb di seluruh PT
void deleteFakultas(ListFakultas &LF, ListPT &LP, adrFakultas f) {
    // 1. hapus relasi di semua PT
    adrPT p = LP.first;
    while (p != NULL) {
        deleteRelasiByFakultas(p, f);
        p = p->next;
    }
    // 2. lepas dari L2 (single linked list)
    if (LF.first == f) {
        LF.first = f->next;
    } else {
        adrFakultas q = LF.first;
        while (q != NULL && q->next != f) q = q->next;
        if (q != NULL) q->next = f->next;
    }
    delete f;
}

/* ================== utilitas ================== */
int countRelasi(adrPT p) {
    int n = 0;
    adrRelasi r = p->firstRelasi;
    while (r != NULL) { n++; r = r->next; }
    return n;
}

int countPT(ListPT L) {
    int n = 0;
    adrPT p = L.first;
    while (p != NULL) { n++; p = p->next; }
    return n;
}

int countFakultas(ListFakultas L) {
    int n = 0;
    adrFakultas f = L.first;
    while (f != NULL) { n++; f = f->next; }
    return n;
}

/* ================== fitur aplikasi ================== */
// fitur 1
bool tambahPT(ListPT &L, string kode, string nama, string jenis) {
    if (findPT(L, kode) != NULL) return false;        // kode sudah dipakai
    insertFirstPT(L, alokasiPT(kode, nama, jenis));
    return true;
}

// fitur 2
bool tambahFakultas(ListFakultas &L, string kode, string nama) {
    if (findFakultas(L, kode) != NULL) return false;
    insertLastFakultas(L, alokasiFakultas(kode, nama));
    return true;
}

// fitur 3 : kembalian
//  1 = berhasil, 0 = relasi sudah ada, -1 = PT tidak ditemukan, -2 = fakultas tidak ditemukan
int buatRelasi(ListPT LP, ListFakultas LF, string kodePT, string kodeF) {
    adrPT p = findPT(LP, kodePT);
    if (p == NULL) return -1;
    adrFakultas f = findFakultas(LF, kodeF);
    if (f == NULL) return -2;
    if (findRelasi(p, f) != NULL) return 0;
    insertLastRelasi(p, alokasiRelasi(f));
    return 1;
}

// fitur 6
void tampilSemuaData(ListPT L) {
    if (L.first == NULL) {
        cout << "Data perguruan tinggi masih kosong.\n";
        return;
    }
    int no = 1;
    for (adrPT p = L.first; p != NULL; p = p->next) {
        cout << no++ << ". [" << p->kode << "] " << p->nama
             << " (" << p->jenis << ") - " << countRelasi(p) << " fakultas\n";
        if (p->firstRelasi == NULL) {
            cout << "     (belum memiliki fakultas)\n";
        } else {
            for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next)
                cout << "     - [" << r->fakultas->kode << "] " << r->fakultas->nama << "\n";
        }
    }
}

// fitur 7
void tampilPTByFakultas(ListPT LP, ListFakultas LF, string kodeF) {
    adrFakultas f = findFakultas(LF, kodeF);
    if (f == NULL) {
        cout << "Fakultas dengan kode " << kodeF << " tidak ditemukan.\n";
        return;
    }
    cout << "Perguruan tinggi yang memiliki fakultas [" << f->kode << "] " << f->nama << ":\n";
    int n = 0;
    for (adrPT p = LP.first; p != NULL; p = p->next) {
        if (findRelasi(p, f) != NULL) {
            cout << "  " << ++n << ". [" << p->kode << "] " << p->nama << " (" << p->jenis << ")\n";
        }
    }
    if (n == 0) cout << "  (tidak ada perguruan tinggi yang memiliki fakultas ini)\n";
}

// fitur 8
void tampilFakultasByPT(ListPT LP, string kodePT) {
    adrPT p = findPT(LP, kodePT);
    if (p == NULL) {
        cout << "Perguruan tinggi dengan kode " << kodePT << " tidak ditemukan.\n";
        return;
    }
    cout << "Fakultas pada [" << p->kode << "] " << p->nama << " (" << p->jenis << "):\n";
    if (p->firstRelasi == NULL) {
        cout << "  (belum memiliki fakultas)\n";
        return;
    }
    int n = 0;
    for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next)
        cout << "  " << ++n << ". [" << r->fakultas->kode << "] " << r->fakultas->nama << "\n";
}

// fitur 9 : semua PT yang jumlah fakultasnya sama dengan max / min ditampilkan
void tampilMaxMinFakultas(ListPT L) {
    if (L.first == NULL) {
        cout << "Data perguruan tinggi masih kosong.\n";
        return;
    }
    int mx = countRelasi(L.first), mn = mx;
    for (adrPT p = L.first->next; p != NULL; p = p->next) {
        int c = countRelasi(p);
        if (c > mx) mx = c;
        if (c < mn) mn = c;
    }
    cout << "Jumlah fakultas TERBANYAK (" << mx << " fakultas):\n";
    for (adrPT p = L.first; p != NULL; p = p->next) {
        if (countRelasi(p) == mx) {
            cout << "  * [" << p->kode << "] " << p->nama << "\n";
            for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next)
                cout << "       - " << r->fakultas->nama << "\n";
        }
    }
    cout << "Jumlah fakultas TERSEDIKIT (" << mn << " fakultas):\n";
    for (adrPT p = L.first; p != NULL; p = p->next) {
        if (countRelasi(p) == mn) {
            cout << "  * [" << p->kode << "] " << p->nama << "\n";
            for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next)
                cout << "       - " << r->fakultas->nama << "\n";
        }
    }
}

void tampilDaftarFakultas(ListFakultas L) {
    if (L.first == NULL) { cout << "Data fakultas masih kosong.\n"; return; }
    int n = 0;
    for (adrFakultas f = L.first; f != NULL; f = f->next)
        cout << "  " << ++n << ". [" << f->kode << "] " << f->nama << "\n";
}

void tampilDaftarPT(ListPT L) {
    if (L.first == NULL) { cout << "Data perguruan tinggi masih kosong.\n"; return; }
    int n = 0;
    for (adrPT p = L.first; p != NULL; p = p->next)
        cout << "  " << ++n << ". [" << p->kode << "] " << p->nama << " (" << p->jenis << ")\n";
}

/* ================== data contoh ================== */
void isiDataContoh(ListPT &LP, ListFakultas &LF) {
    // --- L2 : fakultas (insert last) ---
    tambahFakultas(LF, "F01", "Fakultas Teknik");
    tambahFakultas(LF, "F02", "Fakultas Ekonomi dan Bisnis");
    tambahFakultas(LF, "F03", "Fakultas Kedokteran");
    tambahFakultas(LF, "F04", "Fakultas Hukum");
    tambahFakultas(LF, "F05", "Fakultas Ilmu Komputer");
    tambahFakultas(LF, "F06", "Fakultas Psikologi");
    tambahFakultas(LF, "F07", "Fakultas Ilmu Sosial dan Politik");
    tambahFakultas(LF, "F08", "Fakultas Keguruan dan Ilmu Pendidikan");

    // --- L1 : perguruan tinggi (insert first -> yang terakhir dimasukkan tampil paling atas) ---
    tambahPT(LP, "PT01", "Universitas Contoh Nusantara", "Negeri");
    tambahPT(LP, "PT02", "Institut Teknologi Contoh", "Negeri");
    tambahPT(LP, "PT03", "Universitas Swasta Mandiri", "Swasta");
    tambahPT(LP, "PT04", "Universitas Harapan Bangsa", "Swasta");
    tambahPT(LP, "PT05", "Institut Bisnis Cendekia", "Swasta");

    // --- relasi (sub-list, insert last) ---
    buatRelasi(LP, LF, "PT01", "F01");
    buatRelasi(LP, LF, "PT01", "F02");
    buatRelasi(LP, LF, "PT01", "F03");
    buatRelasi(LP, LF, "PT01", "F04");
    buatRelasi(LP, LF, "PT01", "F07");

    buatRelasi(LP, LF, "PT02", "F01");
    buatRelasi(LP, LF, "PT02", "F05");

    buatRelasi(LP, LF, "PT03", "F01");
    buatRelasi(LP, LF, "PT03", "F02");
    buatRelasi(LP, LF, "PT03", "F05");
    buatRelasi(LP, LF, "PT03", "F06");

    buatRelasi(LP, LF, "PT04", "F02");
    buatRelasi(LP, LF, "PT04", "F04");
    buatRelasi(LP, LF, "PT04", "F08");

    buatRelasi(LP, LF, "PT05", "F02");
}

/* ================== bebaskan seluruh memori saat program berakhir ================== */
void hapusSemua(ListPT &LP, ListFakultas &LF) {
    while (LP.first != NULL) deletePT(LP, LP.first);
    while (LF.first != NULL) {
        adrFakultas f = LF.first;
        LF.first = f->next;
        delete f;
    }
}
