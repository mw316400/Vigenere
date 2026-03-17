#include "vig.h"

bool odczyt_param(int ile, const char** params, string& in, string& out, string& key, string& wybor)
{
	const string ETYKIETA_INPUT("-i");
	const string ETYKIETA_OUTPUT("-o");
	const string ETYKIETA_KEY("-k");
	const string ETYKIETA_SZYFROWANIA("--en");
	const string ETYKIETA_DESZYFROWANIA("--de");
	const string ETYKIETA_BREAKING("--br");
	bool w1{ false }, w2{ false }, w3{ false }, w4{ false };
	const int    FLAGA_INPUT = 1; //0...000001
	const int    FLAGA_OUTPUT = FLAGA_INPUT << 1; //0...000010
	const int    FLAGA_KEY = FLAGA_OUTPUT << 1; //0...000100
	const int    FLAGA_SZYFROWANIA = FLAGA_KEY << 1; //0...001000
	const int    FLAGA_DESZYFROWANIA = FLAGA_SZYFROWANIA << 1; //0...010000
	const int    FLAGA_BREAKING = FLAGA_DESZYFROWANIA << 1; //0...100000
	const int    POPRAWNY_WYNIK_DLA_SZYFR = FLAGA_INPUT | FLAGA_OUTPUT | FLAGA_KEY | FLAGA_SZYFROWANIA; //0...001111
	const int    POPRAWNY_WYNIK_DLA_DESZYFR = FLAGA_INPUT | FLAGA_OUTPUT | FLAGA_KEY | FLAGA_DESZYFROWANIA; //0...010111
	const int    POPRAWNY_WYNIK_DLA_BREAK = FLAGA_INPUT | FLAGA_OUTPUT | FLAGA_BREAKING; //0...100111
	int wynik = 0;

	for (int i = 1; i < ile; i++)
	{
		string arg(params[i]);
		if (arg == ETYKIETA_INPUT)
		{
			if ((w1 == 1)||(i == ile-1))
			{
				return false;
			}	
			in = params[i + 1];
			wynik |= FLAGA_INPUT;
			w1 = true;
		}
		else if (arg == ETYKIETA_OUTPUT)
		{
			if ((w2 == 1) || (i == ile - 1))
			{
				return false;
			}
			out = params[i + 1];
			wynik |= FLAGA_OUTPUT;
			w2 = true;
		}
		else if (arg == ETYKIETA_KEY)
		{
			if ((w3 == 1) || (i == ile - 1))
			{
				return false;
			}
			key = params[i + 1];
			wynik |= FLAGA_KEY;
			w3 = true;
		}
		else if (arg == ETYKIETA_SZYFROWANIA)
		{
			if (w4 == 1)
			{
				return false;
			}
			wybor = ETYKIETA_SZYFROWANIA;
			wynik |= FLAGA_SZYFROWANIA;
			w4 = true;
		}
		else if (arg == ETYKIETA_DESZYFROWANIA)
		{
			if (w4 == 1)
			{
				return false;
			}
			wybor = ETYKIETA_DESZYFROWANIA;
			wynik |= FLAGA_DESZYFROWANIA;
			w4 = true;
		}
		else if (arg == ETYKIETA_BREAKING)
		{
			if (w4 == 1)
			{
				return false;
			}
			wybor = ETYKIETA_BREAKING;
			wynik |= FLAGA_BREAKING;
			w4 = true;
		}

	}
	
	if ((wynik == POPRAWNY_WYNIK_DLA_SZYFR)	|| (wynik == POPRAWNY_WYNIK_DLA_DESZYFR)	|| (wynik == POPRAWNY_WYNIK_DLA_BREAK))
		return true;
	else
		return false;
}

string odczytaj_plik(const string& in)
{
	ifstream plik;
	plik.open(in);
	if (!plik.is_open())
	{
		std::cerr << "Problem z otwarciem pliku";
		exit(1);
	}
	string x{""}, linia;

	while (getline(plik,linia))
	{
		x += linia + '\n';
	}
	plik.close();
	return x;
}
void zapisz_plik(const string& out,const string& zapisdopliku)
{
	fstream plik;
	plik.open(out,ios::out);
	
	plik<< zapisdopliku;
	
	plik.close();
}

void help()
{
	cout << "Mozliwe przelaczniki do uzycia" << endl;
	cout << "--en	(encrypts | ten przelacznik odpowiada za szyfrowanie naszej wiadomosci)" << endl;
	cout << "--de	(dencrypts | ten przelacznik odpowiada za deszyfrowanie naszej wiadomosci)" << endl;
	cout << "--br	(braking | ten przelacznik odpowiada za lamanie wiadomosci zaszyfrowanej vigenerem)" << endl;
	cout << "-i	(input message | po tym przelaczniku podajemy plik z wiadomoscia)"<<endl;
	cout << "-o	(output | po tym przelaczniku podajemy plik gdzie ma byc zapisany wynik)" << endl;
	cout << "-k	(input key | po tym przelaczniku podajemy plik z kluczem)" << endl;
	cout << "aby urzyc przelacznika --en lub --de musimy zaimplementowac tez przelacznik -i, -o oraz -k "<<endl;
	cout << "aby urzyc przelacznika --en lub --de musimy zaimplementowac tez przelacznik -i oraz -o" << endl;    
}

int nwd(int a,int b)
{
	while (b != 0)
	{
		int temp = b;
		b = a % b;
		a = temp;
	}
	return a;
}

