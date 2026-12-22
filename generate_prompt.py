"""python3 generate_prompt.py dictionary.txt board.txt"""
from pathlib import Path
import string,sys
if len(sys.argv)!=3:
    sys.exit("python3 generate_prompt.py dictionary.txt board.txt")
words=Path(sys.argv[1]).read_text().split()
size,*grid,rack=Path(sys.argv[2]).read_text().splitlines()
points=Path(__file__).with_name("points.h").read_text().split("{")[1].split("}")[0].split(",")
print("""Znajdź legalny ruch o największej liczbie punktów. Przy remisie wybierz dowolne optimum.
Wiersze liczymy od góry, kolumny od lewej, od 1. H oznacza w prawo, V w dół.
Podaj początek i całe słowo główne po ruchu, z literami zastanymi. Przed nim i za nim w jego osi musi być krawędź albo wolne pole. Nie wychodź poza planszę ani nie zmieniaj zastanych liter.
Wypełnij wszystkie puste miejsca słowa płytkami z zestawu, każdą najwyżej raz. Dołóż co najmniej jedną. Zastane litery nie zużywają płytek. Znak - oznacza pusty zestaw.
Na niepustej planszy użyj istniejącej litery lub dołóż płytkę obok starej bokiem. Na pustej zakryj środek (przy parzystym wymiarze wybierz wcześniejszy z dwóch środkowych indeksów).
Słowo główne oraz każdy pełny ciąg prostopadły długości co najmniej 2 przechodzący przez nową płytkę muszą należeć do słownika. Czytaj w prawo lub w dół.
Zsumuj wartości wszystkich liter tych słów, także zastanych. Wspólną literę licz w każdym słowie. Nie licz niezmienionych słów. Przy dołożeniu jednej płytki tworzącej dwa słowa dowolne z nich może być główne.""")
print("Plansza"," x ".join(size.split()),"(wiersze x kolumny), kropki to wolne pola")
print(*grid,sep="\n")
print("Zestaw",rack)
print("Słownik",*words)
print("Punkty",*(a+"="+v.strip() for a,v in zip(string.ascii_uppercase,points)))
print("""Zwróć dokładnie jeden wiersz bez komentarza i bez formatowania Markdown.
WIERSZ KOLUMNA KIERUNEK SLOWO PUNKTY
Oddziel pola pojedynczą spacją. Użyj wielkich liter ASCII i liczb dziesiętnych od 0 do 999999 bez znaku i bez zer wiodących. Słowo ma od 2 do 31 liter. Kierunek to H lub V. Tylko gdy brak legalnego ruchu, zwróć samo PASS.""")
