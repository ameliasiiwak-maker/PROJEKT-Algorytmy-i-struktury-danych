#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <cstdlib>

using namespace std;

void wersja_1(const vector<int>& dane) {
    int n = dane.size();
    if (n < 2) return;
    vector<int> vector_wewn;
    vector<vector<int>> vector_zewn;
    int max_size = 0;
    for (int j = 1; j < n; j++) {
        if (dane[j - 1] > dane[j]) {
            if (vector_wewn.empty()) vector_wewn.push_back(dane[j - 1]);
            vector_wewn.push_back(dane[j]);
        } else {
            if (!vector_wewn.empty()) {
                if (max_size <= (int)vector_wewn.size()) {
                    if (max_size < (int)vector_wewn.size()) {
                        max_size = vector_wewn.size();
                        vector_zewn.clear();
                    }
                    vector_zewn.push_back(vector_wewn);
                }
                vector_wewn.clear();
            }
        }
    }
}

void wersja_2(const vector<int>& dane) {
    int n = dane.size();
    if (n < 2) return;
    vector<int> vector_wewn;
    vector<vector<int>> vector_zewn;
    for (int j = 1; j < n; j++) {
        if (dane[j - 1] > dane[j]) {
            if (vector_wewn.empty()) vector_wewn.push_back(dane[j - 1]);
            vector_wewn.push_back(dane[j]);
        } else {
            if (!vector_wewn.empty()) {
                vector_zewn.push_back(vector_wewn);
                vector_wewn.clear();
            }
        }
    }
    if (!vector_zewn.empty()) {
        int max_s = vector_zewn[0].size();
        for (const auto& v : vector_zewn) if ((int)v.size() > max_s) max_s = v.size();
    }
}

void wersja_3_brute_force(const vector<int>& D) {
    int n = D.size();
    int max_size = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            bool czy_maleje = true;
            for (int k = i + 1; k <= j; k++) {
                if (D[k - 1] <= D[k]) {
                    czy_maleje = false;
                    break;
                }
            }
            if (czy_maleje && (j - i + 1) >= 2) {
                int current_size = j - i + 1;
                if (current_size > max_size) max_size = current_size;
            }
        }
    }
}

int main() {

    vector<int> proby = {100, 500, 1000, 2000, 5000, 10000, 20000, 50000, 100000, 150000};
    
    cout << "Testy wydajnosciowe (czas w sekundach):" << endl;
    cout << "N\t\t| Wersja 1\t| Wersja 2\t| Brute Force" << endl;
    cout << "------------------------------------------------------------" << endl;

    for (int n : proby) {
        vector<int> dane(n);
        for (int i = 0; i < n; i++) dane[i] = rand() % 41 - 20;

        auto s1 = chrono::high_resolution_clock::now();
        wersja_1(dane);
        auto e1 = chrono::high_resolution_clock::now();
        chrono::duration<double> d1 = e1 - s1;

        auto s2 = chrono::high_resolution_clock::now();
        wersja_2(dane);
        auto e2 = chrono::high_resolution_clock::now();
        chrono::duration<double> d2 = e2 - s2;

        auto s3 = chrono::high_resolution_clock::now();
        wersja_3_brute_force(dane);
        auto e3 = chrono::high_resolution_clock::now();
        chrono::duration<double> d3 = e3 - s3;

        cout << fixed << setprecision(6);
        cout << n << "\t\t| " << d1.count() << "\t| " << d2.count() << "\t| " << d3.count() << endl;
    }

    return 0;
}