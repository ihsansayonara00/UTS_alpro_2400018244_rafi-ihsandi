#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

struct Buku {
    string isbn;
    string judul;
    string penulis;
    int stok;
};

void tampilkanMenu() {
    cout << "\n===================================\n";
    cout << "     SISTEM PERPUSTAKAAN DIGILIB   \n";
    cout << "===================================\n";
    cout << "1. Tambah Buku Baru\n";
    cout << "2. Tampilkan Semua Buku\n";
    cout << "3. Cari Buku (Judul/ISBN)\n";
    cout << "4. Update Stok Buku\n";
    cout << "5. Keluar\n";
    cout << "-----------------------------------\n";
    cout << "Pilih menu (1-5): ";
}

// Fungsi pembantu untuk membersihkan sisa buffer input
void bersihkanBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    vector<Buku> daftarBuku;
    int pilihan = 0;

    while (pilihan != 5) {
        tampilkanMenu();
        
        if (!(cin >> pilihan)) {
            cout << "\n[Error] Input harus berupa angka! Silakan coba lagi.\n";
            bersihkanBuffer();
            continue;
        }
        
        // Membersihkan buffer setelah input angka menu agar tidak mengganggu getline()
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {
            case 1: {
                Buku bukuBaru;
                cout << "\n--- Tambah Buku Baru ---\n";
                cout << "Masukkan ISBN       : ";
                getline(cin, bukuBaru.isbn);
                cout << "Masukkan Judul Buku : ";
                getline(cin, bukuBaru.judul);
                cout << "Masukkan Nama Penulis: ";
                getline(cin, bukuBaru.penulis);
                
                cout << "Masukkan Jumlah Stok: ";
                while (!(cin >> bukuBaru.stok) || bukuBaru.stok < 0) {
                    cout << "[Error] Stok tidak valid! Masukkan angka positif: ";
                    bersihkanBuffer();
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                daftarBuku.push_back(bukuBaru);
                cout << ">> Buku \"" << bukuBaru.judul << "\" berhasil ditambahkan!\n";
                break;
            }
            case 2: {
                cout << "\n--- Daftar Semua Buku ---\n";
                if (daftarBuku.empty()) {
                    cout << "[Peringatan] Belum ada data buku di perpustakaan.\n";
                } else {
                    for (size_t i = 0; i < daftarBuku.size(); i++) {
                        cout << "No. " << i + 1 << "\n";
                        cout << "ISBN    : " << daftarBuku[i].isbn << "\n";
                        cout << "Judul   : " << daftarBuku[i].judul << "\n";
                        cout << "Penulis : " << daftarBuku[i].penulis << "\n";
                        cout << "Stok    : " << daftarBuku[i].stok << " eksampler\n";
                        cout << "-----------------------------------\n";
                    }
                }
                break;
            }
            case 3: {
                cout << "\n--- Cari Buku ---\n";
                if (daftarBuku.empty()) {
                    cout << "[Peringatan] Perpustakaan masih kosong.\n";
                    break;
                }
                
                string kataKunci;
                cout << "Masukkan Judul atau ISBN yang dicari: ";
                getline(cin, kataKunci);
                
                bool ketemu = false;
                for (const auto& buku : daftarBuku) {
                    if (buku.judul == kataKunci || buku.isbn == kataKunci) {
                        cout << "\n[Buku Ditemukan!]\n";
                        cout << "ISBN    : " << buku.isbn << "\n";
                        cout << "Judul   : " << buku.judul << "\n";
                        cout << "Penulis : " << buku.penulis << "\n";
                        cout << "Stok    : " << buku.stok << "\n";
                        ketemu = true;
                    }
                }
                if (!ketemu) {
                    cout << ">> Buku dengan kata kunci '" << kataKunci << "' tidak ditemukan.\n";
                }
                break;
            }
            case 4: {
                cout << "\n--- Update Stok Buku ---\n";
                if (daftarBuku.empty()) {
                    cout << "[Peringatan] Belum ada data buku untuk di-update.\n";
                    break;
                }
                
                string targetIsbn;
                cout << "Masukkan ISBN buku yang akan di-update: ";
                getline(cin, targetIsbn);
                
                bool ketemu = false;
                for (auto& buku : daftarBuku) {
                    if (buku.isbn == targetIsbn) {
                        cout << "Buku ditemukan: " << buku.judul << "\n";
                        cout << "Masukkan jumlah stok baru: ";
                        while (!(cin >> buku.stok) || buku.stok < 0) {
                            cout << "[Error] Stok tidak valid! Masukkan angka positif: ";
                            bersihkanBuffer();
                        }
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << ">> Stok berhasil diperbarui!\n";
                        ketemu = true;
                        break;
                    }
                }
                if (!ketemu) {
                    cout << ">> ISBN '" << targetIsbn << "' tidak terdaftar.\n";
                }
                break;
            }
            case 5:
                cout << "\nKeluar dari sistem. Terima kasih Ibu Tisa, selamat beristirahat!\n";
                break;
            default:
                cout << "[Peringatan] Pilihan tidak tersedia. Silakan pilih menu 1 sampai 5.\n";
        }
    }

    return 0;
}