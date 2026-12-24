#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cctype>
#include <ctime>
#include <algorithm>
#include "transaksi.h"
using namespace std;

static string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

string bacaString(const string &prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) exit(0);
    return trim(s);
}

long long bacaAngka(const string &prompt, long long minv = 0) {
    while (true) {
        string s = bacaString(prompt);
        long long v;
        if (parseLL(s, v) && v >= minv) return v;
        cout << "  Input tidak valid. Masukkan angka >= " << minv << ".\n";
    }
}

string bacaTanggal(const string &prompt, bool kosongHariIni) {
    while (true) {
        string s = bacaString(prompt);
        if (s.empty() && kosongHariIni) return todayString();
        if (isValidDate(s)) return s;
        cout << "  Format tanggal salah. Gunakan YYYY-MM-DD (contoh 2026-05-20).\n";
    }
}

string pilihTipe() {
    cout << "Jenis transaksi:\n  1. Pengeluaran\n  2. Pemasukan\n";
    long long p;
    do { p = bacaAngka("Pilih (1-2): "); } while (p < 1 || p > 2);
    return p == 1 ? "Pengeluaran" : "Pemasukan";
}

string pilihKategori(const string &tipe) {
    bool masuk = tipe == "Pemasukan";
    const string *kat = masuk ? KATEGORI_MASUK : KATEGORI_KELUAR;
    int n = masuk ? JML_MASUK : JML_KELUAR;
    cout << (masuk ? "Sumber pemasukan:\n" : "Kategori pengeluaran:\n");
    for (int i = 0; i < n; i++) cout << "  " << i + 1 << ". " << kat[i] << "\n";
    long long p;
    do { p = bacaAngka("Pilih (1-" + toStr(n) + "): "); } while (p < 1 || p > n);
    return kat[p - 1];
}

string bacaKeterangan(const string &prompt) {
    string s;
    do { s = bacaString(prompt); } while (s.empty());
    for (size_t i = 0; i < s.size(); i++) if (s[i] == '|') s[i] = '-';
    return s;
}

void tekanEnter() { bacaString("\nTekan Enter untuk lanjut..."); }

static string hashPass(const string &p) {
    unsigned long h = 5381;
    for (size_t i = 0; i < p.size(); i++) h = h * 33 + (unsigned char)p[i];
    ostringstream o;
    o << h;
    return o.str();
}

static bool namaValid(const string &u) {
    if (u.empty() || u.size() > 20) return false;
    for (size_t i = 0; i < u.size(); i++)
        if (!isalnum((unsigned char)u[i]) && u[i] != '_') return false;
    return true;
}

struct Akun { string nama, pass, email; };   // email kosong: belum diatur

static bool bacaAkun(const string &baris, Akun &a) {
    istringstream in(baris);
    if (!(in >> a.nama >> a.pass)) return false;
    if (!(in >> a.email) || a.email.find('@') == string::npos) a.email = "";
    return true;
}

static bool cariUser(const string &u, Akun &out) {
    ifstream f("users.txt");
    string baris;
    while (getline(f, baris)) {
        Akun a;
        if (bacaAkun(baris, a) && a.nama == u) { out = a; return true; }
    }
    return false;
}

// tulis ulang users.txt: akun yang sama diganti, akun baru ditambahkan
static bool simpanAkun(const Akun &baru) {
    ostringstream isi;
    bool ada = false;
    {
        ifstream f("users.txt");
        string baris;
        while (getline(f, baris)) {
            Akun a;
            if (!bacaAkun(baris, a)) continue;
            if (a.nama == baru.nama) { a = baru; ada = true; }
            isi << a.nama << " " << a.pass;
            if (!a.email.empty()) isi << " " << a.email;
            isi << "\n";
        }
    }
    if (!ada) isi << baru.nama << " " << baru.pass << " " << baru.email << "\n";
    ofstream f("users.txt");
    f << isi.str();
    return f.good();
}

static string bacaEmail() {
    while (true) {
        string e = bacaString("Email (untuk kode OTP): ");
        size_t at = e.find('@');
        if (at != string::npos && at > 0 && e.find('.', at + 2) != string::npos &&
            e[e.size() - 1] != '.' && e.find(' ') == string::npos) return e;
        cout << "  Format email tidak valid.\n";
    }
}

static string samarkan(const string &e) {
    size_t at = e.find('@');
    return e.substr(0, at < 2 ? 1 : 2) + "***" + e.substr(at);
}

