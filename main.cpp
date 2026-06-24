#include <iostream>
#include <fstream>
#include "data_types.h"
#include "utils.h"
#include "file_io.h"
#include "product_manager.h"
#include "customer_manager.h"
#include "invoice_manager.h"
#include "report.h"

using namespace std;

// ===================== DUONG DAN FILE =====================
const string FILE_PRODUCTS  = "data/products.txt";
const string FILE_CUSTOMERS = "data/customers.txt";
const string FILE_INVOICES  = "data/invoices.txt";

// ===================== LOAD DU LIEU =====================

void loadAllData(vector<Product>& products,
                 vector<Customer>& customers,
                 SimpleMap& nameMap,
                 vector<Invoice>& invoices,
                 int& nextProdId, int& nextCustId, int& nextInvId) {

    cout << "\n  Dang tai du lieu...\n";

    if (loadProducts(FILE_PRODUCTS, products, nextProdId))
        cout << "  [OK] San pham: " << products.size() << " ban ghi\n";
    else
        cout << "  [!] Khong doc duoc file san pham: " << FILE_PRODUCTS << "\n";

    if (loadCustomers(FILE_CUSTOMERS, customers, nameMap, nextCustId))
        cout << "  [OK] Khach hang: " << customers.size() << " ban ghi\n";
    else
        cout << "  [!] Khong doc duoc file khach hang: " << FILE_CUSTOMERS << "\n";

    if (loadInvoices(FILE_INVOICES, invoices, nextInvId))
        cout << "  [OK] Hoa don: " << invoices.size() << " ban ghi\n";
    else
        cout << "  [~] Chua co du lieu hoa don (se tao moi khi luu)\n";
}

// ===================== LUU DU LIEU =====================

void saveAllData(const vector<Product>& products,
                 const vector<Customer>& customers,
                 const vector<Invoice>& invoices) {
    cout << "\n  Dang luu du lieu...\n";
    saveProducts(FILE_PRODUCTS, products);
    cout << "  [OK] Da luu " << products.size() << " san pham -> " << FILE_PRODUCTS << "\n";

    saveCustomers(FILE_CUSTOMERS, customers);
    cout << "  [OK] Da luu " << customers.size() << " khach hang -> " << FILE_CUSTOMERS << "\n";

    saveInvoices(FILE_INVOICES, invoices);
    cout << "  [OK] Da luu " << invoices.size() << " hoa don -> " << FILE_INVOICES << "\n";
}

// ===================== MAIN MENU =====================

void printMainMenu() {
    printTitle("HE THONG QUAN LY BAN HANG");
    cout << "  1. Quan ly san pham\n";
    cout << "  2. Quan ly khach hang\n";
    cout << "  3. Lap hoa don\n";
    cout << "  4. Bao cao doanh thu\n";
    cout << "  5. Thong ke Top 10 san pham ban chay\n";
    cout << "  6. Luu phien lam viec\n";
    cout << "  0. Luu va thoat\n";
    printSeparator('-');
}

// ===================== MAIN =====================

int main() {
    // Cau hinh console (Windows)
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    vector<Product>  products;
    vector<Customer> customers;
    SimpleMap        nameMap;
    vector<Invoice>  invoices;

    int nextProdId = 1, nextCustId = 1, nextInvId = 1;

    // Tai du lieu
    loadAllData(products, customers, nameMap, invoices,
                nextProdId, nextCustId, nextInvId);

    cout << "\n  [Enter de vao menu chinh...]";
    getLine();

    while (true) {
        printMainMenu();
        int ch = readInt("  Chon chuc nang: ");

        if (ch == 0) {
            saveAllData(products, customers, invoices);
            cout << "\n  Cam on da su dung he thong! Tam biet.\n";
            printSeparator();
            break;
        }
        else if (ch == 1) menuProducts(products, nextProdId);
        else if (ch == 2) menuCustomers(customers, nameMap, nextCustId);
        else if (ch == 3) menuInvoices(invoices, products, customers, nameMap, nextInvId);
        else if (ch == 4) menuRevenue(invoices, products, customers);
        else if (ch == 5) menuTop10(invoices, products);
        else if (ch == 6) {
            saveAllData(products, customers, invoices);
            cout << "\n  [Enter de tiep tuc...]";
            getLine();
        }
        else {
            cout << "  [!] Lua chon khong hop le! Vui long chon 0-6.\n";
            cout << "\n  [Enter de tiep tuc...]";
            getLine();
        }
    }

    return 0;
}
