# Архитектура проекта

Система учёта технического обслуживания автомобилей. C++17, Qt 6 Widgets,
нативный SQLite, CMake.

Документ описывает слои, классы, схему БД и пользовательский сценарий.
Его можно использовать как основу для раздела «Проектирование» в записке.

## 1. Слои

Зависимости направлены в одну сторону:

```text
ui  →  services  →  database  →  models
```

```mermaid
flowchart LR
    UI["ui<br/>MainWindow, диалоги"] --> S["services<br/>AppService, SeedService"]
    S --> DB["database<br/>репозитории, Database, Statement"]
    DB --> M["models<br/>сущности и value-объекты"]
    DB --> SQL[("SQLite")]
```

- `models/` — сущности, валидация, бизнес-правила. Без Qt.
- `database/` — SQL, подготовленные запросы, преобразование строк в модели.
- `services/` — сценарии использования. Без Qt и без SQL.
- `ui/` — Qt Widgets, таблицы и диалоги. SQL отсутствует.

CMake-таргеты:

| Таргет | Содержимое | Зависимости |
|---|---|---|
| `vmt_core` | `models/` | только STL |
| `vmt_database` | `database/` | `vmt_core`, `SQLite::SQLite3` |
| `vmt_services` | `services/` | `vmt_database` |
| `vmt_app` | `ui/`, `main.cpp` | `vmt_services`, `Qt6::Widgets` |

## 2. Классы моделей

```mermaid
classDiagram
    class Vehicle {
        <<abstract>>
        +get_kind() string
        +get_labor_rate() Money
        +get_service_interval_km() int
        +get_owner_id() int
        +set_owner_id(int)
        +get_make() string
        +set_make(string)
        +get_model() string
        +set_model(string)
        +get_vin() string
        +set_vin(string)
        +get_plate() string
        +set_plate(string)
        +get_year() int
        +set_year(int)
        +get_mileage() int
        +set_mileage(int)
    }

    class PassengerCar
    class Truck
    class Motorcycle

    Vehicle <|-- PassengerCar
    Vehicle <|-- Truck
    Vehicle <|-- Motorcycle

    class VehicleFactory {
        +create(kind) unique_ptr~Vehicle~
    }
    VehicleFactory ..> Vehicle : creates

    class Owner {
        +get_full_name() string
        +set_full_name(string)
        +get_phone_number() string
        +set_phone_number(string)
        +get_email() string
        +set_email(string)
        +get_address() string
        +set_address(string)
    }

    class Mechanic {
        +get_full_name() string
        +get_specialization() string
        +get_phone_number() string
        +get_is_active() bool
    }

    class WorkType {
        +get_name() string
        +get_price_per_hour() Money
    }

    class Consumable {
        +get_name() string
        +get_price() Money
    }

    class OrderItem {
        <<abstract>>
        +get_kind() string
        +get_unit() string
        +get_total() Money
        +get_title() string
        +get_unit_price() Money
        +get_quantity() double
    }

    class WorkLine {
        +get_kind() string
        +get_unit() string
        +get_total() Money
    }

    class ConsumableLine {
        +get_kind() string
        +get_unit() string
        +get_total() Money
    }

    OrderItem <|-- WorkLine
    OrderItem <|-- ConsumableLine

    class WorkOrder {
        +get_vehicle_id() int
        +get_mechanic_id() int
        +get_status() string
        +get_opened_at() Date
        +get_items() vector
        +add_item(unique_ptr~OrderItem~)
        +get_total() Money
        +close()
    }

    WorkOrder "1" o-- "*" OrderItem : owns
    WorkOrder --> Vehicle : vehicle_id
    WorkOrder --> Mechanic : mechanic_id

    class PlannedMaintenance {
        +get_vehicle_id() int
        +get_title() string
        +get_due_date() Date
        +get_status() string
        +is_overdue(Date) bool
    }
    PlannedMaintenance --> Vehicle : vehicle_id

    class Date
    class Money

    Vehicle --> Money : labor_rate
    OrderItem --> Money : unit_price
    WorkOrder --> Date : opened_at
    PlannedMaintenance --> Date : due_date
    Owner --> Date : created_at
```

### Что показывает эта диаграмма

