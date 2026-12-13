/ Hotel Booking System - C++ GUI (Win32 API), Visual Studio
#define NOMINMAX
#include <windows.h>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <ctime>
#include <cwctype>
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
using namespace std;

// ---------- Data ----------
const int SINGLE_PRICE = 5000, DOUBLE_PRICE = 10000;
const int SINGLE_VIEW = 1500, DOUBLE_VIEW = 3000;   // scenery charges
const int TOTAL_SINGLE = 20, TOTAL_DOUBLE = 10;     // rooms in each hotel
const char* DATA_FILE = "bookings.txt";

const wchar_t* CITIES[] = { L"Lahore", L"Karachi", L"Islamabad", L"Rawalpindi",
                            L"Peshawar", L"Multan", L"Hyderabad", L"Swat" };
const wchar_t* HOTELS[8][3] = {
    { L"Pearl Continental Lahore", L"Avari Lahore", L"Faletti's Hotel" },
    { L"Pearl Continental Karachi", L"Marriott Karachi", L"Movenpick Karachi" },
    { L"Serena Islamabad", L"Marriott Islamabad", L"Ramada Islamabad" },
    { L"Pearl Continental Rawalpindi", L"Hotel Shalimar", L"Flashman's Hotel" },
    { L"Pearl Continental Peshawar", L"Greens Hotel", L"Shelton's Rezidor" },
    { L"Ramada Multan", L"Hotel One Multan", L"Fortalice Multan" },
    { L"Indus Hotel", L"Hotel Faran", L"Hotel City Gate" },
    { L"Swat Serena", L"Swat Continental", L"Rock City Resort" } };

struct Booking {
    wstring cnic, name, phone, email, date, city, hotel;
    int singles = 0, doubles = 0, days = 0, guests = 0, view = 0, total = 0;
};

// ---------- File handling ----------
vector<Booking> loadBookings() {
    vector<Booking> list;
    wifstream in(DATA_FILE);
    wstring line;
    while (getline(in, line)) {
        wstringstream ss(line);
        wstring f[13];
        int n = 0;
        while (n < 13 && getline(ss, f[n], L'|')) n++;
        if (n != 13) continue;                       // skip damaged lines
        Booking b;
        b.cnic = f[0]; b.name = f[1]; b.phone = f[2]; b.email = f[3];
        b.date = f[4]; b.city = f[5]; b.hotel = f[6];
        b.singles = _wtoi(f[7].c_str()); b.doubles = _wtoi(f[8].c_str());
        b.days = _wtoi(f[9].c_str());    b.guests = _wtoi(f[10].c_str());
        b.view = _wtoi(f[11].c_str());   b.total = _wtoi(f[12].c_str());
        list.push_back(b);
    }
    return list;
}

bool saveBookings(const vector<Booking>& list) {
    ofstream test(DATA_FILE, ios::app);              // can we write?
    if (!test) return false;
    test.close();
    wofstream out(DATA_FILE, ios::trunc);
    for (const Booking& b : list)
        out << b.cnic << L'|' << b.name << L'|' << b.phone << L'|' << b.email << L'|'
        << b.date << L'|' << b.city << L'|' << b.hotel << L'|' << b.singles << L'|'
        << b.doubles << L'|' << b.days << L'|' << b.guests << L'|' << b.view << L'|'
        << b.total << L'\n';
    return out.good();
}

// ---------- Validation ----------
// In a pattern, '0' means any digit; other characters must match exactly
bool matches(const wstring& s, const wstring& pattern) {
    if (s.size() != pattern.size()) return false;
    for (size_t i = 0; i < s.size(); i++) {
        if (pattern[i] == L'0') { if (s[i] < L'0' || s[i] > L'9') return false; }
        else if (s[i] != pattern[i]) return false;
    }
    return true;
}

bool validName(const wstring& s) {
    bool letter = false;
    for (wchar_t c : s) {
        if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) letter = true;
        else if (c != L' ') return false;
    }
    return letter;
}

bool validEmail(const wstring& s) {
    for (wchar_t c : s) if (c <= 32 || c > 126 || c == L'|') return false;
    size_t at = s.find(L'@'), dot = s.rfind(L'.');
    return at != wstring::npos && at > 0 && dot != wstring::npos
        && dot > at + 1 && dot + 1 < s.size();
