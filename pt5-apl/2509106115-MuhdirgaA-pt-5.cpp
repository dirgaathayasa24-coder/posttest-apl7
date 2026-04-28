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

//  FUNCTION POINTER
void tambahData(vector<MataUang>* data, MataUang* input) {
    data->push_back(*input);
}

void tampilkanData(vector<MataUang>* data) {
    if (data->empty()) {
        cout << "\nData kosong!\n";
        return;
    }

    cout << "\n=== DATA MATA UANG ===\n";
    for (int i = 0; i < data->size(); i++) {
        cout << i + 1 << ". "
             << (*data)[i].negara << " | "
             << (*data)[i].namaMataUang << " | "
             << (*data)[i].kodeMataUang << " | "
             << (*data)[i].tahunRilis << endl;
    }
}

void updateData(vector<MataUang>* data, int index, MataUang* input) {
    if (index >= 0 && index < data->size()) {
        (*data)[index] = *input;
        cout << "Data berhasil diupdate!\n";
    } else {
        cout << "Index tidak valid!\n";
    }
}

void hapusData(vector<MataUang>* data, int index) {
    if (index >= 0 && index < data->size()) {
        data->erase(data->begin() + index);
        cout << "Data berhasil dihapus!\n";
    } else {
        cout << "Index tidak valid!\n";
    }
}

//  SORTING 

// 1. Sorting huruf ASCENDING (namaMataUang)
void sortNamaAsc(vector<MataUang>* data) {
    for (int i = 0; i < data->size() - 1; i++) {
        for (int j = 0; j < data->size() - i - 1; j++) {
            if ((*data)[j].namaMataUang > (*data)[j + 1].namaMataUang) {
                swap((*data)[j], (*data)[j + 1]);
            }
        }
    }
    cout << "Data berhasil diurutkan (Nama ASCENDING)\n";
}

// 2. Sorting angka DESCENDING (tahunRilis)
void sortTahunDesc(vector<MataUang>* data) {
    for (int i = 0; i < data->size() - 1; i++) {
        for (int j = 0; j < data->size() - i - 1; j++) {
            if ((*data)[j].tahunRilis < (*data)[j + 1].tahunRilis) {
                swap((*data)[j], (*data)[j + 1]);
            }
        }
    }
    cout << "Data berhasil diurutkan (Tahun DESCENDING)\n";
}

// 3. Sorting bebas (negara ASCENDING)
void sortNegaraAsc(vector<MataUang>* data) {
    for (int i = 0; i < data->size() - 1; i++) {
        for (int j = 0; j < data->size() - i - 1; j++) {
            if ((*data)[j].negara > (*data)[j + 1].negara) {
                swap((*data)[j], (*data)[j + 1]);
            }
        }
    }
    cout << "Data berhasil diurutkan (Negara ASCENDING)\n";
}

//  MAIN 
int main() {
    vector<MataUang> data;
    int pilihan;

    do {
        cout << "\n=== MENU ===\n";
        cout << "1. Tambah Data\n";
        cout << "2. Lihat Data\n";
        cout << "3. Update Data\n";
        cout << "4. Hapus Data\n";
        cout << "5. Sorting Nama (ASC)\n";
        cout << "6. Sorting Tahun (DESC)\n";
        cout << "7. Sorting Negara (ASC)\n";
        cout << "8. Keluar\n";
        cout << "Pilih: ";

        cin >> pilihan;

        // VALIDASI INPUT
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus angka!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (pilihan == 1) {
            MataUang mu;
            MataUang* ptr = &mu;

            cout << "Negara: ";
            getline(cin, ptr->negara);

            cout << "Mata Uang: ";
            getline(cin, ptr->namaMataUang);

            cout << "Kode: ";
            getline(cin, ptr->kodeMataUang);

            cout << "Tahun: ";
            cin >> ptr->tahunRilis;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            tambahData(&data, ptr);
        }

        else if (pilihan == 2) {
            tampilkanData(&data);
        }

        else if (pilihan == 3) {
            if (data.empty()) {
                cout << "Data masih kosong!\n";
                continue;
            }

            int index;
            tampilkanData(&data);

            cout << "Pilih nomor data: ";
            cin >> index;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Input harus angka!\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            MataUang mu;
            MataUang* ptr = &mu;

            cout << "Negara baru: ";
            getline(cin, ptr->negara);

            cout << "Mata Uang baru: ";
            getline(cin, ptr->namaMataUang);

            cout << "Kode baru: ";
            getline(cin, ptr->kodeMataUang);

            cout << "Tahun baru: ";
            cin >> ptr->tahunRilis;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            updateData(&data, index - 1, ptr);
        }

        else if (pilihan == 4) {
            if (data.empty()) {
                cout << "Data masih kosong!\n";
                continue;
            }

            int index;
            tampilkanData(&data);

            cout << "Pilih nomor data: ";
            cin >> index;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Input harus angka!\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            hapusData(&data, index - 1);
        }

        else if (pilihan == 5) {
            sortNamaAsc(&data);
        }

        else if (pilihan == 6) {
            sortTahunDesc(&data);
        }

        else if (pilihan == 7) {
            sortNegaraAsc(&data);
        }

    } while (pilihan != 8);

    return 0;
}