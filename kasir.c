#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100

typedef struct {
    int id;
    char nama[50];
    int harga;
    int stok;
} Produk;

typedef struct {
    int id;
    char pelanggan[50];
    int idProduk;
    char namaProduk[50];
    int qty;
    int total;
    char bayar[10];
    long timestamp;
    char waktu[25];
} Transaksi;

Produk produk[MAX];
int jumlahProduk = 0;

Transaksi trx[MAX];
int jumlahTrx = 0;

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseScreen() {
    printf("\nTekan Enter untuk kembali ke menu...");
    while (getchar() != '\n');
    getchar();
}

int hitungTotalOmzet() {
    int sum = 0;
    for (int i = 0; i < jumlahTrx; i++) sum += trx[i].total;
    return sum;
}

void tampilHeader(const char *subjudul) {
    clearScreen();
    printf("+==========================================================+\n");
    printf("|                  BAKEAWAY BAKERY - KASIR                 |\n");
    printf("| %-56s |\n", subjudul);
    printf("+==========================================================+\n");
    printf("| Varian: %-3d | Transaksi: %-4d | Omzet: Rp %-14d |\n",
           jumlahProduk, jumlahTrx, hitungTotalOmzet());
    printf("+==========================================================+\n\n");
}

// file processing
void simpanProduk() {
    FILE *fp = fopen("produk.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < jumlahProduk; i++) {
        fprintf(fp, "%d#%s#%d#%d\n",
                produk[i].id, produk[i].nama, produk[i].harga, produk[i].stok);
    }
    fclose(fp);
}

void muatProduk() {
    FILE *fp = fopen("produk.txt", "r");
    if (fp == NULL) {
        char namaDefault[4][50] = {"Roti Original", "Roti Vanilla", "Roti Cokelat", "Roti Keju"};
        jumlahProduk = 4;
        for (int i = 0; i < 4; i++) {
            produk[i].id = i + 1;
            strcpy(produk[i].nama, namaDefault[i]);
            produk[i].harga = 8000;
            produk[i].stok = 50;
        }
        simpanProduk();
        return;
    }
    jumlahProduk = 0;
    while (fscanf(fp, "%d#%[^#]#%d#%d\n",
                  &produk[jumlahProduk].id,
                  produk[jumlahProduk].nama,
                  &produk[jumlahProduk].harga,
                  &produk[jumlahProduk].stok) == 4) {
        jumlahProduk++;
    }
    fclose(fp);
}

void simpanTransaksi() {
    FILE *fp = fopen("transaksi.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < jumlahTrx; i++) {
        fprintf(fp, "%d#%s#%d#%s#%d#%d#%s#%ld#%s\n",
                trx[i].id, trx[i].pelanggan, trx[i].idProduk, trx[i].namaProduk,
                trx[i].qty, trx[i].total, trx[i].bayar, trx[i].timestamp, trx[i].waktu);
    }
    fclose(fp);
}

void muatTransaksi() {
    FILE *fp = fopen("transaksi.txt", "r");
    if (fp == NULL) return;
    jumlahTrx = 0;
    while (fscanf(fp, "%d#%[^#]#%d#%[^#]#%d#%d#%[^#]#%ld#%[^\n]\n",
                  &trx[jumlahTrx].id,
                  trx[jumlahTrx].pelanggan,
                  &trx[jumlahTrx].idProduk,
                  trx[jumlahTrx].namaProduk,
                  &trx[jumlahTrx].qty,
                  &trx[jumlahTrx].total,
                  trx[jumlahTrx].bayar,
                  &trx[jumlahTrx].timestamp,
                  trx[jumlahTrx].waktu) == 9) {
        jumlahTrx++;
    }
    fclose(fp);
}

// sorting
void sortStok(int asc) {
    for (int i = 0; i < jumlahProduk - 1; i++) {
        for (int j = 0; j < jumlahProduk - i - 1; j++) {
            int tukar = asc ? (produk[j].stok > produk[j + 1].stok)
                            : (produk[j].stok < produk[j + 1].stok);
            if (tukar) {
                Produk temp = produk[j];
                produk[j] = produk[j + 1];
                produk[j + 1] = temp;
            }
        }
    }
}

