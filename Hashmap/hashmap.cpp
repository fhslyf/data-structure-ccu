#include <iostream>
#include <string>

using namespace std;

//ukuran array
const int ukuran = 5;

//struktur node linked list
struct Node {
    string key;
    int value;
    Node* next; //variabel yg menyambungkan tiap data
};

//array pointer sebagai wadah hashmap
Node* table[ukuran] = {nullptr};

int hashFunction(string key) {
    int sum = 0;
    //mengambil nilai ASCII tiap karakter, menjumlahkan nilainya, lalu mencari sisa bagi nya (0-4)
    //nilai hasil bagi akan menjadi index dan menentukan data diletakkan di index mana
    for (char c : key) {
        sum += c;
    }
    return sum % ukuran;
}

void insertData(string key, int value) {
    int index = hashFunction(key);
    Node* temp = table[index];

    //kalau key = sama, timpa value nya
    while (temp != nullptr) {
        if (temp->key == key) {
            temp->value = value;
            return;
        }
        temp = temp->next;
    }
    
    //kalau belum ada key yang sama, tambahkan node baru
    Node* newNode = new Node{key, value, table[index]};
    table[index] = newNode;
}

int getData(string key) {
    int index = hashFunction(key);
    Node* temp = table[index];

    //mencari & mengembalikan value berdasarkan key
    while (temp != nullptr) {
        if (temp->key == key) {
            return temp->value;
        }
        temp = temp->next;
    }
    
    //penanda kalau key tidak ditemukan
    return -1;
}

int main() {
    int jumlah, value;
    string key, cari;

    cout << "Masukkan jumlah data: ";
    cin >> jumlah;

    for (int i = 0; i < jumlah; i++) {
        cout << "Data ke-" << i + 1 << " - Masukkan key: ";
        cin >> key;
        cout << "Data ke-" << i + 1 << " - Masukkan value: ";
        cin >> value;

        insertData(key, value);
    }

    cout << "\nMasukkan key yang ingin dicari: ";
    cin >> cari;

    int hasil = getData(cari);
    if (hasil != -1) {
        cout << "Value untuk '" << cari << "' adalah: " << hasil << endl;
    } else {
        cout << "Key '" << cari << "' tidak ditemukan." << endl;
    }

    return 0;
}
