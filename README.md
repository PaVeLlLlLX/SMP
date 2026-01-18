# Persistent Data Structures (C++)

Курсовой проект по реализации неизменяемых (persistent) структур данных на основе метода **Fat Node**.
Библиотека позволяет работать с прошлыми версиями данных, обеспечивая доступ к состоянию структур в любой момент времени транзакции.

## Реализованные структуры

1.  **PersistentVector**: Массив с произвольным доступом и изменяемой длиной.
2.  **PersistentList**: Двусвязный список.
3.  **PersistentMap**: Хеш-таблица (с разрешением коллизий методом цепочек).

## Требования

*   C++17 compiler (GCC, Clang, MSVC)
*   CMake 3.14+

## Установка окружения (Windows + VS Code)

Если у вас чистая система, выполните следующие шаги для настройки:

### 1. Установка CMake
1.  Скачайте установщик **Windows x64 Installer** с официального сайта: [cmake.org/download](https://cmake.org/download/).
2.  Запустите установщик.
3.  **ВАЖНО:** В процессе установки выберите опцию **"Add CMake to the system PATH for all users"** (или current user). Без этого VS Code не найдет CMake.

### 2. Установка Компилятора (Один из вариантов)
CMake — это система сборки, но ей нужен компилятор.
*   **Вариант А (MinGW - рекомендуется для легкости):**
    1.  Скачайте [MSYS2](https://www.msys2.org/) или [w64devkit](https://github.com/skeeto/w64devkit/releases).
    2.  Если используете MSYS2, выполните в его консоли: `pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake`.
*   **Вариант Б (Visual Studio Compiler):**
    1.  Установите "Build Tools for Visual Studio 2022" (выбрав нагрузку "Разработка классических приложений на C++").

### 3. Настройка VS Code
1.  Откройте VS Code.
2.  Перейдите во вкладку расширений (`Ctrl+Shift+X`).
3.  Установите расширение **"CMake Tools"** (от Microsoft).
4.  Установите расширение **"C/C++"** (от Microsoft).
5.  Перезагрузите VS Code.
6.  При открытии папки проекта VS Code спросит "Select a Kit" (выберите набор инструментов) — выберите установленный GCC (MinGW) или Visual Studio.

## Сборка и Запуск

Проект собирается стандартными средствами CMake.

### В терминале (PowerShell / CMD)
```bash
mkdir build
cd build
cmake ..
cmake --build .