void sortTimestamp(int terbaru) {
    for (int i = 0; i < jumlahTrx - 1; i++) {
        for (int j = 0; j < jumlahTrx - i - 1; j++) {
            int tukar = terbaru ? (trx[j].timestamp < trx[j + 1].timestamp)
                                : (trx[j].timestamp > trx[j + 1].timestamp);
            if (tukar) {
                Transaksi temp = trx[j];
                trx[j] = trx[j + 1];
                trx[j + 1] = temp;
            }
        }
    }
}

void sortNamaPelanggan(int asc) {
    for (int i = 0; i < jumlahTrx - 1; i++) {
        for (int j = 0; j < jumlahTrx - i - 1; j++) {
            int cmp = strcmp(trx[j].pelanggan, trx[j + 1].pelanggan);
            int tukar = asc ? (cmp > 0) : (cmp < 0);
            if (tukar) {
                Transaksi temp = trx[j];
                trx[j] = trx[j + 1];
                trx[j + 1] = temp;
            }
        }
    }
}

// struk
void tampilProduk() {
    printf("+----+----------------------+------------+--------+\n");
    printf("| ID | Nama Roti            | Harga      | Stok   |\n");
    printf("+----+----------------------+------------+--------+\n");
    for (int i = 0; i < jumlahProduk; i++) {
        printf("| %-2d | %-20s | Rp %-7d | %6d |\n",
               produk[i].id, produk[i].nama, produk[i].harga, produk[i].stok);
    }
    printf("+----+----------------------+------------+--------+\n");
}

void tampilTransaksi() {
    printf("+----+----------------+----------------+-----+-----------+-------+---------------------+\n");
    printf("| ID | Pelanggan      | Produk         | Qty | Total     | Bayar | Waktu               |\n");
    printf("+----+----------------+----------------+-----+-----------+-------+---------------------+\n");
    if (jumlahTrx == 0) {
        printf("|                            Belum ada transaksi tercatat                             |\n");
    }
    for (int i = 0; i < jumlahTrx; i++) {
        printf("| %-2d | %-14.14s | %-14.14s | %3d | Rp %-6d | %-5s | %-19s |\n",
               trx[i].id, trx[i].pelanggan, trx[i].namaProduk,
               trx[i].qty, trx[i].total, trx[i].bayar, trx[i].waktu);
    }
    printf("+----+----------------+----------------+-----+-----------+-------+---------------------+\n");
}

void cetakStruk(Transaksi t, int uangDiterima) {
    printf("\n+--------------------------------------+\n");
    printf("|           STRUK BAKEAWAY             |\n");
    printf("+--------------------------------------+\n");
    printf("| ID Order  : #%-23d |\n", t.id);
    printf("| Waktu     : %-24s |\n", t.waktu);
    printf("| Pelanggan : %-24.24s |\n", t.pelanggan);
    printf("+--------------------------------------+\n");
    printf("| %-20.20s x%-2d  Rp %-7d |\n", t.namaProduk, t.qty, t.total);
    printf("+--------------------------------------+\n");
    printf("| Total (%-5s)          Rp %-10d |\n", t.bayar, t.total);
    if (strcmp(t.bayar, "TUNAI") == 0) {
        printf("| Tunai                  Rp %-10d |\n", uangDiterima);
        printf("| Kembalian              Rp %-10d |\n", uangDiterima - t.total);
    }
    printf("+--------------------------------------+\n");
    printf("|    Terima kasih telah berbelanja!    |\n");
    printf("+--------------------------------------+\n");
}
// fitur kasir
void transaksiBaru() {
    int idCari, qty, pilihBayar, uang = 0, idx = -1;
    tampilHeader("Transaksi Kasir Baru");
    tampilProduk();

    printf("\nPilih ID Roti (0 batal): ");
    scanf("%d", &idCari);
    if (idCari == 0) return;

    for (int i = 0; i < jumlahProduk; i++) {
        if (produk[i].id == idCari) idx = i;
    }
    if (idx == -1) {
        printf("\n[!] Produk tidak ditemukan.\n");
        pauseScreen();
        return;
    }

    printf("Jumlah beli (pcs)      : ");
    scanf("%d", &qty);
    if (qty <= 0 || qty > produk[idx].stok) {
        printf("\n[!] Jumlah tidak valid atau stok tidak mencukupi.\n");
        pauseScreen();
        return;
    }

    Transaksi baru;
    baru.id = (jumlahTrx == 0) ? 1 : trx[jumlahTrx - 1].id + 1;
    printf("Nama pelanggan         : ");
    scanf(" %[^\n]", baru.pelanggan);

    baru.idProduk = produk[idx].id;
    strcpy(baru.namaProduk, produk[idx].nama);
    baru.qty = qty;
    baru.total = produk[idx].harga * qty;

    printf("Metode bayar [1] TUNAI  [2] QRIS : ");
    scanf("%d", &pilihBayar);
    strcpy(baru.bayar, (pilihBayar == 2) ? "QRIS" : "TUNAI");

    if (pilihBayar == 1) {
        printf("Total Rp %d | Uang diterima : Rp ", baru.total);
        scanf("%d", &uang);
        if (uang < baru.total) {
            printf("\n[!] Uang kurang. Transaksi dibatalkan.\n");
            pauseScreen();
            return;
        }
    }

    time_t now = time(NULL);
    baru.timestamp = (long)now;
    strftime(baru.waktu, sizeof(baru.waktu), "%Y-%m-%d %H:%M:%S", localtime(&now));

    produk[idx].stok -= qty;
    trx[jumlahTrx++] = baru;

    simpanProduk();
    simpanTransaksi();
    cetakStruk(baru, uang);
    pauseScreen();
}

