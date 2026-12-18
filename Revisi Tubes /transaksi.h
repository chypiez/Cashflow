#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include <string>
using namespace std;

const int JML_KATEGORI = 6;
extern const string KATEGORI[JML_KATEGORI];
const int JML_PERIODE = 4;
extern const string NAMA_PERIODE[JML_PERIODE];

struct Transaksi {
    int id;
    string tanggal;
    string keterangan;
    string kategori;
    long long nominal;
    string tipe;
};
typedef Transaksi infotype;

typedef struct Node *address;
struct Node { infotype info; address next; };
struct List { address first; int nextId; };
struct Pengaturan { int periodeUtama; long long anggaran[JML_PERIODE]; };

// Double Linked List untuk riwayat transaksi dua arah.
struct DoubleNode { infotype info; DoubleNode *prev; DoubleNode *next; };

// Stack: snapshot data transaksi untuk fitur Undo.
struct UndoNode { List snapshot; UndoNode *next; };
struct UndoStack { UndoNode *top; };

// Queue: antrean pembayaran terencana (FIFO).
struct Pembayaran { int id; string tanggal; string keterangan; string kategori; long long nominal; };
struct QueueNode { Pembayaran info; QueueNode *next; };
struct PaymentQueue { QueueNode *front; QueueNode *rear; int nextId; };

// Tree: BST berdasarkan tahun, dengan ringkasan transaksi per bulan.
struct MonthSummary { int bulan; long long pemasukan; long long pengeluaran; MonthSummary *next; };
struct YearNode { int tahun; MonthSummary *bulan; YearNode *left; YearNode *right; };

// Graph: vertex kategori, edge berbobot jika dua kategori muncul pada tanggal sama.
struct CategoryGraph { int vertices; long long edge[JML_KATEGORI][JML_KATEGORI]; };

void createList(List &L);
bool isEmpty(List L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertLast(List &L, address P);
void insertAfter(address Prec, address P);
void deleteFirst(List &L, address &P);
void deleteLast(List &L, address &P);
void deleteAfter(address Prec, address &P);
void clearList(List &L);
int countNodes(List L);
address findByID(List L, int id);
int searchKeyword(List L, const string &kw);
address findMaxPengeluaran(List L, const string &prefix = "");
long long totalPengeluaran(List L, const string &prefix = "");
long long totalPemasukan(List L, const string &prefix = "");
string formatRupiah(long long n);
void printHeader();
void printRow(const infotype &t);
void printAll(List L);
void printRange(List L, const string &awal, const string &akhir);
void printRingkasanKategori(List L, const string &awal, const string &akhir);
string toStr(long long n);
bool parseLL(const string &s, long long &out);
bool isValidDate(const string &s);
string todayString();
bool saveList(List L, Pengaturan S, const string &file);
bool loadList(List &L, Pengaturan &S, const string &file);
string geserHari(const string &tgl, int n);
void rentangPeriode(int periode, const string &tgl, string &awal, string &akhir);
string labelRentang(const string &awal, const string &akhir);
long long totalPengeluaranRange(List L, const string &awal, const string &akhir);
long long totalPemasukanRange(List L, const string &awal, const string &akhir);
address findMaxPengeluaranRange(List L, const string &awal, const string &akhir);

// Double Linked List
void tampilDoubleLinkedList(List L);

// Stack
void initUndo(UndoStack &S);
void pushUndo(UndoStack &S, List L);
bool undoAksi(UndoStack &S, List &L);
void clearUndo(UndoStack &S);

// Queue
void initQueue(PaymentQueue &Q);
bool queueKosong(PaymentQueue Q);
void enqueue(PaymentQueue &Q, Pembayaran P);
bool dequeue(PaymentQueue &Q, Pembayaran &P);
void tampilQueue(PaymentQueue Q);
void clearQueue(PaymentQueue &Q);
bool saveQueue(PaymentQueue Q, const string &file);
void loadQueue(PaymentQueue &Q, const string &file);

// Tree dan Graph
void tampilTreeLaporan(List L);
void tampilGraphKategori(List L);

#endif