// SIMULASI: kode ditampilkan di layar, belum benar-benar dikirim ke email
static bool verifikasiOTP(const string &email) {
    string kode;
    for (int i = 0; i < 6; i++) kode += (char)('0' + rand() % 10);
    time_t dibuat = time(NULL);
    cout << "\nKode OTP dikirim ke " << samarkan(email) << "\n"
         << "[SIMULASI EMAIL] Kode OTP kamu: " << kode << " (berlaku 2 menit)\n";
    for (int sisa = 3; sisa > 0; sisa--) {
        string input = bacaString("Masukkan kode OTP: ");
        if (difftime(time(NULL), dibuat) > 120) { cout << "Kode sudah kedaluwarsa.\n"; return false; }
        if (input == kode) return true;
        cout << "  Kode salah. Sisa percobaan: " << sisa - 1 << "\n";
    }
    return false;
}

static string passwordBaru(const string &prompt) {
    while (true) {
        string p = bacaString(prompt);
        if (p.size() < 4) cout << "  Minimal 4 karakter.\n";
        else if (bacaString("Ulangi password: ") != p) cout << "  Password tidak sama.\n";
        else return p;
    }
}

void registrasi() {
    cout << "\n=== REGISTRASI AKUN ===\n";
    Akun a;
    string u = bacaString("Username 1 sampai 20 karakter (huruf, angka, garis bawah): ");
    if (!namaValid(u)) { cout << "Username tidak valid.\n"; return; }
    if (cariUser(u, a)) { cout << "Username sudah dipakai.\n"; return; }
    a.nama = u;
    a.pass = hashPass(passwordBaru("Password (min 4 karakter): "));
    a.email = bacaEmail();
    if (simpanAkun(a)) cout << "Registrasi berhasil! Silakan login.\n";
    else cout << "Gagal menyimpan akun.\n";
}

bool login(string &userOut) {
    cout << "\n=== LOGIN ===\n";
    string u = bacaString("Username: ");
    string p = bacaString("Password: ");
    Akun a;
    if (!cariUser(u, a) || a.pass != hashPass(p)) {
        cout << "Username atau password salah.\n";
        return false;
    }
    cout << "Login berhasil. Halo, " << u << "!\n";
    if (a.email.empty()) {   // akun lama
        a.email = bacaEmail();
        simpanAkun(a);
    }
    userOut = u;
    return true;
}

void lupaPassword() {
    cout << "\n=== LUPA PASSWORD ===\n";
    Akun a;
    if (!cariUser(bacaString("Username: "), a)) { cout << "Username tidak ditemukan.\n"; return; }
    if (a.email.empty()) { cout << "Akun ini belum punya email. Login dulu untuk mengisinya.\n"; return; }
    if (!verifikasiOTP(a.email)) { cout << "Verifikasi gagal.\n"; return; }
    a.pass = hashPass(passwordBaru("Password baru: "));
    if (simpanAkun(a)) cout << "Password berhasil diganti. Silakan login.\n";
    else cout << "Gagal menyimpan password.\n";
}

static void cekSatu(const string &nama, long long total, long long batas) {
    if (batas <= 0) return;
    if (total > batas)
        cout << "  [PERINGATAN] Pengeluaran " << nama << " melebihi batas! ("
             << formatRupiah(total) << " / " << formatRupiah(batas) << ")\n";
    else if (total * 100 >= batas * 80)
        cout << "  [HATI-HATI] Pengeluaran " << nama << " sudah " << (total * 100 / batas)
             << "% dari batas (" << formatRupiah(total) << " / " << formatRupiah(batas) << ")\n";
}

void cekPeringatan(List L, Pengaturan S, const string &tanggal) {
    for (int i = 0; i < JML_PERIODE; i++) {
        if (S.anggaran[i] <= 0) continue;
        string a, b;
        rentangPeriode(i, tanggal, a, b);
        cekSatu(NAMA_PERIODE[i], totalPengeluaranRange(L, a, b), S.anggaran[i]);
    }
}

int pilihPeriode() {
    cout << "Periode anggaran:\n";
    for (int i = 0; i < JML_PERIODE; i++) cout << "  " << i + 1 << ". " << NAMA_PERIODE[i] << "\n";
    long long p;
    do { p = bacaAngka("Pilih periode (1-4): "); } while (p < 1 || p > JML_PERIODE);
    return (int)p - 1;
}

infotype inputTransaksi(List &L) {
    infotype t;
    t.id = L.nextId;
    t.tipe = pilihTipe();
    t.tanggal = bacaTanggal("Tanggal (YYYY-MM-DD, kosong = hari ini): ", true);
    t.kategori = pilihKategori(t.tipe);
    t.keterangan = bacaKeterangan("Keterangan: ");
    t.nominal = bacaAngka("Nominal (Rp): ", 1);
    return t;
}

