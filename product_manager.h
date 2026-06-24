#ifndef PRODUCT_MANAGER_H
#define PRODUCT_MANAGER_H

#include <iostream>
#include <iomanip>
#include "data_types.h"
#include "utils.h"

using namespace std;

// ===================== TIM KIEM SAN PHAM =====================

// Tim theo id, tra ve index trong vector (-1 neu khong co)
int findProductById(const vector<Product>& products, int id) {
    for (int i = 0; i < (int)products.size(); i++)
        if (products[i].id == id) return i;
    return -1;
}

// Tim theo ten (chua chuoi), tra ve cac index
vector<int> searchProductByName(const vector<Product>& products, const string& keyword) {
    string kw = toLower(keyword);
    vector<int> res;
    for (int i = 0; i < (int)products.size(); i++) {
        if (toLower(products[i].name).find(kw) != string::npos)
            res.push_back(i);
    }
    return res;
}

// ===================== HIEN THI =====================

void printProductHeader() {
    cout << "  " << padRight("ID",   5)
         << padRight("Ten san pham", 30)
         << padLeft("Gia",       15)
         << "  " << "Trang thai\n";
    cout << "  " << string(65, '-') << "\n";
}

void printProductRow(const Product& p) {
    cout << "  " << padRight(to_string(p.id), 5)
         << padRight(p.name, 30)
         << padLeft(formatMoney(p.price), 15)
         << "  " << (p.active ? "Con ban" : "Ngung ban") << "\n";
}

void printAllProducts(const vector<Product>& products) {
    printProductHeader();
    for (const Product& p : products)
        printProductRow(p);
}

// ===================== THEM SAN PHAM =====================

void addProduct(vector<Product>& products, int& nextId) {
    printTitle("THEM SAN PHAM");
    Product p;
    p.id = nextId++;
    p.active = true;

    cout << "  Ten san pham: ";
    p.name = getLine();
    if (p.name.empty()) { cout << "  [!] Ten khong duoc de trong!\n"; nextId--; return; }

    p.price = readDouble("  Gia thanh (VND): ");
    if (p.price < 0) { cout << "  [!] Gia khong hop le!\n"; nextId--; return; }

    products.push_back(p);
    cout << "\n  [OK] Da them san pham: [" << p.id << "] " << p.name
         << " - " << formatMoney(p.price) << "\n";
}

// ===================== SUA SAN PHAM =====================

void editProduct(vector<Product>& products) {
    printTitle("SUA SAN PHAM");
    cout << "  Nhap tu khoa tim kiem (ten hoac ID): ";
    string kw = getLine();

    // Thu parse ID
    bool isId = true;
    for (char c : kw) if (!isdigit(c)) { isId = false; break; }

    int idx = -1;
    if (isId && !kw.empty()) {
        idx = findProductById(products, stoi(kw));
    }
    if (idx == -1) {
        vector<int> res = searchProductByName(products, kw);
        if (res.empty()) { cout << "  [!] Khong tim thay san pham!\n"; return; }
        if (res.size() == 1) {
            idx = res[0];
        } else {
            cout << "\n  Cac san pham phu hop:\n";
            printProductHeader();
            for (int i : res) printProductRow(products[i]);
            int id = readInt("\n  Nhap ID san pham can sua: ");
            idx = findProductById(products, id);
            if (idx == -1) { cout << "  [!] ID khong ton tai!\n"; return; }
        }
    }

    Product& p = products[idx];
    cout << "\n  San pham hien tai: [" << p.id << "] " << p.name
         << " - " << formatMoney(p.price) << " (" << (p.active ? "Con ban" : "Ngung ban") << ")\n\n";

    cout << "  Ten moi (Enter de giu nguyen): ";
    string newName = getLine();
    if (!newName.empty()) p.name = newName;

    cout << "  Gia moi (0 de giu nguyen): ";
    double newPrice = readDouble("");
    if (newPrice > 0) p.price = newPrice;

    cout << "  Trang thai: 1=Con ban, 0=Ngung ban, Enter=Giu nguyen: ";
    string st = getLine();
    if (st == "1") p.active = true;
    else if (st == "0") p.active = false;

    cout << "\n  [OK] Da cap nhat san pham!\n";
}

