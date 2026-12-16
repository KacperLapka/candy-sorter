# Candy Sorter

Sorter cukierków na **RP2040**. Kolor cukierka mierzy sensor widmowy **AMS AS7262** podłączony po **I2C**. Sterowanie realizują **dwa serwa:** serwo **360°** (podawanie) i serwo **180°** (kierowanie do pojemnika). Firmware w **frameworku Arduino**.

> **Status:** repozytorium zawiera tylko specyfikację MVP. Firmware i mechanika jeszcze nie istnieją.
>
> Dokument opisuje, **co** projekt robi i **z czego** się składa: założenia projektu i informacje o użytych bibliotekach.

---

## 1. Dane projektu

| Element | Wartość |
|---|---|
| Mikrokontroler | RP2040 |
| Sensor | AMS AS7262 — 6 kanałów widzialnych, I2C (`0x49`), wbudowana dioda LED |
| Aktuatory | serwo 360° (obrót ciągły, podawanie), serwo 180° (pozycyjne, kierowanie) |
| Framework | Arduino, core arduino-pico (Earle Philhower) |
| Zasilanie logiki | 3.3 V |
| Zasilanie serw | 5 V, osobna szyna |

### Rola serw

- **Serwo 360° — podawanie.** Obrót ciągły, bez kontroli pozycji: cykl podania to obrót przez zadany czas, potem stop.
- **Serwo 180° — kierowanie.** Ustawia tor tak, żeby cukierek trafił do pojemnika przypisanego rozpoznanej klasie.

---

## 2. Co robi MVP

Jeden cukierek na raz. Urządzenie ma rozpoznać kolor cukierka i odłożyć go do pojemnika przypisanego tej klasie.

```
krok 1:  RP2040 ──▶ serwo 360° ──▶ cukierek ląduje w strefie pomiaru
krok 2:  AS7262 ──I2C──▶ RP2040 ──▶ odczyt koloru
krok 3:  RP2040 ──▶ serwo 180° ──▶ cukierek spada do wybranego pojemnika
```

Cykl pracy:

1. Serwo 360° podaje cukierek w pole widzenia AS7262 i zatrzymuje się.
2. Sensor mierzy 6 kanałów widzialnych: V, B, G, Y, O, R (450–650 nm).
3. RP2040 rozpoznaje kolor cukierka.
4. Serwo 180° ustawia tor na pojemnik tej klasy, cukierek spada do pojemnika.
5. Powrót do stanu początkowego, kolejny cukierek.

---

## 3. Zakres MVP

**W zakresie**

- Rozpoznawanie koloru cukierka na podstawie 6 kanałów AS7262.
- Wykrywanie braku cukierka w polu pomiarowym i ponowna próba.
- Failsafe: błąd I2C lub zbyt długi cykl → serwa zatrzymane, sygnalizacja na wbudowanej diodzie Pico.

**Poza zakresem**

- Ekran, panel, WiFi, logowanie do pliku.

---

## 4. Biblioteki

