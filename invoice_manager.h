#ifndef INVOICE_MANAGER_H
#define INVOICE_MANAGER_H

#include <iostream>
#include <iomanip>
#include "data_types.h"
#include "utils.h"
#include "product_manager.h"
#include "customer_manager.h"

using namespace std;

const double VAT_RATE = 0.10;

// ===================== TINH TOAN HOA DON =====================

double calcInvoiceTotal(const Invoice& inv, const vector<Product>& products) {
    double subtotal = 0;
    for (const InvoiceItem& item : inv.items) {
        int idx = findProductById(products, item.productId);
        if (idx != -1)
            subtotal += products[idx].price * item.quantity;
    }
    double afterDiscount = subtotal * (1.0 - inv.discount / 100.0);
    double withVAT = afterDiscount * (1.0 + VAT_RATE);
    return withVAT;
}

// ===================== IN HOA DON =====================

void printInvoiceFull(const Invoice& inv,
                      const vector<Product>& products,
                      const vector<Customer>& customers) {
    int cidx = findCustomerById(customers, inv.customerId);
    string cname = (cidx != -1) ? customers[cidx].name : "(khong ro)";
    string cphone = (cidx != -1) ? customers[cidx].phone : "";

    // Chieu rong cac cot: STT(5) | Ten SP(28) | Don gia(14) | SL(6) | Thanh tien(16)
    const int W0 = 5, W1 = 28, W2 = 14, W3 = 6, W4 = 16;
    const int TOTAL_W = 3 + W0 + 3 + W1 + 3 + W2 + 3 + W3 + 3 + W4 + 2;

    auto hline = [&](char c = '-') {
        cout << "  +" << string(W0+2, c) << "+" << string(W1+2, c)
             << "+" << string(W2+2, c) << "+" << string(W3+2, c)
             << "+" << string(W4+2, c) << "+\n";
    };

    printSeparator('=', TOTAL_W - 2);
    cout << "  HOA DON BAN HANG\n";
    cout << "  Ma HD  : " << inv.id << "\n";
    cout << "  Ngay   : " << dateToStr(inv.date) << "\n";
    cout << "  KH     : " << cname << "\n";
    cout << "  SDT    : " << cphone << "\n";
    printSeparator('-', TOTAL_W - 2);

    // Header bang
    hline();
    cout << "  | " << padRight("STT", W0)
         << " | " << padRight("Ten san pham", W1)
         << " | " << padLeft("Don gia", W2)
         << " | " << padLeft("SL", W3)
         << " | " << padLeft("Thanh tien", W4) << " |\n";
    hline();

    double subtotal = 0;
    int stt = 1;
    for (const InvoiceItem& item : inv.items) {
        int pidx = findProductById(products, item.productId);
        string pname = (pidx != -1) ? products[pidx].name : "(?)";
        double price  = (pidx != -1) ? products[pidx].price : 0;
        double amount = price * item.quantity;
        subtotal += amount;

        cout << "  | " << padRight(to_string(stt++), W0)
             << " | " << padRight(pname, W1)
             << " | " << padLeft(formatMoney(price), W2)
             << " | " << padLeft(to_string(item.quantity), W3)
             << " | " << padLeft(formatMoney(amount), W4) << " |\n";
    }
    hline();

    double discountAmt = subtotal * inv.discount / 100.0;
    double afterDisc   = subtotal - discountAmt;
    double vatAmt      = afterDisc * VAT_RATE;
    double total       = afterDisc + vatAmt;

    cout << "  Tong cong     : " << padLeft(formatMoney(subtotal), 18) << "\n";
    if (inv.discount > 0)
        cout << "  Chiet khau (" << fixed << setprecision(0) << inv.discount << "%) : -"
             << padLeft(formatMoney(discountAmt), 17) << "\n";
    cout << "  VAT (10%)     : +" << padLeft(formatMoney(vatAmt), 17) << "\n";
    cout << "  THANH TOAN    : " << padLeft(formatMoney(total), 18) << "\n";
    printSeparator('=', TOTAL_W - 2);
}

// ===================== LAP HOA DON =====================

