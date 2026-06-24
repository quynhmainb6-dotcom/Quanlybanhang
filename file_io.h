#ifndef FILE_IO_H
#define FILE_IO_H

#include <fstream>
#include <sstream>
#include <iostream>
#include "data_types.h"
#include "utils.h"

using namespace std;

// ===================== LOAD PRODUCTS =====================
// Format file: "ten san pham" "gia thanh"
// hoac da luu: id|ten|gia|active

bool loadProducts(const string& filename, vector<Product>& products, int& nextProductId) {
    ifstream f(filename);
    if (!f.is_open()) return false;

    string line;
    while (getline(f, line)) {
        line = trim(line);
        if (line.empty()) continue;

        // Thu parse dang da luu: id|ten|gia|active
        if (line.find('|') != string::npos) {
            stringstream ss(line);
            string tok;
            Product p;
            try {
                getline(ss, tok, '|'); p.id    = stoi(trim(tok));
                getline(ss, tok, '|'); p.name  = trim(tok);
                getline(ss, tok, '|'); p.price = stod(trim(tok));
                getline(ss, tok, '|'); p.active = (stoi(trim(tok)) == 1);
                products.push_back(p);
                if (p.id >= nextProductId) nextProductId = p.id + 1;
            } catch (...) { continue; }
        } else {
            // Dang du lieu goc: "ten san pham" "gia thanh"
            // Tach theo dau " " o cuoi (gia la phan tu cuoi)
            // Hoac co the co dau " " trong ten nen tach theo gia tri cuoi
            // Format: <ten sp> <gia> (ten co the chua khoang trang)
            // Tim khoang trang cuoi cung -> phan sau la gia
            size_t lastSpace = line.rfind(' ');
            if (lastSpace == string::npos) continue;
            string namePart  = trim(line.substr(0, lastSpace));
            string pricePart = trim(line.substr(lastSpace + 1));
            // Bo dau/cuoi neu co dau ngoac kep
            if (!namePart.empty() && namePart[0] == '"') namePart = namePart.substr(1);
            if (!namePart.empty() && namePart.back() == '"') namePart.pop_back();
            if (!pricePart.empty() && pricePart[0] == '"') pricePart = pricePart.substr(1);
            if (!pricePart.empty() && pricePart.back() == '"') pricePart.pop_back();
            try {
                Product p;
                p.id     = nextProductId++;
                p.name   = trim(namePart);
                p.price  = stod(trim(pricePart));
                p.active = true;
                products.push_back(p);
            } catch (...) { continue; }
        }
    }
    f.close();
    return true;
}

void saveProducts(const string& filename, const vector<Product>& products) {
    ofstream f(filename);
    for (const Product& p : products) {
        f << p.id << "|" << p.name << "|" << (long long)p.price
          << "|" << (p.active ? 1 : 0) << "\n";
    }
    f.close();
}

// ===================== LOAD CUSTOMERS =====================
// Format goc: ten|sdt|totalSpent
// Da luu: id|ten|sdt|totalSpent

bool loadCustomers(const string& filename, vector<Customer>& customers,
                   SimpleMap& nameMap, int& nextCustomerId) {
    ifstream f(filename);
    if (!f.is_open()) return false;

    string line;
    while (getline(f, line)) {
        line = trim(line);
        if (line.empty()) continue;

        stringstream ss(line);
        string tok;
        vector<string> parts;
        while (getline(ss, tok, '|')) parts.push_back(trim(tok));

        Customer c;
        if (parts.size() == 4) {
            // Da luu: id|ten|sdt|totalSpent
            try {
                c.id         = stoi(parts[0]);
                c.name       = toLower(parts[1]);
                c.phone      = parts[2];
                c.totalSpent = stod(parts[3]);
            } catch (...) { continue; }
        } else if (parts.size() == 3) {
            // Goc: ten|sdt|totalSpent
            try {
                c.id         = nextCustomerId;
                c.name       = toLower(parts[0]);
                c.phone      = parts[1];
                c.totalSpent = stod(parts[2]);
            } catch (...) { continue; }
        } else { continue; }

        int idx = (int)customers.size();
        customers.push_back(c);
        nameMap.addIndex(c.name, idx);
        if (c.id >= nextCustomerId) nextCustomerId = c.id + 1;
    }
    f.close();
    return true;
}

