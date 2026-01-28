//program na projekt z algorytmów

#include<iostream>
#include<vector>
#include<ctime>

using namespace std;
int main()
{
	vector <int> vector_wewn;
	vector<vector <int>> vector_zewn;
	int n, j=1;
	int *D;
	
	cout<<" wpisz ile liczb pseudolosowych chcesz wylosowac: "<<endl;
	cin>>n;
	
	//generowanie losowych liczb
	D = new int [n];
	srand(time(unsigned(NULL)));
	for( int i=0; i<n; i++)
	{
			D[i]=rand()%41-20; 
			cout<<D[i]<<" ";
	}
	
	// wyszukowanie podciągów:
	

	while(j<n)
	{
		if(D[j-1]>D[j])// gdy znajdujemy pierwszy raz podciag skaładajcy sie minimualnie z 2 cyfr:
		{
			if(vector_wewn.size()==0) // warunek sprawdzjaacy czy wyszukane liczby sa kontynuacja trwajacego podciagu.
			{
				vector_wewn.push_back(D[j-1]);	
			}
			
				vector_wewn.push_back(D[j]);	
		}
		else
		{
			if(vector_wewn.size()!=0)// zabezpieczenie ze jak mamy zbior pusty to nie dodaje sie go do wektora zewnetrznego
			{
				vector_zewn.push_back(vector_wewn);	
				vector_wewn.clear();
					
			}
			
		}
		j++;	
	}
	
	if(vector_wewn.size()!=0)// doanie ostatniego wektora wewnetrznego jak jest niezerowy
			{
				vector_zewn.push_back(vector_wewn);
				vector_wewn.clear();	
			}	
	cout<<endl<<" Wszytskie wyszukane podciagi: "<<endl;
	
	int max_size=vector_zewn.at(0).size();
	
	for( int i=1; i<vector_zewn.size(); i++)
	{
		if(max_size<vector_zewn.at(i).size())
		max_size=vector_zewn.at(i).size();
	}
	
	//wypisujemy podciagi których rozmairy sa rowne rozmiarowi max_size:
	

	cout << endl << " Najdluzsze malejace podciagi to: ";

	for (int i = 0; i < vector_zewn.size(); i++) 
	{
   		 // Warunek selekcji najdłuższych podciągów
   		 if (vector_zewn.at(i).size() == max_size) 
    	{
       		 // Pętla wewnętrzna odwołuje się bezpośrednio do elementu wewnątrz vector_zewn
       		 for (int k = 0; k < vector_zewn.at(i).size(); k++) 
        	{
           	 	cout << vector_zewn.at(i).at(k) << " ";
       		 }
        	cout << endl;
   		 }	
	}
	
	delete D;
	
	return 0;
}