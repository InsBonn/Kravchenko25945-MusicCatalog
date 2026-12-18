# MusicCatalog

Каталог музыкальных произведений на C++17. Программа хранит исполнителей, треки,
альбомы и плейлисты, показывает их, считает длительности и сохраняет всё в текстовый
файл. Репозиторий состоит из библиотеки `music_core`, консольной программы и окна на
Qt5, которое собирается отдельно и не мешает остальному, если Qt в системе нет.

## Сборка и запуск

Нужны CMake 3.14 или новее и компилятор с C++17. Для тестов требуется GoogleTest:
если пакета в системе не окажется, CMake скачает его сам при конфигурации. Окно
дополнительно просит Qt5 Widgets.

### Linux и macOS

```sh
cmake -S . -B build
cmake --build build -j

./build/src/music_app                        # демо-данные
./build/src/music_app docs/data/sample_catalog.txt
./build/src/music_app docs/data/sample_catalog.txt out.txt   # чтение и запись
./build/src/gui/music_gui                    # окно
```

### Windows (MSVC)

Нужны Visual Studio Build Tools (или Visual Studio) с рабочей нагрузкой
«Разработка классических приложений на C++». Из «Developer PowerShell for VS»

Для окна нужен Qt5, собранный под MSVC, например `C:\Qt\5.15.2\msvc2019_64`

Важно: путь и к проекту, и к каталогу сборки должен быть без кириллицы