int nwdZListy(const vector<int>& odleglosci)
{
	int wynik = odleglosci[0];
	for (size_t i = 0;i < odleglosci.size();++i)
	{
		wynik = nwd(wynik, odleglosci[i]);
		if (wynik == 1) 
			break;
		
	}
	return wynik;
}

string namalelitery(string slowo)
{
	for (int i = 0; i < slowo.length(); i++)
	{
		slowo[i] = tolower(slowo[i]);
	}
	return slowo;
}

string usuwaniewszystkiegoconiejestmalalitera(string slowo)
{
	string alfabet{ "abcdefghijklmnopqrstuvwxyz" };
	string wynik{ "" };

	for (int i = 0; i < slowo.length(); ++i)
	{
		if (alfabet.find(slowo[i]) != string::npos)
		{
			wynik += slowo[i];
		}
	}
	return wynik;
}

char najczesciejwystepowanalitera(string slowo)
{	
	char najlitera;

	map <char,unsigned int> litery; 
	for (int i = 0;i < slowo.length();++i)
	{
		litery[slowo[i]]++;
	}
	unsigned int max = litery.begin()->second; // pobieranie wartosci pierwszego elementu z mapy
	for (const auto &litera : litery)
	{
		if (max < litera.second)
			max = litera.second;
	}

	for (const auto &litera : litery) {
		if (litera.second == max) {
			najlitera = litera.first;
			break;
		}
	}
	return najlitera;
}

vector<int> najczestszeodleglosci(const vector<int> & odleglosci)
{
	unordered_map <int, int> najczestsze;
	vector<int> najodl;
	for (size_t i = 0;i < odleglosci.size();++i)
	{
		najczestsze[odleglosci[i]]++;
	}
	int najwiekszaWartoscWystopien=najczestsze.begin()->second;
	for (auto &a : najczestsze)
	{	
		if (najwiekszaWartoscWystopien < a.second)
		{
			najwiekszaWartoscWystopien = a.second;
		}	
	}

	for (auto &a : najczestsze)
	{
		if (a.second >= (najwiekszaWartoscWystopien/2))
		{
			najodl.push_back(a.first);
		}
	}
	return najodl;
}

int atakKasiskiego(const string& zaszyfrowany)
{
	vector<int> odleglosci;
	for (int dl = 3; dl <= 6; ++dl)
	{
		unordered_map <string, int> paterny;
		for (size_t i = 0; i <= zaszyfrowany.length() - dl;++i)
		{
			string fragment = zaszyfrowany.substr(i, dl);
			if (paterny.count(fragment))
			{
				odleglosci.push_back(i - paterny[fragment]);
			}
			paterny[fragment] = i;
		}
	}

	odleglosci = najczestszeodleglosci(odleglosci);

	if (odleglosci.empty())
		return 0;
	return nwdZListy(odleglosci);
}

string encrypts(string key,const string &message)
{
	string alfabet{ "abcdefghijklmnopqrstuvwxyz" };
	string result = "";
	string mes = namalelitery(message);
	key = namalelitery(key);
	key = usuwaniewszystkiegoconiejestmalalitera(key);
	size_t nieuzywane = 0;

	for (int i = 0; i < mes.length(); i++)
	{
		if (alfabet.find(mes[i]) != string::npos)
		{
			size_t kolumnalitery = alfabet.find(key[(i - nieuzywane) % key.length()]);

			result += alfabet[(mes[i] + kolumnalitery - 97) % 26];
		}
		else
		{
			result += mes[i];
			nieuzywane++;
		}
	}
	return result;
}

string dencrypts(string key, const string& message)
{
	string alfabet{ "abcdefghijklmnopqrstuvwxyz" };
	string result = "";
	string mes = namalelitery(message);
	key = namalelitery(key);
	key = usuwaniewszystkiegoconiejestmalalitera(key);
	size_t nieuzywane = 0;

	for (int i = 0; i < mes.length(); i++)
	{
		if (alfabet.find(mes[i]) != string::npos)
		{
			size_t kolumnalitery = alfabet.find(key[(i - nieuzywane) % key.length()]);


			int odleglosc = 0;

			while (alfabet[(kolumnalitery + odleglosc) % 26] != mes[i])
			{
				odleglosc++;
			}
			result += alfabet[odleglosc];
		}
		else
		{
			result += mes[i];
			nieuzywane++;
		}
	}
	return result;
}

string breakingvigenere(string message)
{
	vector<string> ciagiznakowodpowiadajacedanejliterzezklucza;
	message = namalelitery(message);
	string tekstbezznakowspecjalnych = usuwaniewszystkiegoconiejestmalalitera(message);
	string klucz{""};
	string kluczOdE{""};
	
	int dlklucza = atakKasiskiego(tekstbezznakowspecjalnych);
	for (int i = 0;i < dlklucza;++i)
	{
		kluczOdE += "e";
	}
	
	for (int i = 0;i < dlklucza;++i)
	{
		string s{ "" };
		for (int j = 0;j < tekstbezznakowspecjalnych.length();++j)
		{
			if ((j % dlklucza) == i)
			{
				s += tekstbezznakowspecjalnych[j];
			}
		}
		ciagiznakowodpowiadajacedanejliterzezklucza.push_back(s);
	}
	
	for (int i = 0;i < dlklucza;++i)
	{
		klucz += (najczesciejwystepowanalitera(ciagiznakowodpowiadajacedanejliterzezklucza[i]));	
	}
	klucz = dencrypts(kluczOdE, klucz);
	return dencrypts(klucz, message);
}