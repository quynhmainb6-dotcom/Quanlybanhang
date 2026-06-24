#ifndef DATA_TYPES_H
#define DATA_TYPES_H

#include <string>
#include <vector>

using namespace std;

// ===================== STRUCTS =====================

struct Product {
    int id;
    string name;
    double price;
    bool active; // true = con ban, false = da loai bo
};

struct Customer {
    int id;
    string name;       // luu chu thuong
    string phone;
    double totalSpent;
};

struct InvoiceItem {
    int productId;
    int quantity;
};

struct Date {
    int day, month, year;
};

struct Invoice {
    int id;
    int customerId;
    Date date;
    vector<InvoiceItem> items;
    double discount;   // phan tram chiet khau
    double totalAmount; // tong tien sau chiet khau va VAT
};

// ===================== SIMPLE MAP (ten -> vector<int> chi so) =====================

struct MapEntry {
    string key;
    vector<int> indices;
};

struct SimpleMap {
    vector<MapEntry> entries;

    // Tim index cua key, tra ve -1 neu khong tim thay
    int findKey(const string& key) const {
        for (int i = 0; i < (int)entries.size(); i++) {
            if (entries[i].key == key) return i;
        }
        return -1;
    }

    void addIndex(const string& key, int idx) {
        int pos = findKey(key);
        if (pos == -1) {
            MapEntry e;
            e.key = key;
            e.indices.push_back(idx);
            entries.push_back(e);
        } else {
            entries[pos].indices.push_back(idx);
        }
    }

    void removeIndex(const string& key, int idx) {
        int pos = findKey(key);
        if (pos == -1) return;
        vector<int>& v = entries[pos].indices;
        for (int i = 0; i < (int)v.size(); i++) {
            if (v[i] == idx) {
                v.erase(v.begin() + i);
                break;
            }
        }
        if (entries[pos].indices.empty()) {
            entries.erase(entries.begin() + pos);
        }
    }

    // Lay vector chi so theo key, tra ve nullptr neu khong co
    const vector<int>* getIndices(const string& key) const {
        int pos = findKey(key);
        if (pos == -1) return nullptr;
        return &entries[pos].indices;
    }
};

#endif
