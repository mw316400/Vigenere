#ifndef vig_h
#define vig_h
#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <unordered_map>
#include <vector>
using namespace std;

/** funkcja odczytujaca parametry programu. S¹ one podane w postaci przelacznikow:
 * -i input nazwa pliku wejsciowego
 * -o output nazwa pliku wyjsciowego
 * Przelaczniki moga byc podane w dowolnej kolejnosci.
 * @param  ile liczba parametrow przy uruchomieniu programu
 * @param  params tablica wskaznikow na lancuchy uzytych przy uruchomienieu programu
 * @param  in parametr wyjsciowy, do ktorego zostanie zapisana odczytana nazwa pliku wejsciowego
 * @param  out parameter wyjsciowy, do ktorego zostanie zapisana odczytana nazwa pliku  wyjsciowego
 * @param  key parametr wyjsciowy, do ktorego zostanie zapisana odczytana nazwa pliku przechowywujaca klucze 
 * @param  wybor parametr wyjsciowy, do ktorego zostanie zapisany wybor dzialania na plikach
 * @return true, jesli wszystkie parametry zostaly poprawnie odczytane, w przeciwnym wypadku false
 */
bool odczyt_param(int ile, const char** params, string& in, string& out, string& key, string& wybor);

/**Funkcja otwiera plik o nazwie in i wczytuje go do zmiennej. 
* @params pelna nazwa pliku
* @return odczytany plik
*/
string odczytaj_plik(const string& in);

/**Funkcja zapisuje ciag liter do pliku
* @params pelna nazwa pliku
* @params to co zapisujesz do pliku
*/
void zapisz_plik(const string& out, const string& zapisdopliku);

/** Funkcja wypisuj¹ca pomoc dla uzytkownika: instrukcja obs³ugi programu, czyli opis wszystkich mozliwych przelacznikow.
*/
void help();

/** Funkcja oblicza najwiekszy wspolny dzielnik dwoch liczb
* @params pierwsza liczba
* @params droga liczba
* @return NWD z 2 liczb
*/
int nwd(int a,int b);

/**Funkcja znajduje NWD ze zbioru liczb
* @params zbior liczb
* @return NWD zbioru liczb
*/
int nwdZListy(const vector<int>& odleglosci);

/** Funkcja zmienia wszystkie litery w danym stringu na male
* @params ciag znakow ktory zmieniamy na male litery
* @return tekst zamieniony na male litery
*/
string namalelitery(string slowo);

/** Funkcja usuwa wszystkie znaki nie bedace malymi literami
* @params ciag znakow z ktorego usuwamy wszystko co nie jest mala litera
* @return tekst mogacy posiadac jedynie male litery
*/
string usuwaniewszystkiegoconiejestmalalitera(string slowo);

/** Funkcja podaje najczesciej wystepowana litere w tekscie
* @params ciag znakow z ktorego pobieramy najczesciej wystepujaca litere
* @return najczesciej wystepowana litera
*/
char najczesciejwystepowanalitera(string slowo);

/** Funkcja podaje najczesciej wystepujace liczby z podanego zbioru (uzaleznione jest to od najczesciej podawanej liczby, podaje wszystkie liczby ktore sa wieksze od polowy wartosci tej liczby)
* @params zbior liczb
* @return najczesciej wystepujace liczby z podanego zbioru
*/
vector<int> najczestszeodleglosci(const vector<int>& odleglosci);

/**Funkcja sprawdza jaka potencjalnie moze byc dlugosc klucza
* @params zaszyfrowany ciag znakow szyfrem Vigenera
* @return potencjalna dlugosc klucza
*/
int atakKasiskiego(const string& zaszyfrowany);

/** Funkcja szyfruje tekst sposobem Vigenera
* @params klucz do naszego szyfru
* @params wiadomosc do zaszyfrowania
* @return zaszyfrowana wiadomosc
*/
string encrypts(string key, const string& message);

/** Funkcja desyfruje tekst zaszyfrowany sposobem Vigenera 
* @params klucz do naszego szyfru
* @params wiadomosc do odszyfrowania
* @return odszyfrowana wiadomosc
*/
string dencrypts(string key, const string& message);

/** Funkcja znajduje tekst ktory zostal wczesniej zaszyfrowany sposobem Vigenera
* @params slowo zaszyfrowane sposobem Vigenera
* @return odszyfrowana wiadomosc
*/
string breakingvigenere(string message);

#endif vig_h