void createInvoice(vector<Invoice>& invoices,
                   vector<Product>& products,
                   vector<Customer>& customers,
                   SimpleMap& nameMap,
                   int& nextInvoiceId) {
    printTitle("LAP HOA DON");

    // Chon khach hang
    cout << "  --- CHON KHACH HANG ---\n";
    int cidx = selectCustomerByName(customers, nameMap);
    if (cidx == -1) return;

    // Nhap ngay
    Date invoiceDate;
    while (true) {
        cout << "  Nhap ngay hoa don (dd/mm/yyyy): ";
        string ds = getLine();
        if (parseDate(ds, invoiceDate)) break;
        cout << "  [!] Ngay khong hop le! Vui long nhap lai.\n";
    }

    Invoice inv;
    inv.id         = nextInvoiceId++;
    inv.customerId = customers[cidx].id;
    inv.date       = invoiceDate;
    inv.discount   = 0;
    inv.totalAmount = 0;

    // Vong lap them san pham / chiet khau / luu
    while (true) {
        cout << "\n";
        printSeparator('-');
        cout << "  Hoa don hien tai (" << inv.items.size() << " san pham)";
        if (!inv.items.empty()) {
            double sub = 0;
            for (auto& it : inv.items) {
                int pi = findProductById(products, it.productId);
                if (pi != -1) sub += products[pi].price * it.quantity;
            }
            cout << " | Tam tinh: " << formatMoney(sub);
        }
        cout << "\n";
        printSeparator('-');
        cout << "  1. Them san pham\n";
        cout << "  2. Dat chiet khau (" << inv.discount << "%)\n";
        cout << "  3. Luu va in hoa don\n";
        cout << "  0. Huy hoa don\n";
        printSeparator('-');
        int ch = readInt("  Chon: ");

        if (ch == 0) {
            cout << "  Da huy hoa don.\n";
            nextInvoiceId--;
            return;
        }
        else if (ch == 1) {
            // Them san pham
            cout << "  Nhap ten hoac ID san pham: ";
            string kw = getLine();

            bool isId = true;
            for (char c : kw) if (!isdigit(c)) { isId = false; break; }

            int pidx = -1;
            if (isId && !kw.empty()) {
                pidx = findProductById(products, stoi(kw));
                if (pidx != -1 && !products[pidx].active) {
                    cout << "  [!] San pham da ngung ban!\n";
                    pidx = -1;
                }
            }

            if (pidx == -1) {
                vector<int> pres = searchProductByName(products, kw);
                // Loc chi lay san pham con ban
                vector<int> active_pres;
                for (int i : pres) if (products[i].active) active_pres.push_back(i);

                if (active_pres.empty()) {
                    cout << "  [!] Khong tim thay san pham phu hop!\n";
                    continue;
                }
                if ((int)active_pres.size() == 1) {
                    pidx = active_pres[0];
                } else {
                    cout << "  Cac san pham phu hop:\n";
                    printProductHeader();
                    for (int i : active_pres) printProductRow(products[i]);
                    int pid = readInt("  Nhap ID san pham: ");
                    pidx = findProductById(products, pid);
                    if (pidx == -1 || !products[pidx].active) {
                        cout << "  [!] San pham khong hop le!\n";
                        continue;
                    }
                }
            }

            int qty = readInt("  So luong: ");
            if (qty <= 0) { cout << "  [!] So luong khong hop le!\n"; continue; }

            // Kiem tra da co san pham nay trong hoa don chua
            bool found = false;
            for (InvoiceItem& item : inv.items) {
                if (item.productId == products[pidx].id) {
                    item.quantity += qty;
                    found = true;
                    break;
                }
            }
            if (!found) {
                InvoiceItem item;
                item.productId = products[pidx].id;
                item.quantity  = qty;
                inv.items.push_back(item);
            }
            cout << "  [OK] Da them: " << products[pidx].name << " x" << qty << "\n";
        }
        else if (ch == 2) {
            double disc = readDouble("  Nhap chiet khau (%): ");
            if (disc < 0 || disc > 100) {
                cout << "  [!] Chiet khau phai tu 0-100%!\n";
            } else {
                inv.discount = disc;
                cout << "  [OK] Da dat chiet khau " << disc << "%\n";
            }
        }
        else if (ch == 3) {
            if (inv.items.empty()) {
                cout << "  [!] Hoa don chua co san pham nao!\n";
                continue;
            }
            inv.totalAmount = calcInvoiceTotal(inv, products);
            invoices.push_back(inv);

            // Cap nhat tong mua cua khach hang
            customers[cidx].totalSpent += inv.totalAmount;

            cout << "\n";
            printInvoiceFull(inv, products, customers);
            cout << "\n  [OK] Da luu hoa don #" << inv.id << "!\n";
            return;
        }
        else {
            cout << "  [!] Lua chon khong hop le!\n";
        }
    }
}

// ===================== MENU HOA DON =====================

void menuInvoices(vector<Invoice>& invoices,
                  vector<Product>& products,
                  vector<Customer>& customers,
                  SimpleMap& nameMap,
                  int& nextInvoiceId) {
    while (true) {
        printTitle("LAP HOA DON");
        cout << "  1. Tao hoa don moi\n";
        cout << "  2. Xem chi tiet hoa don\n";
        cout << "  0. Quay lai\n";
        printSeparator('-');
        int ch = readInt("  Chon: ");

        if (ch == 0) break;
        else if (ch == 1) {
            createInvoice(invoices, products, customers, nameMap, nextInvoiceId);
        }
        else if (ch == 2) {
            if (invoices.empty()) { cout << "  (Chua co hoa don nao)\n"; }
            else {
                int id = readInt("  Nhap ma hoa don: ");
                bool found = false;
                for (const Invoice& inv : invoices) {
                    if (inv.id == id) {
                        printInvoiceFull(inv, products, customers);
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "  [!] Khong tim thay hoa don #" << id << "\n";
            }
        }
        else cout << "  [!] Lua chon khong hop le!\n";

        cout << "\n  [Enter de tiep tuc...]";
        getLine();
    }
}

#endif
