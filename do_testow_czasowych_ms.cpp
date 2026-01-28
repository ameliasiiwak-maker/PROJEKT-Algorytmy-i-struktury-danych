#include <iostream>
#include <vector>
#include <ctime>
#include <chrono>
#include <algorithm>

using namespace std;

void wersja_1(const vector<int>& dane) {
    int n = dane.size();
    if (n == 0) return;

    vector<int> vector_wewn;
    vector<vector<int>> vector_zewn;
    int max_size = 0;
    int j = 1;

    while (j < n) {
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
        j++;
    }
    // Ostatni podciąg
    if (!vector_wewn.empty()) {
        if (max_size <= (int)vector_wewn.size()) {
            if (max_size < (int)vector_wewn.size()) {
                max_size = vector_wewn.size();
                vector_zewn.clear();
            }
            vector_zewn.push_back(vector_wewn);
        }
    }
}

void wersja_2(const vector<int>& dane) {
    int n = dane.size();
    if (n == 0) return;

    vector<int> vector_wewn;
    vector<vector<int>> vector_zewn;
    int j = 1;

    while (j < n) {
        if (dane[j - 1] > dane[j]) {
            if (vector_wewn.empty()) vector_wewn.push_back(dane[j - 1]);
            vector_wewn.push_back(dane[j]);
        } else {
            if (!vector_wewn.empty()) {
                vector_zewn.push_back(vector_wewn);
                vector_wewn.clear();
            }
        }
        j++;
    }
    if (!vector_wewn.empty()) {
        vector_zewn.push_back(vector_wewn);
    }

    if (!vector_zewn.empty()) {
        int max_size = vector_zewn.at(0).size();
        for (size_t i = 1; i < vector_zewn.size(); i++) {
            if (max_size < (int)vector_zewn.at(i).size())
                max_size = vector_zewn.at(i).size();
        }
    }
}

int main() {
    vector<long long> test_sizes = {100000, 500000, 1000000, 5000000, 10000000, 20000000, 50000000};

    srand(time(NULL));

    cout << "Rozmiar danych | Wersja 1 (ms) | Wersja 2 (ms)" << endl;
    cout << "-----------------------------------------------" << endl;

    for (long long n : test_sizes) {
        // Generowanie danych testowych
        vector<int> dane(n);
        for (int i = 0; i < n; i++) dane[i] = rand() % 41 - 20;

        auto start1 = chrono::high_resolution_clock::now();
        wersja_1(dane);
        auto end1 = chrono::high_resolution_clock::now();
        auto diff1 = chrono::duration_cast<chrono::milliseconds>(end1 - start1);

        auto start2 = chrono::high_resolution_clock::now();
        wersja_2(dane);
        auto end2 = chrono::high_resolution_clock::now();
        auto diff2 = chrono::duration_cast<chrono::milliseconds>(end2 - start2);

        cout << n << "\t\t| " << diff1.count() << "\t\t| " << diff2.count() << endl;
    }

    return 0;
}