| Biblioteka | Źródło | Rola |
|---|---|---|
| `Wire` | wbudowana w core Arduino | magistrala I2C do AS7262 |
| `Servo` | wbudowana w arduino-pico | sterowanie oboma serwami |
| `SparkFun_AS726X_Arduino_Library` | [repozytorium SparkFun](https://github.com/sparkfun/SparkFun_AS726X_Arduino_Library) | obsługa AS7262 — **opcjonalna**, jeśli piszemy własny driver |

### `Wire`

Standardowa biblioteka I2C frameworku Arduino. Dla AS7262 wystarczy 100 kHz — sensor nie potrzebuje trybu szybkiego.

### `Servo`

Biblioteka wbudowana w core arduino-pico. Źródło: [dokumentacja arduino-pico, Servo Library](https://arduino-pico.readthedocs.io/en/latest/servo.html). Steruje impulsami z maszyny stanu **PIO**, a nie z sprzętowych slice PWM, więc pin serwa jest dowolny. Obsługuje **do 8 serw** równolegle, domyślne szerokości impulsu to **540–2400 µs**.

Udostępnia standardowe API Arduino: `attach`, `write` dla kąta 0–180°, `writeMicroseconds` dla sterowania bezpośredniego, `detach`. **`write` nadaje się tylko do serwa 180°** — serwo 360° nie ma pozycji, więc steruje się nim przez szerokość impulsu, gdzie ok. 1500 µs oznacza stop, a odchyłka w dół lub w górę daje obrót w jedną lub drugą stronę.

### `SparkFun_AS726X_Arduino_Library`

Biblioteka producenta sensora. Ukrywa protokół komunikacji z AS7262 za klasą `AS726X` — to jej główna wartość, bo sam protokół jest najbardziej awariogennym miejscem własnego drivera.

Co udostępnia:

- **Inicjalizację** z wyborem portu I2C, wzmocnienia i trybu pomiaru. Domyślnie: wzmocnienie 64×, tryb one-shot wszystkich kanałów, czas integracji 50 (140 ms). Sprawdza przy tym typ układu i zwraca błąd, jeśli sensor nie odpowiada.
- **Odczyt 6 kanałów** jako wartości surowe (liczby całkowite) albo skalibrowane fabrycznie (liczby zmiennoprzecinkowe).
- **Konfigurację pomiaru** — wzmocnienie (1×, 3.7×, 16×, 64×), czas integracji (2.8–714 ms) i tryb: ciągły dla połowy kanałów, ciągły dla wszystkich albo one-shot dla wszystkich.
- **Sterowanie wbudowaną diodą LED.**
- **Diagnostykę** — temperatura układu, wersja sprzętowa, soft reset.

Do rozpoznania koloru potrzebne są **wszystkie sześć kanałów**; w trybach obejmujących wszystkie kanały czas między kolejnymi odczytami jest podwójny (przy ustawieniu 50 mija 280 ms zamiast 140 ms), co wpływa na czas cyklu.

---

## 5. Kryteria akceptacji

| # | Kryterium | Metoda weryfikacji |
|---|---|---|
| 1 | `0x49` widoczny na I2C, sensor odpowiada jako AS7262 | skan magistrali I2C |
| 2 | Rozpoznawanie kolorów z trafnością ≥ 80% na 50 cukierkach | przebieg testowy, liczenie ręczne |
| 3 | Cykl ≤ 5 s, przepustowość ≥ 10 szt./min | stoper, 100 cukierków |
| 4 | Brak cukierka nie blokuje pracy (ponowna próba, potem zatrzymanie) | test z pustym wejściem |
| 5 | 15 min pracy ciągłej bez zawieszenia | przebieg 300+ cukierków |
| 6 | Błąd I2C zatrzymuje serwa | odpięcie SDA w trakcie pracy |
| 7 | Napięcie na szynie serw nie spada poniżej 4.5 V przy ruchu obu serw | oscyloskop/multimetr |

Progi 80% i 20 szt./min to propozycja autora dokumentu, nie wymaganie projektu.

---

## 6. Kamienie milowe

| M | Zakres | Definition of done |
|---|---|---|
| M0 | Sprzęt, zasilanie, I2C | skan magistrali widzi `0x49`, sensor odpowiada jako AS7262 |
| M1 | Serwa niezależnie od czujnika | 180° ustawia się w kolejnych pozycjach, 360° kręci w obie strony i staje |
| M2 | Podawanie pojedynczych cukierków | 20 podań pod rząd, za każdym razem dokładnie jeden cukierek |
| M3 | Pomiar koloru | stabilne odczyty 6 kanałów, rozróżnialne między kolorami cukierków |
| M4 | Pętla zamknięta | spełnione wszystkie kryteria z sekcji 5 |

M0–M2 nie wymagają działającego sensora i powinny iść pierwsze.
