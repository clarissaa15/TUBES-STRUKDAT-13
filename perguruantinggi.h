#ifndef PERGURUANTINGGI_H_INCLUDED
#define PERGURUANTINGGI_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

/* ============================================================
   MULTI LINKED LIST N-to-M  - MODEL 1
   Kasus 13 : Data Perguruan Tinggi dan Fakultas
   Kasus 13 : Data Perguruan Tinggi dan Fakultas

   L1  (parent)  : Double Linked List  - Perguruan Tinggi, insertFirst
   Relasi (sub)  : Single Linked List  - cabang tiap PT,   insertLast
   L2  (child)   : Single Linked List  - Fakultas,         insertLast
   ============================================================ */

struct Fakultas;
struct Relasi;
struct PerguruanTinggi;

typedef Fakultas*        adrFakultas;
typedef Relasi*          adrRelasi;
typedef PerguruanTinggi* adrPT;

/* ---------- L2 : child (single linked list) ---------- */
struct Fakultas {
    string kode;
    string nama;
    adrFakultas next;
};

/* ---------- sub-list relasi (single linked list) ---------- */
struct Relasi {
    adrFakultas fakultas;   // menunjuk node fakultas di L2
    adrRelasi next;
};

/* ---------- L1 : parent (double linked list) ---------- */
struct PerguruanTinggi {
    string kode;
    string nama;
    string jenis;           // "Negeri" / "Swasta"
    adrRelasi firstRelasi;  // kepala sub-list relasi
    adrPT prev;
    adrPT next;
};

struct ListPT        { adrPT first; };
struct ListFakultas  { adrFakultas first; };

/* ---------- konstruktor list & node ---------- */
void createListPT(ListPT &L);
void createListFakultas(ListFakultas &L);
adrPT       alokasiPT(string kode, string nama, string jenis);
adrFakultas alokasiFakultas(string kode, string nama);
adrRelasi   alokasiRelasi(adrFakultas f);

/* ---------- insert ---------- */
void insertFirstPT(ListPT &L, adrPT p);                 // L1, insert first
void insertLastFakultas(ListFakultas &L, adrFakultas f);// L2, insert last
void insertLastRelasi(adrPT p, adrRelasi r);            // sub-list, insert last

/* ---------- pencarian ---------- */
adrPT       findPT(ListPT L, string kode);
adrFakultas findFakultas(ListFakultas L, string kode);
adrRelasi   findRelasi(adrPT p, adrFakultas f);

/* ---------- delete ---------- */
void deleteRelasiByFakultas(adrPT p, adrFakultas f);    // hapus 1 relasi di 1 PT
void deletePT(ListPT &L, adrPT p);                      // hapus PT + semua relasinya
void deleteFakultas(ListFakultas &LF, ListPT &LP, adrFakultas f); // hapus fakultas + relasi di semua PT

/* ---------- utilitas ---------- */
int  countRelasi(adrPT p);
int  countPT(ListPT L);
int  countFakultas(ListFakultas L);

/* ---------- fitur aplikasi ---------- */
bool tambahPT(ListPT &L, string kode, string nama, string jenis);          // fitur 1
bool tambahFakultas(ListFakultas &L, string kode, string nama);            // fitur 2
int  buatRelasi(ListPT LP, ListFakultas LF, string kodePT, string kodeF);  // fitur 3 (lihat kode balik)
void tampilSemuaData(ListPT L);                                            // fitur 6
void tampilPTByFakultas(ListPT LP, ListFakultas LF, string kodeF);         // fitur 7
void tampilFakultasByPT(ListPT LP, string kodePT);                         // fitur 8
void tampilMaxMinFakultas(ListPT L);                                       // fitur 9
void tampilDaftarFakultas(ListFakultas L);                                 // pembantu
void tampilDaftarPT(ListPT L);                                             // pembantu

/* ---------- pembersihan memori ---------- */
void hapusSemua(ListPT &LP, ListFakultas &LF);

/* ---------- data contoh ---------- */
void isiDataContoh(ListPT &LP, ListFakultas &LF);


#endif // PERGURUANTINGGI_H_INCLUDED