void menuTambah(List &L, Pengaturan &S) {
    cout << "\n=== TAMBAH TRANSAKSI ===\n";
    infotype t = inputTransaksi(L);
    L.nextId++;
    insertUrut(L, alokasi(t));

    cout << "Transaksi berhasil ditambahkan dengan ID " << t.id << ".\n";
    if (t.tipe == "Pengeluaran") cekPeringatan(L, S, t.tanggal);
}

void menuUbah(List &L, Pengaturan &S) {
    cout << "\n=== UBAH TRANSAKSI ===\n";
    if (isEmpty(L)) { cout << "Belum ada transaksi.\n"; return; }
    address P = findByID(L, (int)bacaAngka("ID transaksi yang diubah: "));
    if (P == NULL) { cout << "ID tidak ditemukan.\n"; return; }
    printHeader();
    printRow(P->info);
    cout << "\n(kosongkan input untuk mempertahankan nilai lama)\n";

    bool gantiTipe = bacaString("Ubah jenis transaksi? (y/n): ") == "y";
    string lama = P->info.tipe;
    if (gantiTipe) P->info.tipe = pilihTipe();
    string s = bacaString("Tanggal baru (YYYY-MM-DD): ");
    if (!s.empty()) {
        if (isValidDate(s)) P->info.tanggal = s;
        else cout << "  Format tanggal salah, tanggal tidak diubah.\n";
    }
    // jika jenis berganti, kategori wajib dipilih ulang
    if (P->info.tipe != lama || bacaString("Ubah kategori? (y/n): ") == "y")
        P->info.kategori = pilihKategori(P->info.tipe);
    s = bacaString("Keterangan baru: ");
    if (!s.empty()) {
        for (size_t i = 0; i < s.size(); i++) if (s[i] == '|') s[i] = '-';
        P->info.keterangan = s;
    }
    s = bacaString("Nominal baru: ");
    if (!s.empty()) {
        long long v;
        if (parseLL(s, v) && v > 0) P->info.nominal = v;
        else cout << "  Nominal tidak valid, tidak diubah.\n";
    }
    lepas(L, P);
    insertUrut(L, P);
    cout << "Transaksi berhasil diperbarui.\n";
    if (P->info.tipe == "Pengeluaran") cekPeringatan(L, S, P->info.tanggal);
}

void menuHapus(List &L) {
    cout << "\n=== HAPUS TRANSAKSI ===\n";
    if (isEmpty(L)) { cout << "Belum ada transaksi.\n"; return; }
    address P = findByID(L, (int)bacaAngka("ID transaksi yang dihapus: "));
    if (P == NULL) { cout << "ID tidak ditemukan.\n"; return; }
    printHeader();
    printRow(P->info);
    if (bacaString("Yakin hapus? (y/n): ") != "y") { cout << "Dibatalkan.\n"; return; }
    lepas(L, P);
    dealokasi(P);
    cout << "Transaksi dihapus.\n";
}

void menuCari(List &L) {
    cout << "\n=== CARI TRANSAKSI ===\n";
    if (isEmpty(L)) { cout << "Belum ada transaksi.\n"; return; }
    cout << "1. Berdasarkan ID\n2. Berdasarkan kata kunci (keterangan/kategori)\n";
    long long p;
    do { p = bacaAngka("Pilih (1-2): "); } while (p < 1 || p > 2);
    if (p == 1) {
        int id = (int)bacaAngka("ID: ");
        address P = findByID(L, id);
        if (P == NULL) cout << "Transaksi tidak ditemukan.\n";
        else { printHeader(); printRow(P->info); }
    } else {
        string kw = bacaString("Kata kunci: ");
        int n = searchKeyword(L, kw);
        if (n == 0) cout << "Tidak ada transaksi yang cocok.\n";
        else cout << string(85, '-') << "\nDitemukan " << n << " transaksi.\n";
    }
}

void menuTerbesar(List &L) {
    cout << "\n=== PENGELUARAN TERBESAR ===\n";
    string prefix = bacaString("Periode (YYYY-MM / YYYY, kosong = semua): ");
    address M = findMaxPengeluaran(L, prefix);
    if (M == NULL) { cout << "Tidak ada pengeluaran pada periode tersebut.\n"; return; }
    printHeader();
    printRow(M->info);
}

