#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <iomanip>
#include "data_types.h"

using namespace std;

// ===================== STRING UTILS =====================

string toLower(const string& s) {
    string res = s;
    for (int i = 0; i < (int)res.size(); i++) {
        if (res[i] >= 'A' && res[i] <= 'Z')
            res[i] = res[i] - 'A' + 'a';
    }
    return res;
}

string trim(const string& s) {
    int l = 0, r = (int)s.size() - 1;
    while (l <= r && (s[l] == ' ' || s[l] == '\t' || s[l] == '\r' || s[l] == '\n')) l++;
    while (r >= l && (s[r] == ' ' || s[r] == '\t' || s[r] == '\r' || s[r] == '\n')) r--;
    if (l > r) return "";
    return s.substr(l, r - l + 1);
}

// Doc 1 dong co the co khoang trang
string getLine() {
    string s;
    getline(cin, s);
    return trim(s);
}

// Dinh dang so tien: 1234567 -> "1,234,567đ"
string formatMoney(double amount) {
    long long val = (long long)(amount + 0.5);
    string s = to_string(val);
    string res = "";
    int cnt = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        if (cnt > 0 && cnt % 3 == 0) res = "," + res;
        res = s[i] + res;
        cnt++;
    }
    return res + "\xc4\x91"; // "đ" UTF-8
}

// ===================== DATE UTILS =====================

bool isValidDate(int d, int m, int y) {
    if (y < 1900 || y > 2100) return false;
    if (m < 1 || m > 12) return false;
    int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    // Nam nhuan
    if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) days[2] = 29;
    if (d < 1 || d > days[m]) return false;
    return true;
}

// Parse dd/mm/yyyy
bool parseDate(const string& s, Date& d) {
    if (s.size() != 10) return false;
    if (s[2] != '/' || s[5] != '/') return false;
    try {
        d.day   = stoi(s.substr(0, 2));
        d.month = stoi(s.substr(3, 2));
        d.year  = stoi(s.substr(6, 4));
    } catch (...) { return false; }
    return isValidDate(d.day, d.month, d.year);
}

// Parse mm/yyyy
bool parseMonthYear(const string& s, int& m, int& y) {
    if (s.size() != 7) return false;
    if (s[2] != '/') return false;
    try {
        m = stoi(s.substr(0, 2));
        y = stoi(s.substr(3, 4));
    } catch (...) { return false; }
    if (m < 1 || m > 12 || y < 1900 || y > 2100) return false;
    return true;
}

string dateToStr(const Date& d) {
    ostringstream ss;
    ss << setw(2) << setfill('0') << d.day << "/"
       << setw(2) << setfill('0') << d.month << "/"
       << d.year;
    return ss.str();
}

// So sanh ngay: -1 neu a < b, 0 neu bang, 1 neu a > b
int dateCmp(const Date& a, const Date& b) {
    if (a.year  != b.year)  return a.year  < b.year  ? -1 : 1;
    if (a.month != b.month) return a.month < b.month ? -1 : 1;
    if (a.day   != b.day)   return a.day   < b.day   ? -1 : 1;
    return 0;
}

// Kiem tra ngay co nam trong [start, end]
bool dateInRange(const Date& d, const Date& start, const Date& end) {
    return dateCmp(d, start) >= 0 && dateCmp(d, end) <= 0;
}

// ===================== SORTING (bubble sort tu viet) =====================

// Sort vector<pair<int,double>> giam dan theo second (so luong hoac doanh thu)
struct PairIntDouble {
    int first;
    double second;
};

void bubbleSortDesc(vector<PairIntDouble>& v) {
    int n = (int)v.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (v[j].second < v[j+1].second) {
                PairIntDouble tmp = v[j];
                v[j] = v[j+1];
                v[j+1] = tmp;
            }
        }
    }
}

// ===================== DISPLAY UTILS =====================

void printSeparator(char c = '=', int len = 60) {
    for (int i = 0; i < len; i++) cout << c;
    cout << "\n";
}

void printTitle(const string& title) {
    printSeparator();
    int pad = (58 - (int)title.size()) / 2;
    if (pad < 0) pad = 0;
    cout << "=";
    for (int i = 0; i < pad; i++) cout << " ";
    cout << title;
    for (int i = 0; i < 58 - pad - (int)title.size(); i++) cout << " ";
    cout << "=\n";
    printSeparator();
}

// In chuan width, trai -> phai
string padRight(const string& s, int width) {
    if ((int)s.size() >= width) return s.substr(0, width);
    return s + string(width - s.size(), ' ');
}

string padLeft(const string& s, int width) {
    if ((int)s.size() >= width) return s;
    return string(width - s.size(), ' ') + s;
}

// Xoa buffer cin
void clearInputBuffer() {
    cin.ignore(10000, '\n');
}

int readInt(const string& prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            clearInputBuffer();
            return val;
        }
        cin.clear();
        clearInputBuffer();
        cout << "  [!] Vui long nhap so nguyen hop le!\n";
    }
}

double readDouble(const string& prompt) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            clearInputBuffer();
            return val;
        }
        cin.clear();
        clearInputBuffer();
        cout << "  [!] Vui long nhap so hop le!\n";
    }
}

#endif