- **Абстракция:** `Vehicle` и `OrderItem` — абстрактные базовые классы.
- **Наследование:** три типа автомобилей и два типа строк заказа.
- **Полиморфизм:** `VehicleFactory` возвращает `unique_ptr<Vehicle>`,
  `WorkOrder` хранит `vector<unique_ptr<OrderItem>>` и вызывает виртуальный
  `get_total()`.
- **Композиция:** `WorkOrder` владеет строками через `unique_ptr`.
- **Агрегация по id:** заказ ссылается на машину и механика по `id`,
  план ТО — на машину по `id`.

## 3. Схема базы данных

```mermaid
erDiagram
    OWNERS ||--o{ VEHICLES : has
    VEHICLES ||--o{ WORK_ORDERS : has
    MECHANICS o|--o{ WORK_ORDERS : assigned
    WORK_ORDERS ||--o{ ORDER_ITEMS : contains
    VEHICLES ||--o{ PLANNED_MAINTENANCE : planned

    OWNERS {
        int id PK
        string full_name
        string phone
        string email
        string address
        string created_at
    }

    VEHICLES {
        int id PK
        int owner_id FK
        string kind
        string make
        string model
        int year
        string vin
        string plate
        int mileage
    }

    MECHANICS {
        int id PK
        string full_name
        string specialization
        string phone
        int is_active
    }

    WORK_TYPES {
        int id PK
        string name
        int price_per_hour
    }

    CONSUMABLES {
        int id PK
        string name
        int price
    }

    WORK_ORDERS {
        int id PK
        int vehicle_id FK
        int mechanic_id FK
        string status
        string opened_at
    }

    ORDER_ITEMS {
        int id PK
        int order_id FK
        string kind
        string title
        int unit_price
        double quantity
    }

    PLANNED_MAINTENANCE {
        int id PK
        int vehicle_id
        string title
        string due_date
        string status
    }
```

Таблицы:

| Таблица | Назначение |
|---|---|
| `owners` | владельцы автомобилей |
| `vehicles` | автомобили, `kind` — дискриминатор типа |
| `mechanics` | механики |
| `work_types` | справочник работ |
| `consumables` | справочник расходников |
| `work_orders` | заказ-наряды |
| `order_items` | строки заказа |
| `planned_maintenance` | ручной план ТО |

Деньги хранятся в копейках (`INTEGER`), даты — ISO-строкой
`YYYY-MM-DD`. `order_items` ссылается на `work_orders` с
`ON DELETE CASCADE`; `PRAGMA foreign_keys = ON` включается при открытии БД.

У `planned_maintenance` внешнего ключа на `vehicles` в текущей схеме нет:
связь логическая, по `vehicle_id`.

## 4. Слои БД и сервисов

```mermaid
classDiagram
    class Database {
        +exec(sql)
        +get() sqlite3
    }
    class Statement {
        +bind(index, value)
        +step() bool
        +column_int(index) int
        +column_text(index) string
    }
    class OwnerRepository
    class VehicleRepository
    class CatalogRepository
    class MechanicRepository
    class OrderRepository
    class MaintenanceRepository
    class AppService
    class SeedService

    Database --> Statement : prepares
    OwnerRepository --> Database
    VehicleRepository --> Database
    CatalogRepository --> Database
    MechanicRepository --> Database
    OrderRepository --> Database
    MaintenanceRepository --> Database
    AppService --> OwnerRepository
    AppService --> VehicleRepository
    AppService --> CatalogRepository
    AppService --> MechanicRepository
    AppService --> OrderRepository
    AppService --> MaintenanceRepository
    SeedService --> AppService
```

- `Database` владеет `sqlite3*`, создаёт схему и выполняет SQL.
- `Statement` — RAII-обёртка: `sqlite3_finalize` в деструкторе.
- Репозитории — единственное место с SQL; возвращают модели.
- `AppService` — фасад сценариев; репозитории передаются через конструктор.
- `SeedService` заполняет пустую БД и досоздаёт недостающие справочники.

## 5. Пользовательский сценарий

```mermaid
sequenceDiagram
    participant UI as MainWindow
    participant S as AppService
    participant R as Repository
    participant DB as Database
    participant SQL as SQLite

    UI->>S: get_owners()
    S->>R: OwnerRepository::find_all()
    R->>DB: Statement
    DB->>SQL: SELECT
    SQL-->>R: rows
    R-->>S: vector<Owner>
    S-->>UI: vector<Owner>
    UI->>UI: заполнить QTableWidget

    UI->>S: save_owner(owner)
    S->>R: OwnerRepository::save()
    R->>DB: INSERT/UPDATE
    DB->>SQL: SQL
    SQL-->>R: last_insert_rowid
    R-->>S: id
    S-->>UI: void
    UI->>S: get_owners()
```

