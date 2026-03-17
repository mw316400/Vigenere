# Vigenère Cipher Tool – Readme

## Opis

Program umożliwia szyfrowanie, deszyfrowanie oraz łamanie szyfru Vigenère'a.
Działa z plikami tekstowymi i wymaga podania odpowiednich parametrów w wierszu poleceń.

## Plik wykonywalny

Nazwa pliku: `Vigenere.exe`

## Wymagania

- Wszystkie pliki wejściowe muszą znajdować się **w tym samym folderze** co `Vigenere.exe`
- System operacyjny: Windows

## Uruchomienie

Otwórz terminal i przejdź do miejsca gdzie znajduje się  `Vigenere.exe`.

## Składnia

Vigenere.exe --en -i plik_wejściowy.txt -o plik_wyjściowy.txt -k plik_z_kluczem.txt
Vigenere.exe --de -i plik_wejściowy.txt -o plik_wyjściowy.txt -k plik_z_kluczem.txt
Vigenere.exe --br -i plik_wejściowy.txt -o plik_wyjściowy.txt

## Parametry

| Parametr | Opis |
|----------|------|
| `--en` | Szyfrowanie |
| `--de` | Deszyfrowanie |
| `--br` | Łamanie szyfru |
| `-i` | Plik wejściowy z wiadomością |
| `-o` | Plik wyjściowy, do którego zostanie zapisany wynik |
| `-k` | Plik z kluczem (wymagany przy `--en` i `--de`) |

## Przykłady

### Szyfrowanie 

Vigenere.exe --en -i jawna.txt -o szyfr.txt -k klucz.txt

### Deszyfrowanie

Vigenere.exe --de -i szyfr.txt -o odszyfrowane.txt -k klucz.txt

### Łamanie szyfru

Vigenere.exe --br -i szyfr.txt -o zlamane.txt

## Uwagi

- Możesz podawać **tylko nazwy plików** (jeśli są w tym samym folderze co `Vigenere.exe`)
- Klucz w pliku `klucz.txt` powinien być tekstem (np. `blorpy`)
- Program automatycznie konwertuje wszystkie litery na małe i usuwa znaki niebędące literami
- Szyfrowanie i deszyfrowanie zachowuje oryginalne znaki specjalne (np. spacje, przecinki)

## Przykładowe pliki

- `jawna.txt` – tekst do zaszyfrowania
- `szyfr.txt` – tekst zaszyfrowany
- `klucz.txt` – plik z kluczem (np. `blorpy`)
- `zlamane.txt` – wynik łamania szyfru

## Informacje o projekcie

Projekt został wykonany na zaliczenie przedmiotu Podstawy Porgramowania Komputerów – implementacja szyfru Vigenère'a w języku C++.

## Autor 

Michał Wiączkowski