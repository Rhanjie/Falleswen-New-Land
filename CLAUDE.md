# Falleswen: New Land

Izometryczny RTS (inspiracje: Stronghold, Empire Earth). C++17, SFML 2.6, Lua przez sol2, CMake.

## Zasady pracy

- Małe kroki i małe zmiany. Zmieniaj tylko to, czego dotyczy zadanie, bez refaktoryzacji przy okazji.
- Przed zmianą przeczytaj kod, którego dotyczy. Nie zgaduj nazw, sygnatur ani zachowania.
- Wyjaśniaj, dlaczego rozwiązanie działa, a nie tylko co zmienić.
- Oddzielaj fakty sprawdzone w kodzie od przypuszczeń. Nie pisz, że coś działa, jeśli tego nie uruchomiono.
- Nowe zależności tylko po uzgodnieniu, z licencją pozwalającą na sprzedaż gry.

## Kod

- Klasy `PascalCase`, metody, pola i zmienne `camelCase`, wcięcia 4 spacje. W starszych plikach trzymaj się ich stylu.
- Nowy kod: `std::unique_ptr` dla właściciela obiektu, bez nowego `new` i `delete`.
- Kod ma się kompilować na MSVC i GCC. Dołączaj nagłówki, których używasz, i pilnuj wielkości liter w ścieżkach.
- Stan gry, SFML i Lua tylko w głównym wątku.
- Komentarz tylko wtedy, gdy nazwa nie wystarcza.

## Git

- `master`: stabilne wydania. `development`: gałąź integracyjna, zmiany wchodzą przez PR.
- Gałęzie robocze od `development`: `feature/...`, `fix/...`, `refactor/...`, kebab-case po angielsku.
- Commity po angielsku, jedno krótkie zdanie w trybie rozkazującym, bez kropki na końcu.
- Bez `--force`, `reset --hard` i `clean -fd` bez zgody właściciela.

## Mapa kodu (`source/`)

| Katalog | Rola |
|---|---|
| `main.cpp`, `GameManager` | Start i pętla gry, przełączanie scen |
| `stages/` | Sceny: menu i rozgrywka |
| `maps/` | Mapa, generator, kafle, rysowanie |
| `maps/objects/` | Obiekty, budynki, rośliny, ludzie |
| `maps/objects/people/tasks/` | Zadania jednostek (idź, zbieraj, czekaj) |
| `players/` | Dane gracza, wróg, obsługa myszy |
| `utilities/pathfinding/` | Algorytmy za `IPathfinding`, wybór w `PathfindingMediator` |
| `utilities/graphics/ResourceManager` | Tekstury i skrypty Lua |
| `userInterface/` | Własna biblioteka UI (immediate mode) |
| `gui/hud/` | HUD, minimapa, badania |

Definicje obiektów w Lua: `assets/scripts/resources/`.

## Pułapki

- `master` startuje w trybie testu pathfindingu, z pominięciem menu.
- `Logger::error` niczego nie wypisuje, więc błędy Lua są niewidoczne.
- Ścieżki do assetów zależą od katalogu uruchomienia.
- `MapObject::getTiledSize()` zwraca zły rozmiar.

Usuń wpis, gdy problem zniknie.
