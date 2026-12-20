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
