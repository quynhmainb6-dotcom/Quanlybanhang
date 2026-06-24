#ifndef REPORT_H
#define REPORT_H

#include <iostream>
#include <iomanip>
#include <set>
#include "data_types.h"
#include "utils.h"
#include "product_manager.h"
#include "customer_manager.h"
#include "invoice_manager.h"

using namespace std;

// ===================== LOC HOA DON THEO KHOANG THOI GIAN =====================

vector<int> filterInvoices(const vector<Invoice>& invoices, const Date& start, const Date& end) {
    vector<int> res;
    for (int i = 0; i < (int)invoices.size(); i++) {
        if (dateInRange(invoices[i].date, start, end))
            res.push_back(i);
    }
    return res;
}

// ===================== IN BAO CAO DOANH THU =====================

void printRevenueReport(const vector<int>& idxList,
                        const vector<Invoice>& invoices,
                        const vector<Product>& products,
                        const vector<Customer>& customers,
                        const string& periodLabel) {
    if (idxList.empty()) {
        cout << "  Khong co hoa don nao trong khoang thoi gian: " << periodLabel << "\n";
        return;
    }

    double totalRevenue = 0, totalDiscount = 0, totalVAT = 0;
    // Dem so khach hang duy nhat
    vector<int> uniqueCustomers;
    // Tong hop san pham: productId -> {soLuong, doanhThu}
    vector<PairIntDouble> prodQty;   // first = productId, second = so luong
    vector<PairIntDouble> prodRev;   // first = productId, second = doanh thu

    for (int idx : idxList) {
        const Invoice& inv = invoices[idx];

        // Tinh cac chi so tai chinh
        double subtotal = 0;
        for (const InvoiceItem& item : inv.items) {
            int pi = findProductById(products, item.productId);
            if (pi != -1) subtotal += products[pi].price * item.quantity;
        }
        double discAmt = subtotal * inv.discount / 100.0;
        double afterDisc = subtotal - discAmt;
        double vat = afterDisc * VAT_RATE;

        totalRevenue  += inv.totalAmount;
        totalDiscount += discAmt;
        totalVAT      += vat;

        // Khach hang duy nhat
        bool found = false;
        for (int cid : uniqueCustomers) if (cid == inv.customerId) { found = true; break; }
        if (!found) uniqueCustomers.push_back(inv.customerId);

        // Tong hop san pham
        for (const InvoiceItem& item : inv.items) {
            int pi = findProductById(products, item.productId);
            double revenue = (pi != -1) ? products[pi].price * item.quantity : 0;

            bool pfound = false;
            for (auto& pq : prodQty) {
                if (pq.first == item.productId) {
                    pq.second += item.quantity;
                    pfound = true;
                    break;
                }
            }
            if (!pfound) {
                PairIntDouble pq; pq.first = item.productId; pq.second = item.quantity;
                prodQty.push_back(pq);
            }

            bool rfound = false;
            for (auto& pr : prodRev) {
                if (pr.first == item.productId) {
                    pr.second += revenue;
                    rfound = true;
                    break;
                }
            }
            if (!rfound) {
                PairIntDouble pr; pr.first = item.productId; pr.second = revenue;
                prodRev.push_back(pr);
            }
        }
    }

    double avgInvoice = totalRevenue / (double)idxList.size();

    printTitle("BAO CAO DOANH THU - " + periodLabel);

    // PHASE 1: Tong quan
    cout << "  TONG QUAN\n";
    printSeparator('-');
    cout << "  Doanh thu          : " << padLeft(formatMoney(totalRevenue), 18) << "\n";
    cout << "  Tong chiet khau    : " << padLeft(formatMoney(totalDiscount), 18) << "\n";
    cout << "  Tong VAT (10%)     : " << padLeft(formatMoney(totalVAT), 18) << "\n";
    cout << "  So khach hang      : " << padLeft(to_string(uniqueCustomers.size()), 18) << "\n";
    cout << "  So hoa don         : " << padLeft(to_string(idxList.size()), 18) << "\n";
    cout << "  TB 1 hoa don       : " << padLeft(formatMoney(avgInvoice), 18) << "\n";

    // PHASE 2: Chi tiet san pham
    printSeparator('-');
    cout << "  CHI TIET SAN PHAM BAN DUOC\n";
    printSeparator('-');
    cout << "  " << padRight("Ten san pham", 30)
         << padLeft("So luong", 10)
         << padLeft("Doanh thu", 18) << "\n";
    printSeparator('-');

    for (const auto& pq : prodQty) {
        int pi = findProductById(products, pq.first);
        string pname = (pi != -1) ? products[pi].name : "(SP #" + to_string(pq.first) + ")";
        double rev = 0;
        for (const auto& pr : prodRev) {
            if (pr.first == pq.first) { rev = pr.second; break; }
        }
        cout << "  " << padRight(pname, 30)
             << padLeft(to_string((int)pq.second), 10)
             << padLeft(formatMoney(rev), 18) << "\n";
    }

    // PHASE 3: Danh sach hoa don
    printSeparator('-');
    cout << "  DANH SACH HOA DON\n";
    printSeparator('-');
    cout << "  " << padRight("Ma HD", 8)
         << padRight("Ngay", 12)
         << padRight("Khach hang", 25)
         << padLeft("Tong tien", 16) << "\n";
    printSeparator('-');
    for (int idx : idxList) {
        const Invoice& inv = invoices[idx];
        int ci = findCustomerById(customers, inv.customerId);
        string cname = (ci != -1) ? customers[ci].name : "(?)";
        cout << "  " << padRight(to_string(inv.id), 8)
             << padRight(dateToStr(inv.date), 12)
             << padRight(cname, 25)
             << padLeft(formatMoney(inv.totalAmount), 16) << "\n";
    }
    printSeparator();
}

