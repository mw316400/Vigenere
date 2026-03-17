#include "vig.h"

int main(int argc,const char** argv)
{
	string in = "";
	string out = "";
	string key = "";
	string wybor = "";
	
	bool ok = odczyt_param(argc, argv, in, out,key,wybor);
	if (!ok)
	{
		help();
		exit(1);
	}
	string mes = odczytaj_plik(in);
	if (wybor == "--en")
	{ 

		string klucz=odczytaj_plik(key);
		zapisz_plik(out, encrypts(klucz, mes));
		
	}
	else if (wybor == "--de")
	{
		string klucz = odczytaj_plik(key);
		zapisz_plik(out, dencrypts(klucz, mes));
	}
	else if (wybor == "--br")
	{
		zapisz_plik(out, breakingvigenere(mes));
	}
	return 0;
}			