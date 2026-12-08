# Система учёта технического обслуживания автомобилей

Приложение для небольшого автосервиса — владельцы,
автомобили, заказ-наряды, расходники и плановые ТО.

Стек: C++17, Qt 6 Widgets, SQLite (QtSql), CMake.



## Сборка и запуск

```bash
sudo apt install qt6-base-dev libqt6sql6-sqlite libsqlite3-dev cmake g++
cmake -S . -B build
cmake --build build
./build/vmt_app
```