void saveCustomers(const string& filename, const vector<Customer>& customers) {
    ofstream f(filename);
    for (const Customer& c : customers) {
        f << c.id << "|" << c.name << "|" << c.phone << "|"
          << fixed << (long long)c.totalSpent << "\n";
    }
    f.close();
}

// ===================== LOAD INVOICES =====================
// Format:
// id_kh ngay
// id_sp so_luong
// id_sp so_luong
// ...
// (dong trong)
// chiet_khau
// tong_tien
// (dong trong ngan hoa don)

bool loadInvoices(const string& filename, vector<Invoice>& invoices, int& nextInvoiceId) {
    ifstream f(filename);
    if (!f.is_open()) return false;

    string line;
    while (!f.eof()) {
        // Doc dong dau: id_kh ngay
        while (getline(f, line)) {
            line = trim(line);
            if (!line.empty()) break;
        }
        if (line.empty()) break;

        Invoice inv;
        // Thu parse "id|id_kh|dd/mm/yyyy" (da luu) hoac "id_kh dd/mm/yyyy" (goc)
        if (line.find('|') != string::npos) {
            stringstream ss(line);
            string tok;
            try {
                getline(ss, tok, '|'); inv.id         = stoi(trim(tok));
                getline(ss, tok, '|'); inv.customerId = stoi(trim(tok));
                string dateStr; getline(ss, tok, '|'); dateStr = trim(tok);
                if (!parseDate(dateStr, inv.date)) continue;
            } catch (...) { continue; }
        } else {
            stringstream ss(line);
            string cidStr, dateStr;
            ss >> cidStr >> dateStr;
            try { inv.customerId = stoi(cidStr); } catch (...) { continue; }
            if (!parseDate(dateStr, inv.date)) continue;
            inv.id = nextInvoiceId;
        }

        // Doc cac san pham cho den dong trong
        while (getline(f, line)) {
            line = trim(line);
            if (line.empty()) break;
            // Co the la: "id_sp|so_luong" hoac "id_sp so_luong"
            char sep = line.find('|') != string::npos ? '|' : ' ';
            stringstream ss(line);
            string a, b;
            if (sep == '|') {
                getline(ss, a, '|');
                getline(ss, b, '|');
            } else {
                ss >> a >> b;
            }
            try {
                InvoiceItem item;
                item.productId = stoi(trim(a));
                item.quantity  = stoi(trim(b));
                inv.items.push_back(item);
            } catch (...) { break; }
        }

        // Doc chiet khau
        string discStr;
        if (!getline(f, discStr)) break;
        discStr = trim(discStr);

        // Doc tong tien
        string totalStr;
        if (!getline(f, totalStr)) break;
        totalStr = trim(totalStr);

        try {
            inv.discount    = stod(discStr);
            inv.totalAmount = stod(totalStr);
        } catch (...) { continue; }

        invoices.push_back(inv);
        if (inv.id >= nextInvoiceId) nextInvoiceId = inv.id + 1;
    }
    f.close();
    return true;
}

void saveInvoices(const string& filename, const vector<Invoice>& invoices) {
    ofstream f(filename);
    for (const Invoice& inv : invoices) {
        // id|id_kh|dd/mm/yyyy
        f << inv.id << "|" << inv.customerId << "|" << dateToStr(inv.date) << "\n";
        for (const InvoiceItem& item : inv.items) {
            f << item.productId << "|" << item.quantity << "\n";
        }
        f << "\n";
        f << fixed << inv.discount << "\n";
        f << fixed << (long long)inv.totalAmount << "\n";
        f << "\n";
    }
    f.close();
}

#endif