void menuRingkasan(List &L, Pengaturan &S) {
    cout << "\n=== RINGKASAN & SISA ANGGARAN ===\n";
    cout << "Periode utama kamu: " << NAMA_PERIODE[S.periodeUtama] << " (kosongkan untuk memakainya)\n";
    for (int i = 0; i < JML_PERIODE; i++) cout << "  " << i + 1 << ". " << NAMA_PERIODE[i] << "\n";
    int p = S.periodeUtama;
    while (true) {
        string s = bacaString("Pilih periode (1-4): ");
        if (s.empty()) break;
        long long v;
        if (parseLL(s, v) && v >= 1 && v <= JML_PERIODE) { p = (int)v - 1; break; }
        cout << "  Pilihan tidak valid.\n";
    }
    string acuan = bacaTanggal("Tanggal acuan (YYYY-MM-DD, kosong = hari ini): ", true);
    string awal, akhir;
    rentangPeriode(p, acuan, awal, akhir);

    long long out = totalPengeluaranRange(L, awal, akhir);
    long long in = totalPemasukanRange(L, awal, akhir);
    cout << "\nPeriode             : " << NAMA_PERIODE[p] << " (" << labelRentang(awal, akhir) << ")\n";
    if (S.anggaran[p] > 0) cout << "Anggaran            : " << formatRupiah(S.anggaran[p]) << "\n";
    else cout << "Anggaran            : belum diatur (lihat menu 10)\n";
    cout << "Total pemasukan     : " << formatRupiah(in) << "\n";
    cout << "Total pengeluaran   : " << formatRupiah(out) << "\n";
    if (S.anggaran[p] > 0) {
        cout << "Sisa anggaran       : " << formatRupiah(S.anggaran[p] - out) << "\n";
        if (out > S.anggaran[p]) cout << "  [!] Pengeluaran melebihi anggaran " << NAMA_PERIODE[p] << ".\n";
    }
    printRingkasanKategori(L, awal, akhir);

    address M = findMaxPengeluaranRange(L, awal, akhir);
    if (M != NULL) {
        cout << "\nPengeluaran terbesar periode ini: " << M->info.keterangan << " ("
             << formatRupiah(M->info.nominal) << ", " << M->info.tanggal << ")\n";
    }
}

void menuFilter(List &L) {
    cout << "\n=== FILTER RENTANG TANGGAL ===\n";
    string a = bacaTanggal("Tanggal awal  (YYYY-MM-DD): ", false);
    string b = bacaTanggal("Tanggal akhir (YYYY-MM-DD): ", false);
    if (a > b) swap(a, b);
    printRange(L, a, b);
}

void menuPengaturan(Pengaturan &S) {
    cout << "\n=== ATUR ANGGARAN & PERINGATAN ===\n";
    cout << "Periode utama      : " << NAMA_PERIODE[S.periodeUtama] << "\n";
    for (int i = 0; i < JML_PERIODE; i++)
        cout << "Anggaran " << NAMA_PERIODE[i] << string(10 - NAMA_PERIODE[i].size(), ' ') << ": "
             << (S.anggaran[i] ? formatRupiah(S.anggaran[i]) : "nonaktif") << "\n";
    cout << "\n1. Ganti periode utama\n2. Atur anggaran harian\n3. Atur anggaran mingguan\n"
            "4. Atur anggaran bulanan\n5. Atur anggaran tahunan\n0. Kembali\n";
    long long p;
    do { p = bacaAngka("Pilih (0-5): "); } while (p > 5);
    if (p == 0) return;
    if (p == 1) {
        S.periodeUtama = pilihPeriode();
    } else {
        int i = (int)p - 2;
        S.anggaran[i] = bacaAngka("Anggaran " + NAMA_PERIODE[i] + " (Rp, 0 = nonaktif): ");
    }
    cout << "Pengaturan disimpan.\n";
}