Пошагово:

1. `main.cpp` создаёт `Database`, `AppService`, `SeedService`, `MainWindow`.
2. `Database` открывает SQLite, включает внешние ключи и создаёт таблицы.
3. `SeedService::seed_if_empty()` заполняет пустую БД; если владельцы уже есть,
   досоздаёт недостающих механиков и планы ТО.
4. `MainWindow` строит вкладки и вызывает `refresh_all()`.
5. Добавление владельца: диалог → сеттеры → `AppService::save_owner` →
   `OwnerRepository::save` → `INSERT/UPDATE`.
6. Добавление машины: `VehicleFactory::create(kind)` → сеттеры →
   `VehicleRepository::save`.
7. Создание заказа: `AppService::create_order(vehicle_id, mechanic_id)` →
   `WorkOrder` со статусом `open` → `OrderRepository::save`.
8. Добавление строки: `WorkLine`/`ConsumableLine` →
   `WorkOrder::add_item` → `OrderRepository::save`.
9. Закрытие заказа: `WorkOrder::close()` проверяет, что заказ открыт и не пуст.
10. План ТО: `PlannedMaintenance` → `MaintenanceRepository::save`;
    `is_overdue(Date::today())` вычисляет просрочку.
11. Механик: `MechanicRepository`; удаление назначенного механика блокируется.

## 6. Принципы ООП в проекте

| Принцип | Где |
|---|---|
| Инкапсуляция | приватные поля и валидирующие сеттеры в `models/` |
| Абстракция | `Vehicle`, `OrderItem` с чистыми виртуальными методами |
| Наследование | `Vehicle` → `PassengerCar`/`Truck`/`Motorcycle`; `OrderItem` → `WorkLine`/`ConsumableLine` |
| Полиморфизм | `VehicleFactory`, `WorkOrder::get_total()`, `get_labor_rate()` |
| Композиция | `WorkOrder` владеет `vector<unique_ptr<OrderItem>>` |
| Исключения | `std::invalid_argument` в сеттерах, `std::runtime_error` в бизнес-логике |
| Паттерны | простая фабрика `VehicleFactory`, фасад `AppService`, RAII `Statement` |
| Слои | CMake-таргеты `vmt_core`/`vmt_database`/`vmt_services`/`vmt_app` |

### Композиция вместо множественного наследования

В проекте нет множественного наследования и diamond problem. Строки заказа
принадлежат заказу (`unique_ptr`), а не наследуются от него. Это осознанное
решение: композиция проще, не создаёт неоднозначностей и лучше подходит
для домена.

## 7. Тесты

| Тест | Что проверяет |
|---|---|
| `date_test` | разбор, форматирование, `add_months`, `days_to` |
| `money_test` | копейки, округление, сложение, умножение, сравнение |
| `owner_test` | валидация владельца и механика |
| `vehicle_test` | фабрика, поля, валидация, ставки и интервалы |
| `order_item_test` | виртуальные `get_total()`/`get_unit()` |
| `planned_maintenance_test` | статусы и просрочка |
| `repository_test` | CRUD механика и плана в SQLite |
| `seed_service_test` | досоздание механиков и планов в существующей БД |

Запуск:

```bash
cmake -S . -B build
cmake --build build -j"$(nproc)"
ctest --test-dir build --output-on-failure
```

## 8. Ограничения MVP

- План ТО создаётся вручную; автоматических правил следующего ТО нет.
- Нет склада, дашборда, CSV, поиска и авторизации.
- Нет редактирования сущностей: добавление/удаление, у плана — «Выполнено».
- `OrderRepository::save` при обновлении пересоздаёт строки заказа; id строк
  меняются. Транзакция вокруг сохранения заказа пока не реализована.
- `MainWindow` — один большой файл; диалоги и страницы не вынесены.
- `Vehicle` и `OrderItem` пока лежат вместе с подклассами в одном файле.

## 9. Документация

Doxygen:

```bash
doxygen Doxyfile
```

Результат: `build/doxygen/html/index.html`.

Диаграммы Mermaid из этого файла можно отрендерить в PNG/SVG для записки
и презентации.
