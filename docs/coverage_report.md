# Отчёт по покрытию тестами

Сборка с `-DMUSIC_ENABLE_COVERAGE=ON`, тесты запущены через `ctest`.
Считаны только строки библиотеки `music_core`, попавшие в объектные файлы; код GoogleTest не входит.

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

**Итого по библиотеке: 98.0% (587 из 599 строк).**
