# Niro

Prosta gra RPG w C++17, którą robię, żeby uczyć się C++, OOP i tego, jak układa się większy projekt. To nadal prototyp, ale oprócz wersji konsolowej ma już też pierwszą prezentację graficzną w SFML.

A small RPG in C++17 that I'm making to learn C++, OOP and how to organize a larger project. It's still a prototype, but it now has both a console version and a first graphical presentation in SFML.

---

## Co już działa / What's working

### Polski

- `Niro` — konsolowy program pokazujący podstawową walkę.
- `NiroPresentation` — mała leśna mapa z graczem i goblinem.
- Ruch klawiszami, kolizje z mapą i kamera podążająca za graczem.
- Paski HP gracza i potwora.
- Okna Inventory i Equipment, opis przedmiotu po najechaniu myszką oraz zakładanie i zdejmowanie Miecza Otchłani.
- Panel aktualnych statystyk postaci.
- Walka z goblinem przez `GameController`, kiedy gracz podejdzie wystarczająco blisko.

### English

- `Niro` — a console program showing basic combat.
- `NiroPresentation` — a small forest map with the player and a goblin.
- Keyboard movement, map collisions and a camera that follows the player.
- HP bars for the player and the monster.
- Inventory and Equipment panels, item tooltips, and equipping or unequipping the Abyss Sword.
- A panel with the character's current stats.
- Combat with the goblin through `GameController` when the player gets close enough.

---

## Sterowanie / Controls

| Klawisz / Key | Działanie / Action |
| --- | --- |
| `WASD` lub strzałki / arrows | Ruch / Move |
| `E` | Walka z goblinem w pobliżu / Fight the nearby goblin |
| `I` | Pokaż lub schowaj Inventory / Toggle Inventory |
| `C` | Pokaż lub schowaj Equipment / Toggle Equipment |
| `T` | Pokaż lub schowaj statystyki / Toggle character stats |
| `Esc` | Zamknij grę / Quit |

Kliknij miecz w Inventory, żeby go założyć. Kliknij zajęty slot Weapon w Equipment, żeby go zdjąć. Najedź na przedmiot, żeby zobaczyć jego opis.

Click the sword in Inventory to equip it. Click the occupied Weapon slot in Equipment to unequip it. Hover over an item to see its description.

---

## Struktura projektu / Project structure

```text
NIRO/
├── main.cpp                # Start wersji konsolowej
├── CMakeLists.txt
├── apps/
│   └── presentation/        # Start graficznej wersji
├── include/                 # Nagłówki Core i Presentation
├── src/
│   ├── Characters/
│   ├── Classes/
│   ├── Combat/
│   ├── Core/
│   ├── Database/
│   ├── Game/
│   ├── Inventory/
│   ├── Items/
│   ├── Monsters/
│   └── Presentation/        # Kamera, mapa, UI i rysowanie
├── Assets/                  # Grafiki, ikony i pozostałe assety
├── data/                    # JSON z definicjami gry
└── tests/                   # Testy GoogleTest
```

Warstwa `Core` nie zależy od SFML. `NiroPresentation` korzysta z istniejących klas gry i odpowiada za ich pokazanie na ekranie.

`Core` does not depend on SFML. `NiroPresentation` uses the existing game classes and draws them on screen.

Grafiki postaci, potwora, mapy, przedmiotów i ikona programu są wygenerowane z pomocą AI. Z pomocą AI powstała też część kodu prezentacji, w tym rysowanie mapy i elementów UI.

The character, monster, map and item artwork, along with the application icon, are AI-generated. Some presentation code, including map and UI drawing, was also created with AI assistance.

---

## Wymagania / Requirements

- CMake 3.16 lub nowszy / CMake 3.16 or newer.
- Kompilator z obsługą C++17: MSVC, MinGW-w64, GCC albo Clang / A C++17 compiler: MSVC, MinGW-w64, GCC or Clang.
- Git.
- Internet przy pierwszej konfiguracji projektu. CMake pobiera wtedy SFML 3.0.2, nlohmann-json 3.12.0 i GoogleTest 1.18.0 przez `FetchContent` / Internet for the first configure. CMake downloads SFML 3.0.2, nlohmann-json 3.12.0 and GoogleTest 1.18.0 through `FetchContent`.

Nie musisz osobno instalować SFML ani GoogleTest. Do uruchomienia aktualnego prototypu nie jest potrzebna baza PostgreSQL.

You don't need to install SFML or GoogleTest separately. The current prototype does not require PostgreSQL.

---

## Budowanie i uruchamianie / Build and run

Polecenia uruchom w katalogu głównym repozytorium.

Run these commands from the repository root.

### Graficzny prototyp / Graphical prototype

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --target NiroPresentation
```

Windows (Ninja lub MinGW):

```powershell
.\build\NiroPresentation.exe
```

Visual Studio:

```powershell
.\build\Release\NiroPresentation.exe
```

Linux lub macOS / Linux or macOS:

```sh
./build/NiroPresentation
```

### Wersja konsolowa / Console version

```sh
cmake --build build --target Niro --config Release
```

Uruchom z katalogu głównego projektu / Run it from the project root:

```powershell
.\build\Niro.exe
```

Przy generatorze Visual Studio / With the Visual Studio generator:

```powershell
.\build\Release\Niro.exe
```

Na Linuxie lub macOS / On Linux or macOS:

```sh
./build/Niro
```

### Testy / Tests

```sh
cmake --build build --target NiroTests --config Release
ctest --test-dir build -C Release --output-on-failure
```

Przy budowaniu całego projektu (`cmake --build build`) CMake buduje też testy i uruchamia je przez target `run_tests`.

Building the whole project with `cmake --build build` also builds the tests and runs them through the `run_tests` target.

---

## Czego używam / What I use

- C++17, OOP i STL.
- `std::vector`, `std::unique_ptr`, referencje i wyjątki / references and exceptions.
- CMake, SFML 3, nlohmann-json i GoogleTest.
- Git / GitHub.
