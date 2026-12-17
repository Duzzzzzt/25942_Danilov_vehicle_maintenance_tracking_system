# Система учёта технического обслуживания автомобилей

Приложение для небольшого автосервиса — владельцы,
автомобили, заказ-наряды, расходники и плановые ТО.
Разработал студент 2 курса ИИР НГУ Данилов Дмитрий группа 25942.

Стек: C++17, Qt 6 Widgets, SQLite, CMake.

Отчетный документ: docs/report.docx

## Требования

- CMake 3.16+
- Компилятор C++17
- Qt 6 Widgets
- SQLite 3
- Google Test

## Сборка на linux

```bash
sudo apt install cmake g++ qt6-base-dev libsqlite3-dev libgtest-dev
cmake -S. -B build
cmake --build build
./build/vmt_app --db vmt.sqlite
```

## Сборка на Windows

Требуется Visual Studio 2022 с компонентом «Разработка классических
приложений на C++» и CMake. Qt, SQLite и GoogleTest при первой
конфигурации скачиваются автоматически — нужен интернет.

Открыть **Developer PowerShell for VS 2022**, перейти в папку проекта:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
.\build\Release\vmt_app.exe
```
Первая конфигурация скачивает Qt 6.8.3 и занимает несколько минут.

## Запуск тестов 

```bash
ctest --test-dir build --output-on-failure
```




