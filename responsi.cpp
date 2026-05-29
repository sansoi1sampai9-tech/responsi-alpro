#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

class Barang {
private:
    string kode;
    string nama;
    long long harga;
    int stok;

public:
    Barang() {
        kode = "";
        nama = "";
        harga = 0;
        stok = 0;
    }

    void setData(string k, string n, long long h, int s) {
        kode = k;
        nama = n;
        harga = h;
        stok = s;
    }

    void setStok(int s) {
        stok = s;
    }

    string getKode() { return kode; }
    string getNama() { return nama; }
    long long getHarga() { return harga; }
    int getStok() { return stok; }
};

const int MAX_BARANG = 100;
Barang daftarBarang[MAX_BARANG];
int jumlahBarang = 0;
int jumlahTransaksi = 0;

void inisialisasiBarang() {
    daftarBarang[jumlahBarang++].setData("B01", "Kulkas Polytron", 2500000, 10);
    daftarBarang[jumlahBarang++].setData("B02", "Magic Com Miyako", 350000, 15);
    daftarBarang[jumlahBarang++].setData("B03", "Kipas Angin Cosmos", 200000, 20);
}

void tambahBarang() {
    if (jumlahBarang >= MAX_BARANG) {
        cout << "Tidak dapat menambahkan barang,Kapasitas gudang penuh."<< endl;
        return;
    }
    string k, n;
    long long h;
    int s;
    
    cout << "\nTAMBAH BARANG\n";
    cout << "Masukkan Kode Barang : "; cin >> k;
    cin.ignore();
    cout << "Masukkan Nama Barang : "; getline(cin, n);
    cout << "Masukkan Harga (Rp)  : "; cin >> h;
    cout << "Masukkan Jumlah Stok : "; cin >> s;

    daftarBarang[jumlahBarang].setData(k, n, h, s);
    jumlahBarang++;
    cout << ">> Barang berhasil ditambahkan\n";
}

void hapusBarang() {
    if (jumlahBarang == 0) {
        cout << "Belum ada data barang.\n";
        return;
    }
    string k;
    cout << "\nHAPUS BARANG\n";
    cout << "Masukkan Kode Barang yang akan dihapus: "; cin >> k;

    int indeksKetemu = -1;
    for (int i = 0; i < jumlahBarang; i++) {
        if (daftarBarang[i].getKode() == k) {
            indeksKetemu = i;
            break;
        }
    }

    if (indeksKetemu != -1) {
        
        for (int i = indeksKetemu; i < jumlahBarang - 1; i++) {
            daftarBarang[i] = daftarBarang[i + 1];
        }
        jumlahBarang--;
        cout << ">> Barang dengan kode " << k << " berhasil dihapus.\n";
    } else {
        cout << ">> Kode barang tidak ditemukan.\n";
    }
}

void tampilkanBarang() {
    cout << "\n=========================================================\n";
    cout << left << setw(8) << "KODE" << setw(25) << "NAMA BARANG" << setw(12) << "HARGA" << setw(8) << "STOK" << endl;
    cout << "=========================================================\n";
    for (int i = 0; i < jumlahBarang; i++) {
        cout << left << setw(8) << daftarBarang[i].getKode()
             << setw(25) << daftarBarang[i].getNama()
             << "Rp" << setw(10) << daftarBarang[i].getHarga()
             << setw(8) << daftarBarang[i].getStok() << endl;
    }
    cout << "=========================================================\n";
}