void riwayatTransaksi() {
    int sub;
    tampilHeader("Riwayat & Urutkan Transaksi");
    printf("Urutkan berdasarkan:\n");
    printf("  [1] Waktu Terbaru\n");
    printf("  [2] Waktu Terlama\n");
    printf("  [3] Nama Pelanggan (A - Z)\n");
    printf("  [4] Nama Pelanggan (Z - A)\n");
    printf("Pilih urutan: ");
    scanf("%d", &sub);

    if (sub == 1) sortTimestamp(1);
    else if (sub == 2) sortTimestamp(0);
    else if (sub == 3) sortNamaPelanggan(1);
    else if (sub == 4) sortNamaPelanggan(0);

    printf("\n");
    tampilTransaksi();
    pauseScreen();
}

void ubahTransaksi() {
    int idCari, idx = -1, pilihBayar;
    tampilHeader("Ubah Data Transaksi");
    tampilTransaksi();
    if (jumlahTrx == 0) { pauseScreen(); return; }

    printf("\nID Transaksi yang diubah (0 batal): ");
    scanf("%d", &idCari);
    if (idCari == 0) return;

    for (int i = 0; i < jumlahTrx; i++) {
        if (trx[i].id == idCari) idx = i;
    }
    if (idx == -1) {
        printf("\n[!] Transaksi tidak ditemukan.\n");
        pauseScreen();
        return;
    }

    printf("Nama pelanggan baru : ");
    scanf(" %[^\n]", trx[idx].pelanggan);
    printf("Metode bayar [1] TUNAI [2] QRIS : ");
    scanf("%d", &pilihBayar);
    strcpy(trx[idx].bayar, (pilihBayar == 2) ? "QRIS" : "TUNAI");

    simpanTransaksi();
    printf("\n[OK] Data transaksi #%d berhasil diperbarui.\n", idCari);
    pauseScreen();
}

void hapusTransaksi() {
    int idCari, idx = -1;
    tampilHeader("Hapus Transaksi");
    tampilTransaksi();
    if (jumlahTrx == 0) { pauseScreen(); return; }

    printf("\nID Transaksi yang dihapus (0 batal): ");
    scanf("%d", &idCari);
    if (idCari == 0) return;

    for (int i = 0; i < jumlahTrx; i++) {
        if (trx[i].id == idCari) idx = i;
    }
    if (idx == -1) {
        printf("\n[!] Transaksi tidak ditemukan.\n");
        pauseScreen();
        return;
    }

    for (int i = 0; i < jumlahProduk; i++) {
        if (produk[i].id == trx[idx].idProduk) {
            produk[i].stok += trx[idx].qty;
        }
    }

    for (int i = idx; i < jumlahTrx - 1; i++) {
        trx[i] = trx[i + 1];
    }
    jumlahTrx--;

    simpanProduk();
    simpanTransaksi();
    printf("\n[OK] Transaksi #%d dihapus dan stok dikembalikan.\n", idCari);
    pauseScreen();
}