// ===================== THONG KE TOP 10 BAN CHAY =====================

void printTop10(const vector<int>& idxList,
                const vector<Invoice>& invoices,
                const vector<Product>& products,
                const string& periodLabel) {
    // Tong hop so luong va doanh thu theo productId
    vector<PairIntDouble> prodQty;
    vector<PairIntDouble> prodRev;

    for (int idx : idxList) {
        const Invoice& inv = invoices[idx];
        for (const InvoiceItem& item : inv.items) {
            int pi = findProductById(products, item.productId);
            double revenue = (pi != -1) ? products[pi].price * item.quantity : 0;

            bool found = false;
            for (auto& pq : prodQty) {
                if (pq.first == item.productId) { pq.second += item.quantity; found = true; break; }
            }
            if (!found) {
                PairIntDouble pq; pq.first = item.productId; pq.second = item.quantity;
                prodQty.push_back(pq);
            }

            found = false;
            for (auto& pr : prodRev) {
                if (pr.first == item.productId) { pr.second += revenue; found = true; break; }
            }
            if (!found) {
                PairIntDouble pr; pr.first = item.productId; pr.second = revenue;
                prodRev.push_back(pr);
            }
        }
    }

    // Sap xep giam dan theo so luong
    bubbleSortDesc(prodQty);

    printTitle("TOP 10 SAN PHAM BAN CHAY - " + periodLabel);
    if (prodQty.empty()) {
        cout << "  Khong co du lieu trong khoang thoi gian nay.\n";
        return;
    }

    cout << "  " << padRight("Hang", 6)
         << padRight("Ten san pham", 30)
         << padLeft("So luong", 10)
         << padLeft("Doanh thu", 18) << "\n";
    printSeparator('-');

    int limit = (int)prodQty.size() < 10 ? (int)prodQty.size() : 10;
    for (int i = 0; i < limit; i++) {
        int pid = prodQty[i].first;
        int pi  = findProductById(products, pid);
        string pname = (pi != -1) ? products[pi].name : "(SP #" + to_string(pid) + ")";
        double rev = 0;
        for (const auto& pr : prodRev) {
            if (pr.first == pid) { rev = pr.second; break; }
        }
        cout << "  " << padRight("#" + to_string(i+1), 6)
             << padRight(pname, 30)
             << padLeft(to_string((int)prodQty[i].second), 10)
             << padLeft(formatMoney(rev), 18) << "\n";
    }
    printSeparator();
}