void menuPembeli() {
    if (jumlahBarang == 0) {
        cout << "Maaf, toko sedang kosong.\n";
        return;
    }

    string itemKode[50];
    string itemNama[50];
    long long itemHarga[50];
    int itemJumlah[50];
    int itemCounter = 0;

    char lanjut;
    long long totalHarga = 0;

    do {
        tampilkanBarang();
        string k;
        int qty;
        cout << "Masukkan Kode Barang yang ingin dibeli: "; cin >> k;
        
        int idx = -1;
        for (int i = 0; i < jumlahBarang; i++) {
            if (daftarBarang[i].getKode() == k) {
                idx = i;
                break;
            }
        }

        if (idx != -1) {
            if (daftarBarang[idx].getStok() == 0) {
                cout << ">> Maaf, stok barang ini habis!\n";
            } else {
                cout << "Masukkan Jumlah Beli: "; cin >> qty;
                if (qty > daftarBarang[idx].getStok()) {
                    cout << ">> Jumlah melebihi stok yang tersedia (Sisa stok: " << daftarBarang[idx].getStok() << ")\n";
                } else {
                    itemKode[itemCounter] = daftarBarang[idx].getKode();
                    itemNama[itemCounter] = daftarBarang[idx].getNama();
                    itemHarga[itemCounter] = daftarBarang[idx].getHarga();
                    itemJumlah[itemCounter] = qty;
                    itemCounter++;

                    daftarBarang[idx].setStok(daftarBarang[idx].getStok() - qty);
                    totalHarga += (daftarBarang[idx].getHarga() * qty);
                    cout << ">> Berhasil dimasukkan ke keranjang.\n";
                }
            }
        } else {
            cout << ">> Kode barang salah/tidak ditemukan!\n";
        }

        cout << "Apakah ingin membeli barang lain? (y/n): "; cin >> lanjut;
    } while (lanjut == 'y' || lanjut == 'Y');

    if (itemCounter == 0) return; 

    long long diskon = 0;
    if (totalHarga > 500000) {
        diskon = totalHarga * 0.10; 
    }
    long long totalBayar = totalHarga - diskon;

    cout << "\n============================================\n";
    cout << "             FAKHRI ELEKTRONIK              \n";
    cout << "============================================\n";
    for(int i = 0; i < itemCounter; i++) {
        cout << itemNama[i] << "\n";
        cout << itemJumlah[i] << " x Rp" << itemHarga[i] << " = Rp" << (itemJumlah[i]*itemHarga[i]) << "\n";
    }
    cout << "--------------------------------------------\n";
    cout << "Total Kotor  : Rp" << totalHarga << endl;
    cout << "Diskon (10%) : Rp" << diskon << endl;
    cout << "Total Bayar  : Rp" << totalBayar << endl;
    cout << "============================================\n";
    cout << ">> Struk Pembelian Berhasil Dicetak ke File .txt!\n";

    ofstream fileStruk;
    string namaFile = "struk_transaksi_" + to_string(jumlahTransaksi + 1) + ".txt";
    fileStruk.open(namaFile.c_str());
    
    fileStruk << "============================================\n";
    fileStruk << "             FAKHRI ELEKTRONIK              \n";
    fileStruk << "============================================\n";
    for(int i = 0; i < itemCounter; i++) {
        fileStruk << itemNama[i] << "\n";
        fileStruk << itemJumlah[i] << " x Rp" << itemHarga[i] << " = Rp" << (itemJumlah[i]*itemHarga[i]) << "\n";
    }
    fileStruk << "--------------------------------------------\n";
    fileStruk << "Total Kotor  : Rp" << totalHarga << "\n";
    fileStruk << "Diskon (10%) : Rp" << diskon << "\n";
    fileStruk << "Total Bayar  : Rp" << totalBayar << "\n";
    fileStruk << "============================================\n";
    fileStruk << "   Terima Kasih Telah Berbelanja di Toko Kami\n";
    fileStruk.close();

    jumlahTransaksi++;
}

int main() {
    inisialisasiBarang(); 
    int pilihan;

    do {
        cout << "\n====================================\n";
        cout << "      SISTEM FAKHRI ELEKTRONIK      \n";
        cout << "====================================\n";
        cout << "1. Menu Utama Admin\n";
        cout << "2. Menu Transaksi Pembeli\n";
        cout << "3. Keluar Aplikasi\n";
        cout << "====================================\n";
        cout << "Pilih Menu (1-3): "; cin >> pilihan;

        if (pilihan == 1) {
            string user, pass;
            cout << "\n--- LOGIN ADMIN ---\n";
            cout << "Username: "; cin >> user;
            cout << "Password: "; cin >> pass;

            if (user == "admin" && pass == "admin123") {
                int pilAdmin;
                do {
                    cout << "\n--- DASHBOARD ADMIN ---\n";
                    cout << "1. Tambah Data Barang\n";
                    cout << "2. Hapus Data Barang\n";
                    cout << "3. Tampilkan Semua Barang & Stok\n";
                    cout << "4. Lihat Jumlah Transaksi Berjalan\n";
                    cout << "5. Logout dan Kembali\n";
                    cout << "Pilihan Admin (1-5): "; cin >> pilAdmin;

                    switch(pilAdmin) {
                        case 1: tambahBarang(); break; 
                        case 2: hapusBarang(); break; 
                        case 3: tampilkanBarang(); break;
                        case 4: 
                            cout << "\n>> Jumlah total transaksi sukses saat ini: " << jumlahTransaksi << " transaksi.\n";
                            break;
                        case 5: cout << ">> Logout berhasil.\n"; break;
                        default: cout << "Pilihan tidak valid.\n";
                    }
                } while (pilAdmin != 5);
            } else {
                cout << ">> Login Gagal! Username atau Password Salah.\n";
            }
        } 
        else if (pilihan == 2) {
            menuPembeli();
        } 
        else if (pilihan == 3) {
            cout << "\nTerima kasih telah menggunakan sistem FAKHRI ELEKTRONIK.\n";
        } 
        else {
            cout << "Pilihan menu tidak tersedia.\n";
        }
    } while (pilihan != 3);

    return 0;
}
