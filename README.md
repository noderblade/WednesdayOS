# WednesdayOS • Polywog

Interaktywna rekonstrukcja klipu „It Is Wednesday My Dudes” autorstwa ZimoNitrome. Wszystkie okna powstają w czasie działania programu. Projekt nie emuluje procesora, sprzętu ani prawdziwego systemu Windows.

## Uruchomienie

Przy otwarciu strony i po restarcie zobaczysz BIOS, ekran Polywog oraz pasek ładowania. Po około 5,8 s pojawi się aktywny pulpit z ikonami. Chór i demonstracja uruchamiają się tylko na żądanie. **Esc** pomija rozruch. Gdy przeglądarka blokuje automatyczne odtwarzanie, opcjonalny przycisk **Enable sound** włączy dźwięk od bieżącego momentu. Rozruch zawsze toczy się dalej.

## Wersja offline

W rozpakowanej paczce lub w katalogu `build/` otwórz **WednesdayOS.html** w aktualnej przeglądarce. Plik zawiera WebAssembly, interfejs, tapetę, grafiki oraz dźwięk. Działa również bez internetu. Możesz też umieścić zawartość katalogu `dist/` na dowolnym statycznym serwerze HTTP. Pozostaw wszystkie pliki w jednym katalogu.

## Obsługa

- **Play demo** albo **F9** uruchamia pełną sekwencję od BIOS-u. Układ 460 × 344 jest skalowany do wielkości wyświetlacza z zachowaniem proporcji. Cała sekwencja trwa około 23 sekund.
- Kliknięcie żaby w oknie **My Dudes** rozpoczyna interaktywny chór od kwestii głosowej. Dwuklik ikony **My Dudes** na pulpicie przechodzi prosto do pierwszej kaskady. Na ekranie dotykowym wystarczy jedno stuknięcie. Możesz przesuwać, minimalizować i zamykać wyskakujące okna.
- **Esc** zatrzymuje demonstrację lub chór i przywraca pulpit. Na końcowym niebieskim ekranie naciśnij dowolny klawisz lub kliknij ekran. Po krótkim wygaszeniu z filmu komunikat wraca i czeka na użytkownika.
- **File → New Dude** otwiera dodatkowe okno. **View** zmienia pozę i kolor. Dwuklik tytułu maksymalizuje okno. Przeciąganie prawego dolnego narożnika zmienia rozmiar.
- **Start → Programs** daje dostęp do programów, **F1** otwiera pomoc. W zasobniku znajdziesz głośność i zegar. Przyciski **Start → Control Panel** pozwalają zmienić tło, efekty, tryb pełnoekranowy i przywrócić ikony. Pełny ekran zależy od uprawnień przeglądarki.
- **Pondamp 2004** odtwarza całość i osiem osobnych wycinków. W filmie słychać głośny krzyk. Warto ustawić głośność przed pokazem.
- **wednesday.txt** automatycznie zapisuje tekst w lokalnej pamięci przeglądarki. Użyj **File → Download .txt**, by zapisać osobny plik. W **Pond Paint** można rysować, zmieniać kolory i pędzle oraz zapisać PNG.
- **Solitaire** działa według zasad Klondike. Wskaż kartę lub stos, potem cel. Drugie kliknięcie tej samej karty wysyła ją na stos końcowy, jeśli ruch jest legalny. W **World of Frogs** używaj strzałek albo klikaj sąsiednie pola. Spacją przeczekasz turę. Dotrzyj do górnego brzegu, skacząc po liściach.
- **Recycle Bin** zarządza skrótami do wirtualnych programów. Nawet po opróżnieniu kosza można wrócić do ustawień fabrycznych ikon przez **Control Panel → Restore shortcuts**.

## Co pochodzi z materiału

Referencją jest [film w serwisie 9GAG](https://9gag.com/gag/a6DwKEq) i [publikacja ZimoNitrome](https://www.youtube.com/watch?v=Oct2xKMGOno). Oryginalną ścieżkę AAC stereo 48 kHz wyodrębniono bez rekompresji. W razie braku dekodera AAC odtwarzacz korzysta z konwersji do MP3. Krótkie efekty w trybie swobodnym generuje syntezator w WASM. Prawa do materiału źródłowego należą do jego twórców.

Na podstawie nagrania odtworzono sekwencję startu, logo, pulpit, program My Dudes, ruch kursora, niebieską i czerwoną kaskadę, pomocnika „hey”, rozszerzenie ostatniego okna i ekran błędu. Grafiki żaby i łąki wygenerowano od nowa, ikony i logo narysowano wektorowo. Program nie wyświetla klatek filmu. Obraz źródłowy jest rozmyty. Część nazw, szczegóły wyglądu i kilka tekstów odtworzono w przybliżeniu.

Programy, których działania film nie pokazuje, są autorską interpretacją ikon. Obejmuje to m.in. InFrog, Frog Club Online, Network Swamps, Froggy Explorer, My Lily Pad, World of Frogs i Pondamp. Przeglądarka korzysta z lokalnych stron frog://, rozmówca w czacie odpowiada według skryptu, a dyski i sieć są symulowane. Aplikacje nie mają dostępu do plików systemu gospodarza. Notatka, położenie ikon i ustawienia pozostają w pamięci danego profilu przeglądarki, jeśli pozwala ona zapisywać dane. Obraz i rozgrywki pozostają w pamięci bieżącej sesji.

## GitHub Pages

W repozytorium wybierz **Settings → Pages → Source → GitHub Actions**. Workflow z pliku `.github/workflows/pages.yml` kompiluje program w C, uruchamia testy modułu i publikuje zawartość katalogu `dist/` po zmianach na gałęzi `main`. Publikację można też uruchomić ręcznie w zakładce **Actions**. Ścieżki do modułu i zasobów są względne, więc projekt może działać w podkatalogu domeny.

## Budowanie

W archiwum są gotowe pliki, więc do uruchomienia nie potrzebujesz kompilatora. Do przebudowy użyto Zig 0.14.1 z wbudowanym Clang i wasm-ld, Node.js 24 i Python 3. Uruchom w rozpakowanym katalogu

```sh
./build.sh
```

Jeżeli Zig znajduje się poza PATH, podaj jego ścieżkę w zmiennej ZIG. Wyniki to `dist/os.wasm` oraz pliki HTML i ZIP w katalogu `build/`. Polecenie `node test.mjs` testuje gotowy moduł. Polecenie `python3 bundle.py` pakuje bieżącą wersję bez rekompilacji.

| Plik | Zakres |
| --- | --- |
| os.c | Okna, polecenia, menu, ustawienia, synteza próbek PCM |
| show.h | Czasy 32 okien, 8 zmian rozmiaru, BIOS, synchronizacja, chór interaktywny |
| apps.h | Programy, system plików pulpitu, playlisty, kalendarz |
| games.h | Pasjans, gra na stawie, bufor obrazu i algorytm rysowania |
| dist/host.js | Siedem importów dla WASM, DOM, Web Audio, wskaźnik, klawiatura, zapis i pobieranie |
| dist/icons.js | Wektorowe ikony i znak Polywog |
| dist/style.css | Wygląd pulpitu i skalowanie |