void menuAntrean(PaymentQueue &Q, List &L, Pengaturan &S) {
    cout << "\n=== TAGIHAN & PEMBAYARAN ===\n";
    cout << "1. Tambah tagihan\n2. Bayar tagihan terdepan\n3. Lihat antrean tagihan\n0. Kembali\n";
    long long p; do { p=bacaAngka("Pilih (0-3): "); } while(p>3);
    if(p==1) {
        Pembayaran P; P.tanggal=bacaTanggal("Tanggal jatuh tempo (YYYY-MM-DD): ",false);
        P.kategori = pilihKategori("Pengeluaran");
        P.keterangan = bacaKeterangan("Keterangan: ");
        P.nominal = bacaAngka("Nominal (Rp): ", 1);
        enqueue(Q,P); cout << "Pembayaran masuk ke antrean. ID: " << Q.nextId-1 << "\n";
    } else if(p==2) {
        Pembayaran P;
        if(!queueKosong(Q)) {
            // Pembayaran yang diproses otomatis dicatat sebagai transaksi pengeluaran.
            dequeue(Q,P);
            infotype T; T.id=L.nextId++; T.tanggal=todayString(); T.keterangan=P.keterangan;
            T.kategori=P.kategori; T.nominal=P.nominal; T.tipe="Pengeluaran";
            insertUrut(L,alokasi(T));
            cout << "Pembayaran diproses dan dicatat sebagai transaksi pengeluaran. ID transaksi: "
                 << T.id << " - " << formatRupiah(T.nominal) << "\n";
            cekPeringatan(L,S,T.tanggal);
        } else cout << "Antrean masih kosong.\n";
    } else if(p==3) tampilQueue(Q);
}

void sesiPengguna(const string &user) {
    List L;
    Pengaturan S = {2, {0, 0, 0, 0}};
    createList(L);
    PaymentQueue Q; initQueue(Q);
    string file = "data_" + user + ".txt";
    string fileQueue = "pembayaran_" + user + ".txt";
    loadQueue(Q, fileQueue);

    if (loadList(L, S, file)) {
        cout << "Data dimuat: " << countNodes(L) << " transaksi.\n";
    } else {
        cout << "\nAkun baru terdeteksi. Pilih periode anggaran yang ingin kamu kelola.\n";
        S.periodeUtama = pilihPeriode();
        S.anggaran[S.periodeUtama] = bacaAngka("Anggaran " + NAMA_PERIODE[S.periodeUtama] + " (Rp, 0 = lewati dulu): ");
        cout << "Kamu bisa menambah anggaran periode lain di menu 10.\n";
    }

    while (true) {
        long long saldo = totalPemasukanRange(L, "0000", "9999") - totalPengeluaranRange(L, "0000", "9999");
        cout << "\n==============================\n"
             << "   CASHFLOW - " << user << "\n"
             << "   Saldo: " << formatRupiah(saldo) << "\n"
             << "==============================\n"
             << " 1. Tambah transaksi\n 2. Riwayat transaksi\n 3. Ubah transaksi\n 4. Hapus transaksi\n"
                " 5. Cari transaksi\n 6. Pengeluaran terbesar\n 7. Ringkasan & sisa anggaran\n"
                " 8. Filter rentang tanggal\n 9. Laporan tahunan & bulanan\n10. Atur anggaran\n"
                "11. Tagihan & pembayaran\n 0. Simpan & logout\n";
        long long m = bacaAngka("Pilih menu: ");
        switch (m) {
            case 1: menuTambah(L, S); break;
            case 2: {
                long long u;
                do { u = bacaAngka("Urutan: 1. Terbaru  2. Terlama : "); } while (u < 1 || u > 2);
                printAll(L, u == 1);
                break;
            }
            case 3: menuUbah(L, S); break;
            case 4: menuHapus(L); break;
            case 5: menuCari(L); break;
            case 6: menuTerbesar(L); break;
            case 7: menuRingkasan(L, S); break;
            case 8: menuFilter(L); break;
            case 9: tampilTreeLaporan(L); break;
            case 10: menuPengaturan(S); break;
            case 11: menuAntrean(Q, L, S); break;
            case 0: break;
            default: cout << "Menu tidak tersedia.\n";
        }
        // simpan otomatis setiap selesai satu aksi
        if (!saveList(L, S, file) || !saveQueue(Q, fileQueue)) cout << "Gagal menyimpan data!\n";
        if (m == 0) {
            clearQueue(Q); clearList(L);
            return;
        }
        tekanEnter();
    }
}

int main() {
    srand((unsigned)time(NULL));
    cout << "========================================\n";
    cout << "   CASHFLOW - Pengelolaan Keuangan Pribadi\n";
    cout << "========================================\n";
    while (true) {
        cout << "\n1. Login\n2. Registrasi\n3. Lupa password\n0. Keluar\n";
        long long p = bacaAngka("Pilih: ");
        if (p == 1) {
            string user;
            if (login(user)) sesiPengguna(user);
        } else if (p == 2) {
            registrasi();
        } else if (p == 3) {
            lupaPassword();
        } else if (p == 0) {
            cout << "Terima kasih telah menggunakan CASHFLOW!\n";
            return 0;
        } else {
            cout << "Pilihan tidak tersedia.\n";
        }
    }
}