// ===================== CHON KHOANG THOI GIAN =====================

// Tra ve pair <start, end> va label. Tra ve false neu huy.
bool selectTimePeriod(Date& start, Date& end, string& label) {
    cout << "  1. Theo ngay (dd/mm/yyyy)\n";
    cout << "  2. Theo thang (mm/yyyy)\n";
    cout << "  3. Theo nam (yyyy)\n";
    cout << "  4. Khoang thoi gian tu - den\n";
    cout << "  0. Quay lai\n";
    printSeparator('-');
    int ch = readInt("  Chon: ");

    if (ch == 0) return false;

    if (ch == 1) {
        while (true) {
            cout << "  Nhap ngay (dd/mm/yyyy): ";
            string s = getLine();
            if (parseDate(s, start)) { end = start; label = s; return true; }
            cout << "  [!] Ngay khong hop le!\n";
        }
    }
    else if (ch == 2) {
        int m, y;
        while (true) {
            cout << "  Nhap thang (mm/yyyy): ";
            string s = getLine();
            if (parseMonthYear(s, m, y)) {
                start = {1, m, y};
                // Ngay cuoi thang
                int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
                if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) days[2] = 29;
                end = {days[m], m, y};
                ostringstream oss; oss << setw(2) << setfill('0') << m << "/" << y;
                label = oss.str();
                return true;
            }
            cout << "  [!] Thang khong hop le!\n";
        }
    }
    else if (ch == 3) {
        while (true) {
            cout << "  Nhap nam (yyyy): ";
            string s = getLine();
            try {
                int y = stoi(s);
                if (y >= 1900 && y <= 2100) {
                    start = {1, 1, y};
                    end   = {31, 12, y};
                    label = to_string(y);
                    return true;
                }
            } catch (...) {}
            cout << "  [!] Nam khong hop le!\n";
        }
    }
    else if (ch == 4) {
        while (true) {
            cout << "  Nhap ngay bat dau (dd/mm/yyyy): ";
            string s1 = getLine();
            if (!parseDate(s1, start)) { cout << "  [!] Ngay khong hop le!\n"; continue; }
            cout << "  Nhap ngay ket thuc (dd/mm/yyyy): ";
            string s2 = getLine();
            if (!parseDate(s2, end)) { cout << "  [!] Ngay khong hop le!\n"; continue; }
            if (dateCmp(start, end) > 0) { cout << "  [!] Ngay bat dau phai truoc ngay ket thuc!\n"; continue; }
            label = s1 + " den " + s2;
            return true;
        }
    }
    return false;
}

// ===================== MENU BAO CAO DOANH THU =====================

void menuRevenue(const vector<Invoice>& invoices,
                 const vector<Product>& products,
                 const vector<Customer>& customers) {
    while (true) {
        printTitle("BAO CAO DOANH THU");
        Date start, end;
        string label;
        if (!selectTimePeriod(start, end, label)) break;

        vector<int> idx = filterInvoices(invoices, start, end);
        printRevenueReport(idx, invoices, products, customers, label);

        cout << "\n  [Enter de tiep tuc...]";
        getLine();
    }
}

// ===================== MENU TOP 10 =====================

void menuTop10(const vector<Invoice>& invoices,
               const vector<Product>& products) {
    while (true) {
        printTitle("TOP 10 SAN PHAM BAN CHAY");
        Date start, end;
        string label;
        if (!selectTimePeriod(start, end, label)) break;

        vector<int> idx = filterInvoices(invoices, start, end);
        printTop10(idx, invoices, products, label);

        cout << "\n  [Enter de tiep tuc...]";
        getLine();
    }
}

#endif
