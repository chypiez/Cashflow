/*
  CASHFLOW - Pengelolaan Keuangan Pribadi
  Struktur data yang digunakan:
  - Pointer & ADT      : seluruh tipe data dan operasinya (file ini)
  - Double Linked List : penyimpanan transaksi, urut tanggal
  - Single Linked List : node antrean tagihan dan daftar bulan
  - Queue              : antrean tagihan (FIFO)
  - Tree (BST)         : laporan per tahun dan bulan
*/
#ifndef TRANSAKSI_H
#define TRANSAKSI_H
#include <string>
#include <cstddef>
using std::string;

const int JML_KELUAR = 8;
const int JML_MASUK = 6;
const int JML_PERIODE = 4;
extern const string KATEGORI_KELUAR[JML_KELUAR];
extern const string KATEGORI_MASUK[JML_MASUK];
extern const string NAMA_PERIODE[JML_PERIODE];

struct infotype { int id; string tanggal, keterangan, kategori, tipe; long long nominal; };
struct Node { infotype info; Node *prev, *next; };
typedef Node *address;
struct List { address first, last; int nextId; };
struct Pengaturan { int periodeUtama; long long anggaran[JML_PERIODE]; };

struct Pembayaran { int id; string tanggal, keterangan, kategori; long long nominal; };
struct QueueNode { Pembayaran info; QueueNode *next; };
struct PaymentQueue { QueueNode *front, *rear; int nextId; };

struct MonthSummary { int bulan; long long pemasukan, pengeluaran; MonthSummary *next; };
struct YearNode { int tahun; MonthSummary *bulan; YearNode *left, *right; };

void createList(List &L);
bool isEmpty(List L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertLast(List &L, address P);
void insertUrut(List &L, address P);
void lepas(List &L, address P);
void clearList(List &L);
int countNodes(List L);
address findByID(List L, int id);
int searchKeyword(List L, const string &kw);
address findMaxPengeluaran(List L, const string &prefix);
address findMaxPengeluaranRange(List L, const string &awal, const string &akhir);
long long totalPengeluaranRange(List L, const string &awal, const string &akhir);
long long totalPemasukanRange(List L, const string &awal, const string &akhir);

string formatRupiah(long long n);
string toStr(long long n);
bool parseLL(const string &s, long long &out);
bool isValidDate(const string &s);
string todayString();
void rentangPeriode(int periode, const string &tgl, string &awal, string &akhir);
string labelRentang(const string &awal, const string &akhir);

void printHeader();
void printRow(const infotype &t);
void printAll(List L, bool terbaruDulu);
void printRange(List L, const string &awal, const string &akhir);
void printRingkasanKategori(List L, const string &awal, const string &akhir);

bool saveList(List L, Pengaturan S, const string &file);
bool loadList(List &L, Pengaturan &S, const string &file);

void initQueue(PaymentQueue &Q);
bool queueKosong(PaymentQueue Q);
void enqueue(PaymentQueue &Q, Pembayaran P);
bool dequeue(PaymentQueue &Q, Pembayaran &P);
void tampilQueue(PaymentQueue Q);
void clearQueue(PaymentQueue &Q);
bool saveQueue(PaymentQueue Q, const string &file);
void loadQueue(PaymentQueue &Q, const string &file);

void tampilTreeLaporan(List L);
#endif