Из PowerShell в корне проекта:

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/5.15.2/msvc2019_64"
cmake --build build -j
```

`CMAKE_PREFIX_PATH` указывает, где установлен Qt5; если он лежит в другом месте,
подставьте свой путь. Без Qt консольная программа и тесты всё равно соберутся,
а окно будет пропущено с предупреждением `Qt5 Widgets not found`.

```powershell
.\build\src\Debug\music_app.exe                        # демо-данные
.\build\src\Debug\music_app.exe docs\data\sample_catalog.txt
.\build\src\Debug\music_app.exe docs\data\sample_catalog.txt out.txt   # чтение и запись
```

Окно (собирается, когда найден Qt5). Перед первым запуском разложите DLL Qt рядом
с exe:

```powershell
& "C:\Qt\5.15.2\msvc2019_64\bin\windeployqt.exe" ".\build\src\gui\Debug\music_gui.exe"
.\build\src\gui\Debug\music_gui.exe
```

Для Release-сборки: `cmake --build build --config Release -j`, тогда exe появятся в
`build\src\Release\` и `build\src\gui\Release\`.

Окно хранит каталог в файле `catalog.txt` рядом с исполняемым файлом: при старте
читает его, при закрытии записывает обратно. Если файла нет, окно создаёт демо-данные
и сохраняет их при выходе. Консольная программа читает файл из первого аргумента и,
если указан второй, пишет результат туда, оставляя исходный файл нетронутым.

Библиотека собирается с `-Wall -Wextra -Werror`, под MSVC используются `/W4 /WX /utf-8`.
Опции CMake: `MUSIC_BUILD_TESTS` и `MUSIC_BUILD_GUI` включены по умолчанию,
`MUSIC_ENABLE_COVERAGE` выключена и включает gcov.

## Тесты

Linux и macOS:

```sh
ctest --test-dir build --output-on-failure
```

Windows:

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

61 тест GoogleTest покрывает модель, репозиторий, запросы каталога, фабрики и загрузку
файла: проверяются границы полей, копирование и перемещение, разбор битых строк и
ссылки на отсутствующие объекты. Покрытие строк библиотеки 98.0%, отчёт собирается
через gcov:

```sh
sh tools/coverage.sh     # пересборка, прогон тестов, docs/coverage_report.md
```

Считаются только строки `music_core`, попавшие в объектные файлы, код GoogleTest в
отчёт не входит.

| Файл | Покрыто строк | Всего строк | Покрытие |
|---|---|---|---|
| src/catalog/catalog.cpp | 70 | 74 | 94.6% |
| src/common/errors.cpp | 9 | 9 | 100.0% |
| src/common/types.cpp | 29 | 30 | 96.7% |
| src/factory/catalog_loader.cpp | 123 | 124 | 99.2% |
| src/factory/entity_factory.cpp | 54 | 54 | 100.0% |
| src/include/music/catalog/catalog.h | 5 | 5 | 100.0% |
| src/include/music/model/album.h | 1 | 1 | 100.0% |
| src/include/music/model/entity.h | 5 | 5 | 100.0% |
| src/include/music/model/playlist.h | 1 | 1 | 100.0% |
| src/include/music/model/track.h | 1 | 1 | 100.0% |
| src/include/music/repo/repository.h | 34 | 39 | 87.2% |
| src/model/album.cpp | 48 | 48 | 100.0% |
| src/model/entity.cpp | 26 | 27 | 96.3% |
| src/model/person.cpp | 52 | 52 | 100.0% |
| src/model/playlist.cpp | 42 | 42 | 100.0% |
| src/model/track.cpp | 87 | 87 | 100.0% |

Итого по библиотеке: 98.0%, 587 из 599 строк.

## Документация

HTML-документация собирается Doxygen из `docs/Doxyfile`:

```bash
doxygen docs/Doxyfile            # результат: docs/html/index.html
xdg-open docs/html/index.html    # открыть в браузере
```

Нужны `doxygen` (проверено на 1.9.5) и `graphviz`: утилита `dot` рисует диаграммы
классов, в `Doxyfile` включён `HAVE_DOT = YES`. Каталог `docs/html` в репозиторий не
попадает — он исключён через `.git/info/exclude`, поэтому документацию собирают
локально.

## Устройство

Всё содержимое библиотеки лежит в `namespace music`, поэтому имена классов в коде и в
документации совпадают.

**Сущности.** Начинаются с `Entity`. Это базовый класс с идентификатором и
нормализованным названием, и он абстрактный: `describe()` и `kind()` объявлены чисто
виртуальными, так что каждый наследник сам решает, как себя печатать. От `Entity`
наследуются `Track`, `Album`, `Playlist` и ветка людей `Person -> Artist`, `Person -> User`.
`Curator` бывает и исполнителем, и пользователем сразу, поэтому `Person` подключён
виртуально: у объекта остаётся одна общая часть, один идентификатор и одно имя.

**Владение.** Видно на треке. Альбом хранит `std::shared_ptr<Track>`, потому что треки
живут в каталоге и принадлежат ему, а плейлист складывает значения `PlaylistItem`, то
есть собственные копии названия и длительности. Копирование и перемещение трека
написаны вручную и переносят все поля, включая счётчик прослушиваний.

**Хранение.** За него отвечает `Repository<T>`. Внутри лежит `std::vector` с объектами и
`std::map` из идентификатора в позицию, поэтому поиск по номеру не перебирает список.
Добавление держит объект и индекс согласованными даже если память под индекс
закончилась.

**Каталог.** Сверху стоит `Catalog`: четыре репозитория и набор запросов вроде треков
исполнителя, треков длиннее заданного времени, сортировки по названию и количества по
жанру. Когда объект приходит из файла, каталог раскладывает его по нужному репозиторию
через `dynamic_pointer_cast`.

**Файл.** Читает и пишет `CatalogLoader`, а объекты из строк создают наследники
`EntityFactory`, то есть используется фабричный метод. Ссылки между альбомами,
плейлистами и треками применяются после чтения всего файла, чтобы порядок строк в файле
не имел значения.

**Ошибки.** Разделены по смыслу: `CatalogError` как общее исключение, `ValidationError`
для неверных данных и `NotFoundError` для отсутствующих объектов.

## Принципы ООП

**Инкапсуляция.** Поля закрыты, снаружи доступны только методы. Проверки живут в
сеттерах: `Entity::set_title` не даст сохранить пустое название, `User` отвергает логин
с пробелом, `Track::set_duration` держит диапазон от 1 до 86400 секунд. Файлы:
`src/include/music/model/`.

**Наследование.** `Entity` служит базой для `Track`, `Album` и `Playlist`, а также для
ветки людей: `Person` даёт начало `Artist` и `User`, `Curator` наследует оба сразу.
Файлы: `src/include/music/model/person.h`, `track.h`, `album.h`, `playlist.h`.

**Полиморфизм.** `describe()` и `kind()` объявлены в `Entity` чисто виртуальными, и
вызов идёт через указатель на базу. `Catalog::add_entity` раскладывает объект по
нужному репозиторию через `dynamic_pointer_cast`, а `operator<<` печатает любую
сущность через `Entity`, не зная её настоящий тип. Файлы: `src/model/entity.cpp`,
`src/catalog/catalog.cpp`.

## Паттерн

Используется **фабричный метод**. Абстрактный `EntityFactory` объявляет `make()`, а
`TrackFactory`, `ArtistFactory`, `AlbumFactory` и `PlaylistFactory` решают, какой объект
собрать из строки файла. `CatalogLoader` вызывает их при чтении, поэтому новый тип
записи добавляется новой фабрикой, без правки загрузчика. Файлы:
`src/include/music/factory/entity_factory.h`, `src/factory/entity_factory.cpp`.

## Формат файла

Формат текстовый, одна строка на объект, поля разделяются `;`, строки с `#`
пропускаются при чтении. Такой файл удобно править руками и смотреть глазами.

```
artist;ID;имя;страна
track;ID;название;artist_id;длительность_в_секундах;год;жанр;число_прослушиваний
album;ID;название;artist_id;год
playlist;ID;название;owner_id
albumtrack;album_id;track_id
item;playlist_id;track_id;название;длительность
```

Пример лежит в `docs/data/sample_catalog.txt`.
