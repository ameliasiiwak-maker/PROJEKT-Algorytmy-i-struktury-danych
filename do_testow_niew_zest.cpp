//do testów niewygodnyc zestaowow
#include <iostream>
#include <vector>
#include <string>

using namespace std;

void drukujWynik(string nazwaTestu, int max_len) {
    cout << nazwaTestu << " | Najdluzszy podciag ma dlugosc: " << max_len << endl;
}

int LDS_BruteForce(int D[], int n) {
    int max_size = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            bool czy_maleje = true;
            for (int k = i + 1; k <= j; k++) {
                if (D[k-1] <= D[k]) {
                    czy_maleje = false;
                    break;
                }
            }
            if (czy_maleje && (j - i + 1) >= 2) {
                if ((j - i + 1) > max_size) max_size = j - i + 1;
            }
        }
    }
    return max_size;
}

int LDS_Bazowy(int D[], int n) {
    int max_size = 0;
    int aktualna_dlugosc = 1;
    if (n < 2) return 0;

    for (int j = 1; j < n; j++) {
        if (D[j-1] > D[j]) {
            aktualna_dlugosc++;
        } else {
            if (aktualna_dlugosc >= 2 && aktualna_dlugosc > max_size) {
                max_size = aktualna_dlugosc;
            }
            aktualna_dlugosc = 1;
        }
    }
    if (aktualna_dlugosc >= 2 && aktualna_dlugosc > max_size) max_size = aktualna_dlugosc;
    return max_size;
}

int LDS_Zoptymalizowany(int D[], int n) {
    int max_size = 0;
    int aktualna_dlugosc = 1;
    if (n < 2) return 0;

    for (int j = 1; j < n; j++) {
        if (D[j-1] > D[j]) {
            aktualna_dlugosc++;
            if (aktualna_dlugosc > max_size) max_size = aktualna_dlugosc;
        } else {
            aktualna_dlugosc = 1;
        }
    }
    return (max_size < 2) ? 0 : max_size;
}

int main() {
    // DEFINICJA "NIEWYGODNYCH" TABLIC
    int t_rosnacy[] = {1, 2, 3, 4, 5};    
    int t_staly[] = {7, 7, 7, 7};           
    int t_jeden[] = {10};                   
    
    int n_ros = 5; int n_sta = 4; int n_jed = 1;

    cout << "TESTY NIEWYGODNYCH DANYCH " << endl << endl;

    cout << "TEST 1: Ciag rosnacy {1,2,3,4,5}" << endl;
    drukujWynik("Brute Force   ", LDS_BruteForce(t_rosnacy, n_ros));
    drukujWynik("Bazowy        ", LDS_Bazowy(t_rosnacy, n_ros));
    drukujWynik("Zoptymalizowany", LDS_Zoptymalizowany(t_rosnacy, n_ros));
    cout <<endl<< endl;

    cout << "TEST 2: Ciag staly {7,7,7,7}" << endl;
    drukujWynik("Brute Force   ", LDS_BruteForce(t_staly, n_sta));
    drukujWynik("Bazowy        ", LDS_Bazowy(t_staly, n_sta));
    drukujWynik("Zoptymalizowany", LDS_Zoptymalizowany(t_staly, n_sta));
    cout <<endl<< endl;

    cout << "TEST 3: Jeden element {10}" << endl;
    drukujWynik("Brute Force   ", LDS_BruteForce(t_jeden, n_jed));
    drukujWynik("Bazowy        ", LDS_Bazowy(t_jeden, n_jed));
    drukujWynik("Zoptymalizowany", LDS_Zoptymalizowany(t_jeden, n_jed));
    cout << endl<< endl;

    return 0;
}
