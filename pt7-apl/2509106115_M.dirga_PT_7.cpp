#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

struct MataUang {
    string negara;
    string namaMataUang;
    string kodeMataUang;
    int tahunRilis;
};

// ================= CRUD =================
void tambahData(vector<MataUang>& data, MataUang& input) {
    data.push_back(input);
}

void tampilkanData(vector<MataUang>& data) {
    if (data.empty()) {
        cout << "\nData kosong!\n";
        return;
    }

    cout << "\n=== DATA MATA UANG ===\n";
    for (int i = 0; i < data.size(); i++) {
        cout << i + 1 << ". "
             << data[i].negara << " | "
             << data[i].namaMataUang << " | "
             << data[i].kodeMataUang << " | "
             << data[i].tahunRilis << endl;
    }
}

void updateData(vector<MataUang>& data, int index, MataUang& input) {
    if (index >= 0 && index < data.size()) {
        data[index] = input;
        cout << "Data berhasil diupdate!\n";
    } else {
        cout << "Index tidak valid!\n";
    }
}

void hapusData(vector<MataUang>& data, int index) {
    if (index >= 0 && index < data.size()) {
        data.erase(data.begin() + index);
        cout << "Data berhasil dihapus!\n";
    } else {
        cout << "Index tidak valid!\n";
    }
}

// ================= SORT =================
void sortNamaAsc(vector<MataUang>& data) {
    for (int i = 0; i < data.size() - 1; i++) {
        for (int j = 0; j < data.size() - i - 1; j++) {
            if (data[j].namaMataUang > data[j + 1].namaMataUang) {
                swap(data[j], data[j + 1]);
            }
        }
    }
    cout << "Sorting Nama ASC selesai!\n";
}

// ================= SEARCH =================
void sequentialSearchTahun(vector<MataUang>& data, int tahun) {
    bool ditemukan = false;

    for (int i = 0; i < data.size(); i++) {
        if (data[i].tahunRilis == tahun) {
            cout << data[i].negara << " | " << data[i].namaMataUang << endl;
            ditemukan = true;
        }
    }

    if (!ditemukan) cout << "Tidak ditemukan!\n";
}

// ================= MAIN =================
int main() {
    vector<MataUang> data;
    int pilihan;

    do {
        cout << "\n=== MENU ===\n";
        cout << "1. Tambah\n2. Lihat\n3. Update\n4. Hapus\n5. Sort Nama\n6. Cari Tahun\n7. Keluar\n";
        cout << "Pilih: ";

        try {
            cin >> pilihan;
            if (cin.fail()) throw invalid_argument("Input harus angka!");

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (pilihan == 1) {
                MataUang m;
                cout << "Negara: "; getline(cin, m.negara);
                cout << "Nama: "; getline(cin, m.namaMataUang);
                cout << "Kode: "; getline(cin, m.kodeMataUang);

                cout << "Tahun: ";
                cin >> m.tahunRilis;
                if (cin.fail()) throw invalid_argument("Tahun harus angka!");

                tambahData(data, m);
            }

            else if (pilihan == 2) tampilkanData(data);

            else if (pilihan == 3) {
                int i;
                cout << "Index: ";
                cin >> i;
                if (cin.fail()) throw invalid_argument("Harus angka!");

                MataUang m;
                cin.ignore();
                cout << "Negara baru: "; getline(cin, m.negara);
                cout << "Nama baru: "; getline(cin, m.namaMataUang);
                cout << "Kode baru: "; getline(cin, m.kodeMataUang);
                cout << "Tahun: "; cin >> m.tahunRilis;

                updateData(data, i - 1, m);
            }

            else if (pilihan == 4) {
                int i;
                cout << "Index: ";
                cin >> i;
                hapusData(data, i - 1);
            }

            else if (pilihan == 5) sortNamaAsc(data);

            else if (pilihan == 6) {
                int t;
                cout << "Cari tahun: ";
                cin >> t;
                sequentialSearchTahun(data, t);
            }

        } catch (exception &e) {
            cout << "Error: " << e.what() << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

    } while (pilihan != 7);

    cout << "Program selesai.\n";
    return 0;
}