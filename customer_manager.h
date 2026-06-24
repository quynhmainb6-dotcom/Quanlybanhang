#ifndef CUSTOMER_MANAGER_H
#define CUSTOMER_MANAGER_H

#include <iostream>
#include "data_types.h"
#include "utils.h"

using namespace std;

// ===================== TIM KIEM KHACH HANG =====================

int findCustomerById(const vector<Customer>& customers, int id) {
    for (int i = 0; i < (int)customers.size(); i++)
        if (customers[i].id == id) return i;
    return -1;
}

// Tra ve danh sach index tu nameMap
vector<int> searchCustomerByName(const SimpleMap& nameMap, const string& name) {
    string key = toLower(name);
    const vector<int>* res = nameMap.getIndices(key);
    if (!res) return {};
    return *res;
}

// ===================== HIEN THI =====================

void printCustomerHeader() {
    cout << "  " << padRight("ID",  5)
         << padRight("Ten khach hang", 25)
         << padRight("So dien thoai", 15)
         << padLeft("Tong mua", 18) << "\n";
    cout << "  " << string(65, '-') << "\n";
}

void printCustomerRow(const Customer& c) {
    cout << "  " << padRight(to_string(c.id), 5)
         << padRight(c.name, 25)
         << padRight(c.phone, 15)
         << padLeft(formatMoney(c.totalSpent), 18) << "\n";
}

// Buoc 1 chung: nhap ten, hien thi danh sach, tra ve index cuoi cung
// Neu tim duoc 1 khach -> tu dong chon. Neu nhieu -> hoi them ID.
// Tra ve -1 neu huy / khong tim thay
int selectCustomerByName(const vector<Customer>& customers, const SimpleMap& nameMap) {
    cout << "  Nhap ten khach hang: ";
    string name = getLine();
    if (name.empty()) { cout << "  [!] Ten khong duoc de trong!\n"; return -1; }

    vector<int> res = searchCustomerByName(nameMap, name);
    if (res.empty()) {
        cout << "  [!] Khong tim thay khach hang ten '" << name << "'!\n";
        return -1;
    }

    cout << "\n  Danh sach khach hang phu hop:\n";
    printCustomerHeader();
    for (int i : res) printCustomerRow(customers[i]);

    if ((int)res.size() == 1) {
        cout << "  -> Tu dong chon: [" << customers[res[0]].id << "] " << customers[res[0]].name << "\n";
        return res[0];
    }

    int id = readInt("\n  Nhap ID khach hang: ");
    int idx = findCustomerById(customers, id);
    if (idx == -1) { cout << "  [!] ID khong ton tai!\n"; return -1; }
    // Kiem tra id co trong res khong
    for (int i : res) if (i == idx) return idx;
    cout << "  [!] ID khong phu hop voi ten da nhap!\n";
    return -1;
}

// ===================== THEM KHACH HANG =====================

void addCustomer(vector<Customer>& customers, SimpleMap& nameMap, int& nextId) {
    printTitle("THEM KHACH HANG");
    Customer c;
    c.id = nextId++;
    c.totalSpent = 0;

    cout << "  Ten khach hang: ";
    c.name = toLower(getLine());
    if (c.name.empty()) { cout << "  [!] Ten khong duoc de trong!\n"; nextId--; return; }

    cout << "  So dien thoai: ";
    c.phone = getLine();

    int idx = (int)customers.size();
    customers.push_back(c);
    nameMap.addIndex(c.name, idx);

    cout << "\n  [OK] Da them khach hang: [" << c.id << "] " << c.name
         << " - " << c.phone << "\n";
}

// ===================== SUA KHACH HANG =====================

void editCustomer(vector<Customer>& customers, SimpleMap& nameMap) {
    printTitle("SUA KHACH HANG");
    int idx = selectCustomerByName(customers, nameMap);
    if (idx == -1) return;

    Customer& c = customers[idx];
    cout << "\n  Khach hang hien tai:\n";
    printCustomerHeader();
    printCustomerRow(c);
    cout << "\n";

    string oldName = c.name;

    cout << "  Ten moi (Enter giu nguyen): ";
    string newName = getLine();
    if (!newName.empty()) {
        string newNameLower = toLower(newName);
        if (newNameLower != oldName) {
            nameMap.removeIndex(oldName, idx);
            c.name = newNameLower;
            nameMap.addIndex(c.name, idx);
        }
    }

    cout << "  SDT moi (Enter giu nguyen): ";
    string newPhone = getLine();
    if (!newPhone.empty()) c.phone = newPhone;

    cout << "\n  [OK] Da cap nhat khach hang!\n";
}

// ===================== XOA KHACH HANG =====================

void deleteCustomer(vector<Customer>& customers, SimpleMap& nameMap) {
    printTitle("XOA KHACH HANG");
    int idx = selectCustomerByName(customers, nameMap);
    if (idx == -1) return;

    Customer& c = customers[idx];
    cout << "\n  Se xoa: [" << c.id << "] " << c.name << " - " << c.phone << "\n";
    cout << "  Xac nhan xoa? (y/n): ";
    string yn = getLine();
    if (yn != "y" && yn != "Y") { cout << "  Huy xoa.\n"; return; }

    nameMap.removeIndex(c.name, idx);
    customers.erase(customers.begin() + idx);

    // Cap nhat lai cac chi so trong nameMap (vi vector bi dich chuyen)
    // Xay dung lai toan bo nameMap
    nameMap.entries.clear();
    for (int i = 0; i < (int)customers.size(); i++) {
        nameMap.addIndex(customers[i].name, i);
    }

    cout << "  [OK] Da xoa khach hang!\n";
}

// ===================== TIM KIEM KHACH HANG =====================

void searchCustomer(const vector<Customer>& customers, const SimpleMap& nameMap) {
    printTitle("TIM KIEM KHACH HANG");
    cout << "  Nhap ten khach hang: ";
    string name = getLine();

    vector<int> res = searchCustomerByName(nameMap, name);
    if (res.empty()) {
        cout << "  [!] Khong tim thay khach hang!\n";
        return;
    }
    cout << "\n  Tim thay " << res.size() << " khach hang:\n";
    printCustomerHeader();
    for (int i : res) printCustomerRow(customers[i]);
}

// ===================== MENU QUAN LY KHACH HANG =====================

void menuCustomers(vector<Customer>& customers, SimpleMap& nameMap, int& nextCustomerId) {
    while (true) {
        printTitle("QUAN LY KHACH HANG");
        cout << "  1. Xem tat ca khach hang\n";
        cout << "  2. Them khach hang\n";
        cout << "  3. Sua khach hang\n";
        cout << "  4. Xoa khach hang\n";
        cout << "  5. Tim kiem khach hang\n";
        cout << "  0. Quay lai\n";
        printSeparator('-');
        int ch = readInt("  Chon: ");

        if (ch == 0) break;
        else if (ch == 1) {
            printTitle("DANH SACH KHACH HANG");
            if (customers.empty()) cout << "  (Chua co khach hang nao)\n";
            else {
                printCustomerHeader();
                for (const Customer& c : customers) printCustomerRow(c);
            }
        }
        else if (ch == 2) addCustomer(customers, nameMap, nextCustomerId);
        else if (ch == 3) editCustomer(customers, nameMap);
        else if (ch == 4) deleteCustomer(customers, nameMap);
        else if (ch == 5) searchCustomer(customers, nameMap);
        else cout << "  [!] Lua chon khong hop le!\n";

        cout << "\n  [Enter de tiep tuc...]";
        getLine();
    }
}

#endif