// ===================== XOA SAN PHAM (doi trang thai) =====================

void deleteProduct(vector<Product>& products) {
    printTitle("XOA / NGUNG BAN SAN PHAM");
    cout << "  Nhap ID san pham can ngung ban: ";
    string kw = getLine();

    vector<int> res = searchProductByName(products, kw);
    int idx = -1;

    // Thu tim theo id truoc
    bool isId = true;
    for (char c : kw) if (!isdigit(c)) { isId = false; break; }
    if (isId && !kw.empty()) idx = findProductById(products, stoi(kw));

    if (idx == -1) {
        if (res.empty()) { cout << "  [!] Khong tim thay san pham!\n"; return; }
        if ((int)res.size() == 1) {
            idx = res[0];
        } else {
            printProductHeader();
            for (int i : res) printProductRow(products[i]);
            int id = readInt("\n  Nhap ID can ngung ban: ");
            idx = findProductById(products, id);
            if (idx == -1) { cout << "  [!] Khong tim thay!\n"; return; }
        }
    }

    Product& p = products[idx];
    cout << "\n  San pham: [" << p.id << "] " << p.name << "\n";
    cout << "  1. Ngung ban (an)   2. Xoa han   0. Huy\n";
    int ch = readInt("  Chon: ");
    if (ch == 1) {
        p.active = false;
        cout << "  [OK] Da ngung ban san pham!\n";
    } else if (ch == 2) {
        products.erase(products.begin() + idx);
        cout << "  [OK] Da xoa san pham!\n";
    }
}

// ===================== TIM KIEM SAN PHAM =====================

void searchProduct(const vector<Product>& products) {
    printTitle("TIM KIEM SAN PHAM");
    cout << "  Nhap tu khoa (ten hoac ID): ";
    string kw = getLine();

    bool isId = true;
    for (char c : kw) if (!isdigit(c)) { isId = false; break; }

    if (isId && !kw.empty()) {
        int idx = findProductById(products, stoi(kw));
        if (idx == -1) { cout << "  [!] Khong tim thay!\n"; return; }
        printProductHeader();
        printProductRow(products[idx]);
    } else {
        vector<int> res = searchProductByName(products, kw);
        if (res.empty()) { cout << "  [!] Khong tim thay san pham nao!\n"; return; }
        cout << "  Tim thay " << res.size() << " san pham:\n";
        printProductHeader();
        for (int i : res) printProductRow(products[i]);
    }
}

// ===================== MENU QUAN LY SAN PHAM =====================

void menuProducts(vector<Product>& products, int& nextProductId) {
    while (true) {
        printTitle("QUAN LY SAN PHAM");
        cout << "  1. Xem tat ca san pham\n";
        cout << "  2. Them san pham\n";
        cout << "  3. Sua san pham\n";
        cout << "  4. Ngung ban / Xoa san pham\n";
        cout << "  5. Tim kiem san pham\n";
        cout << "  0. Quay lai\n";
        printSeparator('-');
        int ch = readInt("  Chon: ");

        if (ch == 0) break;
        else if (ch == 1) {
            printTitle("DANH SACH SAN PHAM");
            if (products.empty()) cout << "  (Chua co san pham nao)\n";
            else printAllProducts(products);
        }
        else if (ch == 2) addProduct(products, nextProductId);
        else if (ch == 3) editProduct(products);
        else if (ch == 4) deleteProduct(products);
        else if (ch == 5) searchProduct(products);
        else cout << "  [!] Lua chon khong hop le!\n";

        cout << "\n  [Enter de tiep tuc...]";
        getLine();
    }
}

#endif