void daftarStokRoti() {
    int sub;
    tampilHeader("Daftar & Urutkan Stok Roti");
    printf("Urutkan stok:\n");
    printf("  [1] Stok Terkecil -> Terbesar\n");
    printf("  [2] Stok Terbesar -> Terkecil\n");
    printf("Pilih urutan: ");
    scanf("%d", &sub);

    sortStok(sub == 1);
    printf("\n");
    tampilProduk();
    pauseScreen();
}

void perbaruiStokRoti() {
    int idCari, stokBaru, idx = -1;
    tampilHeader("Perbarui Stok Roti");
    tampilProduk();

    printf("\nID Roti yang diubah stoknya (0 batal): ");
    scanf("%d", &idCari);
    if (idCari == 0) return;

    for (int i = 0; i < jumlahProduk; i++) {
        if (produk[i].id == idCari) idx = i;
    }
    if (idx == -1) {
        printf("\n[!] Produk tidak ditemukan.\n");
        pauseScreen();
        return;
    }

    printf("Stok baru untuk %s : ", produk[idx].nama);
    scanf("%d", &stokBaru);
    if (stokBaru >= 0) {
        produk[idx].stok = stokBaru;
        simpanProduk();
        printf("\n[OK] Stok %s diperbarui menjadi %d.\n", produk[idx].nama, stokBaru);
    }
    pauseScreen();
}

void cariPelanggan() {
    char keyword[50];
    int ketemu = 0;
    tampilHeader("Cari Transaksi Pelanggan");
    printf("Masukkan nama pelanggan: ");
    scanf(" %[^\n]", keyword);

    printf("\n+----+----------------+----------------+-----+-----------+-------+---------------------+\n");
    printf("| ID | Pelanggan      | Produk         | Qty | Total     | Bayar | Waktu               |\n");
    printf("+----+----------------+----------------+-----+-----------+-------+---------------------+\n");
    for (int i = 0; i < jumlahTrx; i++) {
        if (strstr(trx[i].pelanggan, keyword) != NULL) {
            printf("| %-2d | %-14.14s | %-14.14s | %3d | Rp %-6d | %-5s | %-19s |\n",
                   trx[i].id, trx[i].pelanggan, trx[i].namaProduk,
                   trx[i].qty, trx[i].total, trx[i].bayar, trx[i].waktu);
            ketemu = 1;
        }
    }
    if (!ketemu) {
        printf("|                         Data pelanggan tidak ditemukan                              |\n");
    }
    printf("+----+----------------+----------------+-----+-----------+-------+---------------------+\n");
    pauseScreen();
}

// menu utama
int main() {
    int menu;
    muatProduk();
    muatTransaksi();

    do {
        tampilHeader("Menu Utama Operasional");
        printf("  +------------------------------------------------------+\n");
        printf("  |  [1] Transaksi Kasir Baru                            |\n");
        printf("  |  [2] Riwayat & Urutkan Transaksi                     |\n");
        printf("  |  [3] Ubah Data Transaksi                             |\n");
        printf("  |  [4] Hapus Transaksi                                 |\n");
        printf("  |  [5] Daftar & Urutkan Stok Roti                      |\n");
        printf("  |  [6] Perbarui Stok Roti                              |\n");
        printf("  |  [7] Cari Transaksi Pelanggan                        |\n");
        printf("  |  [0] Keluar                                          |\n");
        printf("  +------------------------------------------------------+\n");
        printf("\n  Pilih menu (0-7): ");
        scanf("%d", &menu);

        switch (menu) {
            case 1: transaksiBaru(); break;
            case 2: riwayatTransaksi(); break;
            case 3: ubahTransaksi(); break;
            case 4: hapusTransaksi(); break;
            case 5: daftarStokRoti(); break;
            case 6: perbaruiStokRoti(); break;
            case 7: cariPelanggan(); break;
        }
    } while (menu != 0);

    clearScreen();
    printf("Data tersimpan otomatis di produk.txt & transaksi.txt. Terima kasih!\n");
    return 0;
}
