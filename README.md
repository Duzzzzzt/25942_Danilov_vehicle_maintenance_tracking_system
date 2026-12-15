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

## Сборка и запуск

```bash
cmake -S. -B build
cmake --build build
./build/vmt_app --db vmt.sqlite
```

## На windows исполняемый файл

```bash
build/vmt_app.exe --db vmt.sqlite
```

## Запуск тестов 

```bash
ctest --test-dir build --output-on-failure
```




