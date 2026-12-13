#include "perguruantinggi.h"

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

void insertFirstPT(ListPT &L, adrPT p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        p->next = L.first;
        L.first->prev = p;
        L.first = p;
    }
}

void insertLastFakultas(ListFakultas &L, adrFakultas f) {
    if (L.first == NULL) {
        L.first = f;
    } else {
        adrFakultas q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = f;
    }
}

void insertLastRelasi(adrPT p, adrRelasi r) {
    if (p->firstRelasi == NULL) {
        p->firstRelasi = r;
    } else {
        adrRelasi q = p->firstRelasi;
        while (q->next != NULL) q = q->next;
        q->next = r;
    }
}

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

void deletePT(ListPT &L, adrPT p) {
    while (p->firstRelasi != NULL) {
        adrRelasi r = p->firstRelasi;
        p->firstRelasi = r->next;
        delete r;
    }
    if (p->prev == NULL) {                 
        L.first = p->next;
        if (p->next != NULL) p->next->prev = NULL;
    } else {
        p->prev->next = p->next;
        if (p->next != NULL) p->next->prev = p->prev;
    }
    delete p;
}

void deleteFakultas(ListFakultas &LF, ListPT &LP, adrFakultas f) {
    adrPT p = LP.first;
    while (p != NULL) {
        deleteRelasiByFakultas(p, f);
        p = p->next;
    }
    if (LF.first == f) {
        LF.first = f->next;
    } else {
        adrFakultas q = LF.first;
        while (q != NULL && q->next != f) q = q->next;
        if (q != NULL) q->next = f->next;
    }
    delete f;
}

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

bool tambahPT(ListPT &L, string kode, string nama, string jenis) {
    if (findPT(L, kode) != NULL) return false;        // kode sudah dipakai
    insertFirstPT(L, alokasiPT(kode, nama, jenis));
    return true;
}

bool tambahFakultas(ListFakultas &L, string kode, string nama) {
    if (findFakultas(L, kode) != NULL) return false;
    insertLastFakultas(L, alokasiFakultas(kode, nama));
    return true;
}

int buatRelasi(ListPT LP, ListFakultas LF, string kodePT, string kodeF) {
    adrPT p = findPT(LP, kodePT);
    if (p == NULL) return -1;
    adrFakultas f = findFakultas(LF, kodeF);
    if (f == NULL) return -2;
    if (findRelasi(p, f) != NULL) return 0;
    insertLastRelasi(p, alokasiRelasi(f));
    return 1;
}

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

void isiDataContoh(ListPT &LP, ListFakultas &LF) {
    tambahFakultas(LF, "F01", "Fakultas Teknik");
    tambahFakultas(LF, "F02", "Fakultas Ekonomi dan Bisnis");
    tambahFakultas(LF, "F03", "Fakultas Kedokteran");
    tambahFakultas(LF, "F04", "Fakultas Hukum");
    tambahFakultas(LF, "F05", "Fakultas Ilmu Komputer");
    tambahFakultas(LF, "F06", "Fakultas Psikologi");
    tambahFakultas(LF, "F07", "Fakultas Ilmu Sosial dan Politik");
    tambahFakultas(LF, "F08", "Fakultas Keguruan dan Ilmu Pendidikan");

    tambahPT(LP, "PT01", "Universitas Contoh Nusantara", "Negeri");
    tambahPT(LP, "PT02", "Institut Teknologi Contoh", "Negeri");
    tambahPT(LP, "PT03", "Universitas Swasta Mandiri", "Swasta");
    tambahPT(LP, "PT04", "Universitas Harapan Bangsa", "Swasta");
    tambahPT(LP, "PT05", "Institut Bisnis Cendekia", "Swasta");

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

void hapusSemua(ListPT &LP, ListFakultas &LF) {
    while (LP.first != NULL) deletePT(LP, LP.first);
    while (LF.first != NULL) {
        adrFakultas f = LF.first;
        LF.first = f->next;
        delete f;
    }
}
