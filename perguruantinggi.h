#ifndef PERGURUANTINGGI_H_INCLUDED
#define PERGURUANTINGGI_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Fakultas;
struct Relasi;
struct PerguruanTinggi;

typedef Fakultas*        adrFakultas;
typedef Relasi*          adrRelasi;
typedef PerguruanTinggi* adrPT;

struct Fakultas {
    string kode;
    string nama;
    adrFakultas next;
};

struct Relasi {
    adrFakultas fakultas;   
    adrRelasi next;
};

struct PerguruanTinggi {
    string kode;
    string nama;
    string jenis;           
    adrRelasi firstRelasi;  
    adrPT prev;
    adrPT next;
};

struct ListPT        { adrPT first; };
struct ListFakultas  { adrFakultas first; };

void createListPT(ListPT &L);
void createListFakultas(ListFakultas &L);
adrPT       alokasiPT(string kode, string nama, string jenis);
adrFakultas alokasiFakultas(string kode, string nama);
adrRelasi   alokasiRelasi(adrFakultas f);

void insertFirstPT(ListPT &L, adrPT p);                 
void insertLastFakultas(ListFakultas &L, adrFakultas f);
void insertLastRelasi(adrPT p, adrRelasi r);            

adrPT       findPT(ListPT L, string kode);
adrFakultas findFakultas(ListFakultas L, string kode);
adrRelasi   findRelasi(adrPT p, adrFakultas f);

void deleteRelasiByFakultas(adrPT p, adrFakultas f);    
void deletePT(ListPT &L, adrPT p);                      
void deleteFakultas(ListFakultas &LF, ListPT &LP, adrFakultas f); 
int  countRelasi(adrPT p);
int  countPT(ListPT L);
int  countFakultas(ListFakultas L);

bool tambahPT(ListPT &L, string kode, string nama, string jenis);          
bool tambahFakultas(ListFakultas &L, string kode, string nama);            
int  buatRelasi(ListPT LP, ListFakultas LF, string kodePT, string kodeF);  
void tampilSemuaData(ListPT L);                                           
void tampilPTByFakultas(ListPT LP, ListFakultas LF, string kodeF);         
void tampilFakultasByPT(ListPT LP, string kodePT);                         
void tampilMaxMinFakultas(ListPT L);                                       
void tampilDaftarFakultas(ListFakultas L);                                 
void tampilDaftarPT(ListPT L);                                             

void hapusSemua(ListPT &LP, ListFakultas &LF);

void isiDataContoh(ListPT &LP, ListFakultas &LF);


#endif // PERGURUANTINGGI_H_INCLUDED
