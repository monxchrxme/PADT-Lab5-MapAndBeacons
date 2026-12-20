# Полиморфные абстрактные типы данных (Лабораторная работа №5 - MapAndBeacons)

## Сборка и запуск

Нужны Git, CMake 3.20 или новее и компилятор с поддержкой C++23. На macOS установите инструменты командной строки Xcode, на Windows — Visual Studio с компонентом «Разработка классических приложений на C++», на Linux — GCC или Clang.

При первой конфигурации нужен доступ к GitHub. CMake через FetchContent загрузит [последовательности из Lab2](https://github.com/monxchrxme/PADT-Lab2-Sequences), а для графического приложения — SFML, Dear ImGui и ImGui-SFML. Для тестов автоматически загрузится GoogleTest. На Debian и Ubuntu для графики дополнительно нужны системные библиотеки.

```bash
sudo apt install libx11-dev libxrandr-dev libxcursor-dev libudev-dev libgl1-mesa-dev libfreetype-dev pkg-config
```

### Сборка из чистого клона

Если репозиторий уже есть, перейдите в его корень и начните с команды `cmake -S`. После смены ОС или компилятора используйте новый каталог сборки.

```bash
git clone https://github.com/monxchrxme/PADT-Lab5-MapAndBeacons.git
cd PADT-Lab5-MapAndBeacons
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

Запускайте приложение из каталога, где хотите хранить сохранение мира `world_save.bin` и настройки окон `imgui.ini`. При создании нового мира прежнее сохранение в этом каталоге удаляется.

| Генератор CMake | Команда запуска из корня проекта |
| --- | --- |
| Makefiles или Ninja на macOS и Linux | `./build/app/GeoLocationApp` |
| Xcode на macOS | `./build/app/Release/GeoLocationApp` |
| Visual Studio на Windows | `.\build\app\Release\GeoLocationApp.exe` |
| Ninja на Windows | `.\build\app\GeoLocationApp.exe` |

Шрифт Roboto Medium с кириллицей встраивается в приложение из исходников Dear ImGui. При распространении бинарного файла приложите [лицензию шрифта Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0.txt).

### Тесты

```bash
ctest --test-dir build -C Release --output-on-failure
```

Чтобы проверить генерацию карты и определение координат без графических зависимостей, укажите `-DPADT_BUILD_GUI=OFF` при конфигурации. Чтобы исключить тесты и загрузку GoogleTest, укажите `-DBUILD_TESTING=OFF`.

### Подключение как библиотеки

В CMake-проекте с поддержкой C++23 добавьте следующий фрагмент после объявления цели `my_app`.

```cmake
include(FetchContent)
FetchContent_Declare(padt_lab5
    GIT_REPOSITORY https://github.com/monxchrxme/PADT-Lab5-MapAndBeacons.git
    GIT_TAG main
)
FetchContent_MakeAvailable(padt_lab5)
target_link_libraries(my_app PRIVATE PADT::EnvironmentMap PADT::NavigationBeacons)
```

Можно подключить только один из двух модулей. Заголовки `EnvironmentManager.hpp` и `Navigator.hpp` доступны через соответствующие цели. Lab2 подключается автоматически. Вложенная сборка исключает приложение, графику и тесты.

Для воспроизводимой сборки замените `main` полным хешем коммита Lab5. Чтобы использовать локальную Lab2, укажите при конфигурации `-DFETCHCONTENT_SOURCE_DIR_PADT_LAB2=/путь/к/Lab2` с абсолютным путём к корню её репозитория.

## Структура проекта

```
.
├── app/
│   ├── CMakeLists.txt
│   └── main.cpp                          # Точка входа в приложение
├── core/                                 # Ядро системы и общие утилиты
│   ├── include/
│   │   ├── exceptions/                   # Кастомные исключения
│   │   │   ├── EnvironmentExceptions.hpp
│   │   │   └── NavigationExceptions.hpp
│   │   ├── physics/                      # Физика радиоволн и обработка сигналов
│   │   │   ├── RadioPhysics.hpp
│   │   │   └── SignalProcessor.hpp
│   │   ├── IEnvironment.hpp              # Интерфейсы карты
│   │   ├── INavigator.hpp                # Интерфейсы навигатора
│   │   ├── MathUtils.hpp                 # Вспомогательные математические функции
│   │   └── Structures.hpp                # Общие структуры данных
│   └── CMakeLists.txt
├── cmake/
│   └── Gui.cmake                         # Загрузка графических библиотек
├── modules/                              # Основные функциональные модули
│   ├── environment_map/                  # Модуль карты окружения
│   │   ├── include/
│   │   │   ├── Chunk.hpp                 # Логика чанков карты
│   │   │   └── EnvironmentManager.hpp
│   │   ├── src/
│   │   │   ├── Chunk.cpp
│   │   │   └── EnvironmentManager.cpp
│   │   └── CMakeLists.txt
│   └── navigation_beacons/               # Модуль навигационных маяков
│       ├── include/
│       │   ├── entities/                 # Сущности (Маяки, Объекты)
│       │   │   ├── Entity.hpp
│       │   │   ├── MobileBeacon.hpp
│       │   │   └── TargetObject.hpp
│       │   ├── math/                     # Математика навигации (AoA Solver)
│       │   │   └── AoASolver.hpp
│       │   └── Navigator.hpp
│       ├── src/
│       │   ├── entities/
│       │   │   ├── Entity.cpp
│       │   │   ├── MobileBeacon.cpp
│       │   │   └── TargetObject.cpp
│       │   ├── math/
│       │   │   └── AoASolver.cpp
│       │   └── Navigator.cpp
│       └── CMakeLists.txt
├── tests/                                # Юнит-тесты проекта
│   ├── beacons_tests/
│   │   └── test_navigation.cpp
│   ├── map_tests/
│   │   └── test_generation.cpp
│   └── CMakeLists.txt
├── ui/                                   # Графический интерфейс пользователя
│   ├── include/
│   │   ├── MapRenderer.hpp               # Отрисовка карты окружения
│   │   └── NavigationRenderer.hpp        # Визуализация маяков и лучей
│   ├── src/
│   │   ├── MapRenderer.cpp
│   │   └── NavigationRenderer.cpp
│   └── CMakeLists.txt
├── .gitignore
├── CMakeLists.txt                        # Корневой файл сборки CMake
├── RadioWaves.md                         # Отчет по радиоволнам и маякам
├── Map.md                                # Отчет по карте
└── README.md                             # Документация проекта
```

![Simulation Settings Window](images/Simulation_settings_windows.png)

![Main View Window](images/Main_View_window.png)

![Mesh Network Window](images/Mesh_network.png)

![AoA Vectors Window](images/AoA_vectors.png)

![Multipath Bounces Window](images/Multipath_Bounces.png)
