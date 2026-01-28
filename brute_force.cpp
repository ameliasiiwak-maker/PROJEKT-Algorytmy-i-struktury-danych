#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>

using namespace std;

int main() {
    int n;
    cout << "Podaj liczbe elementow do wylosowania: ";
    cin >> n;

    srand(time(NULL));
    vector<int> D(n);
    cout << "Wylosowana tablica: ";
    for (int i = 0; i < n; i++) {
        D[i] = (rand() % 41) - 20; 
        cout << D[i] << " ";
    }
    cout << endl << "---" << endl;

    int max_size = 0;
    vector<vector<int>> wszystkie_malejace;

    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            
            bool czy_maleje = true;
            // Sprawdzamy czy fragment D[i...j] jest malejacy
            for (int k = i + 1; k <= j; k++) {
                if (D[k-1] <= D[k]) {
                    czy_maleje = false;
                    break;
                }
            }

            if (czy_maleje && (j - i + 1) >= 2) {
                vector<int> podciag;
                for (int k = i; k <= j; k++) {
                    podciag.push_back(D[k]);
                }
                
                wszystkie_malejace.push_back(podciag);

                if (podciag.size() > max_size) {
                    max_size = podciag.size();
                }
            }
        }
    }

    // Wyswietlanie wynikow
    if (max_size == 0) {
        cout << "Nie znaleziono podciagow malejacych (min. 2 elementy)." << endl;
    } else {
        cout << "Najdluzsze podciagi malejace: " << endl;
        for (const auto& p : wszystkie_malejace) {
            if (p.size() == max_size) {
                for (int x : p) cout << x << " ";
                cout << endl;
            }
        }
    }

    return 0;
}