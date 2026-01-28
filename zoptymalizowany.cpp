//program na projekt z algorytmów

#include<iostream>
#include<vector>
#include<ctime>

using namespace std;
int main()
{
	vector <int> vector_wewn;
	vector<vector <int>> vector_zewn;
	int max_size=0;
	int n, j=1;
	int *D;
	
	cout<<" wpisz ile liczb pseudolosowych chcesz wylosowac: "<<endl;
	cin>>n;
	
	//generowanie randomowych liczb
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

				if(max_size<=vector_wewn.size())
				{
					if(max_size<vector_wewn.size())
					{
						max_size=vector_wewn.size();
						vector_zewn.clear();
					}
					vector_zewn.push_back(vector_wewn);	
				}
				vector_wewn.clear();	
			}
		}
		j++;	
	}
	
	if(vector_wewn.size()!=0)// doanie ostatniego wektora wewnetrznego jak jest niezerowy, dodaje tylko te podciagi ktore sa rowne aktualnemu max, by oszczedzic ram
			{
				if(max_size<=vector_wewn.size())
				{
					if(max_size<vector_wewn.size())
					{
						max_size=vector_wewn.size();
						vector_zewn.clear();
					}
					vector_zewn.push_back(vector_wewn);	
				}
				vector_wewn.clear();	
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
           	 	cout << vector_zewn.at(i).at(k) << ", ";
       		 }
        	cout << " ; ";
   		 }	
	}
	
	delete D;
	
	return 0;
}