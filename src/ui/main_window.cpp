#include "ui/main_window.hpp"

#include <QAbstractItemView>
#include <QCheckBox>
#include <QComboBox>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QStringList>
#include <QTabWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

#include <exception>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "models/consumable.hpp"
#include "models/mechanic.hpp"
#include "models/order_item.hpp"
#include "models/owner.hpp"
#include "models/planned_maintenance.hpp"
#include "models/vehicle.hpp"
#include "models/work_order.hpp"
#include "models/work_type.hpp"
#include "services/app_service.hpp"

namespace auto_service {

static QString to_qstring(const std::string& value) {
    return QString::fromStdString(value);
}

static void show_error(const std::exception& error) {
    QMessageBox::critical(NULL, QString::fromUtf8("Ошибка"),
                          QString::fromUtf8(error.what()));
}

static void setup_table(QTableWidget* table, const QStringList& headers) {
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setStretchLastSection(true);
}

static QTableWidgetItem* make_item(const QString& text, int id) {
    QTableWidgetItem* item = new QTableWidgetItem(text);
    item->setData(Qt::UserRole, id);
    return item;
}

static int selected_id(QTableWidget* table) {
    const int row = table->currentRow();
    if (row < 0) {
        return 0;
    }
    QTableWidgetItem* item = table->item(row, 0);
    if (item == NULL) {
        return 0;
    }
    return item->data(Qt::UserRole).toInt();
}

static bool ask_owner(Owner& owner, QWidget* parent) {
    QDialog dialog(parent);
    dialog.setWindowTitle(QString::fromUtf8("Владелец"));
    QFormLayout form(&dialog);

    QLineEdit name;
    QLineEdit phone;
    QLineEdit email;
    QLineEdit address;
    form.addRow(QString::fromUtf8("ФИО"), &name);
    form.addRow(QString::fromUtf8("Телефон"), &phone);
    form.addRow(QString::fromUtf8("Email"), &email);
    form.addRow(QString::fromUtf8("Адрес"), &address);

    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog,
                     &QDialog::accept);
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog,
                     &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }

    try {
        owner.set_full_name(name.text().toStdString());
        owner.set_phone_number(phone.text().toStdString());
        owner.set_email(email.text().toStdString());
        owner.set_address(address.text().toStdString());
    } catch (const std::exception& error) {
        show_error(error);
        return false;
    }
    return true;
}

static std::unique_ptr<Vehicle> ask_vehicle(const std::vector<Owner>& owners,
                                            QWidget* parent) {
    if (owners.empty()) {
        QMessageBox::warning(NULL, QString::fromUtf8("Машина"),
                             QString::fromUtf8("Сначала добавьте владельца"));
        return std::unique_ptr<Vehicle>();
    }

    QDialog dialog(parent);
    dialog.setWindowTitle(QString::fromUtf8("Машина"));
    QFormLayout form(&dialog);

    QComboBox owner_box;
    for (const Owner& owner : owners) {
        owner_box.addItem(to_qstring(owner.get_full_name()), owner.get_id());
    }

    QComboBox kind_box;
    kind_box.addItem(QString::fromUtf8("Легковой"), QString::fromUtf8("passenger"));
    kind_box.addItem(QString::fromUtf8("Грузовой"), QString::fromUtf8("truck"));
    kind_box.addItem(QString::fromUtf8("Мотоцикл"), QString::fromUtf8("motorcycle"));

    QLineEdit make;
    QLineEdit model;
    QLineEdit vin;
    QLineEdit plate;
    QSpinBox year;
    year.setRange(1900, 2100);
    year.setValue(2020);
    QSpinBox mileage;
    mileage.setRange(0, 2000000);

    form.addRow(QString::fromUtf8("Владелец"), &owner_box);
    form.addRow(QString::fromUtf8("Тип"), &kind_box);
    form.addRow(QString::fromUtf8("Марка"), &make);
    form.addRow(QString::fromUtf8("Модель"), &model);
    form.addRow(QString::fromUtf8("VIN"), &vin);
    form.addRow(QString::fromUtf8("Госномер"), &plate);
    form.addRow(QString::fromUtf8("Год"), &year);
    form.addRow(QString::fromUtf8("Пробег"), &mileage);

    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog,
                     &QDialog::accept);
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog,
                     &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) {
        return std::unique_ptr<Vehicle>();
    }

    try {
        std::unique_ptr<Vehicle> vehicle = VehicleFactory::create(
            kind_box.currentData().toString().toStdString());
        vehicle->set_owner_id(owner_box.currentData().toInt());
        vehicle->set_make(make.text().toStdString());
        vehicle->set_model(model.text().toStdString());
        vehicle->set_vin(vin.text().toStdString());
        vehicle->set_plate(plate.text().toStdString());
        vehicle->set_year(year.value());
        vehicle->set_mileage(mileage.value());
        return vehicle;
    } catch (const std::exception& error) {
        show_error(error);
        return std::unique_ptr<Vehicle>();
    }
}

static bool ask_work_type(WorkType& work_type, QWidget* parent) {
    QDialog dialog(parent);
    dialog.setWindowTitle(QString::fromUtf8("Работа"));
    QFormLayout form(&dialog);

    QLineEdit name;
    QDoubleSpinBox price;
    price.setRange(0.0, 1000000.0);
    price.setDecimals(2);
    form.addRow(QString::fromUtf8("Название"), &name);
    form.addRow(QString::fromUtf8("Цена за час"), &price);

    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog,
                     &QDialog::accept);
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog,
                     &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }

    try {
        work_type.set_name(name.text().toStdString());
        work_type.set_price_per_hour(Money::from_rubles(price.value()));
    } catch (const std::exception& error) {
        show_error(error);
        return false;
    }
    return true;
}

static bool ask_consumable(Consumable& consumable, QWidget* parent) {
    QDialog dialog(parent);
    dialog.setWindowTitle(QString::fromUtf8("Расходник"));
    QFormLayout form(&dialog);

    QLineEdit name;
    QDoubleSpinBox price;
    price.setRange(0.0, 1000000.0);
    price.setDecimals(2);
    form.addRow(QString::fromUtf8("Название"), &name);
    form.addRow(QString::fromUtf8("Цена"), &price);

    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog,
                     &QDialog::accept);
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog,
                     &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }

    try {
        consumable.set_name(name.text().toStdString());
        consumable.set_price(Money::from_rubles(price.value()));
    } catch (const std::exception& error) {
        show_error(error);
        return false;
    }
    return true;
}

static bool ask_mechanic(Mechanic& mechanic, QWidget* parent) {
    QDialog dialog(parent);
    dialog.setWindowTitle(QString::fromUtf8("Механик"));
    QFormLayout form(&dialog);

    QLineEdit name;
    QLineEdit specialization;
    QLineEdit phone;
    QCheckBox active(QString::fromUtf8("Работает"));
    active.setChecked(true);
    form.addRow(QString::fromUtf8("ФИО"), &name);
    form.addRow(QString::fromUtf8("Специализация"), &specialization);
    form.addRow(QString::fromUtf8("Телефон"), &phone);
    form.addRow(&active);

    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog,
                     &QDialog::accept);
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog,
                     &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }

    try {
        mechanic.set_full_name(name.text().toStdString());
        mechanic.set_specialization(specialization.text().toStdString());
        mechanic.set_phone_number(phone.text().toStdString());
        mechanic.set_is_active(active.isChecked());
    } catch (const std::exception& error) {
        show_error(error);
        return false;
    }
    return true;
}

static bool ask_order_header(
    const std::vector<std::unique_ptr<Vehicle>>& vehicles,
    const std::vector<Mechanic>& mechanics, int& vehicle_id, int& mechanic_id,
    QWidget* parent) {
    if (vehicles.empty()) {
        QMessageBox::warning(NULL, QString::fromUtf8("Заказ"),
                             QString::fromUtf8("Сначала добавьте машину"));
        return false;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle(QString::fromUtf8("Новый заказ"));
    QFormLayout form(&dialog);

    QComboBox vehicle_box;
    for (const auto& vehicle : vehicles) {
        vehicle_box.addItem(to_qstring(vehicle->get_plate() + " " +
                                       vehicle->get_make() + " " +
                                       vehicle->get_model()),
                            vehicle->get_id());
    }

    QComboBox mechanic_box;
    mechanic_box.addItem(QString::fromUtf8("Не назначен"), 0);
    for (const Mechanic& mechanic : mechanics) {
        mechanic_box.addItem(to_qstring(mechanic.get_full_name()),
                             mechanic.get_id());
    }

    form.addRow(QString::fromUtf8("Машина"), &vehicle_box);
    form.addRow(QString::fromUtf8("Механик"), &mechanic_box);

    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog,
                     &QDialog::accept);
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog,
                     &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }

    vehicle_id = vehicle_box.currentData().toInt();
    mechanic_id = mechanic_box.currentData().toInt();
    return vehicle_id != 0;
}

static bool ask_planned_maintenance(
    PlannedMaintenance& plan,
    const std::vector<std::unique_ptr<Vehicle>>& vehicles, QWidget* parent) {
    if (vehicles.empty()) {
        QMessageBox::warning(NULL, QString::fromUtf8("План ТО"),
                             QString::fromUtf8("Сначала добавьте машину"));
        return false;
    }

    QDialog dialog(parent);
    dialog.setWindowTitle(QString::fromUtf8("План ТО"));
    QFormLayout form(&dialog);

    QComboBox vehicle_box;
    for (const auto& vehicle : vehicles) {
        vehicle_box.addItem(to_qstring(vehicle->get_plate() + " " +
                                       vehicle->get_make() + " " +
                                       vehicle->get_model()),
                            vehicle->get_id());
    }

    QLineEdit title;
    QDateEdit due_date(QDate::currentDate());
    due_date.setCalendarPopup(true);
    due_date.setDisplayFormat(QString::fromUtf8("yyyy-MM-dd"));

    form.addRow(QString::fromUtf8("Машина"), &vehicle_box);
    form.addRow(QString::fromUtf8("Работа"), &title);
    form.addRow(QString::fromUtf8("Срок"), &due_date);

    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog,
                     &QDialog::accept);
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog,
                     &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }

    try {
        plan.set_vehicle_id(vehicle_box.currentData().toInt());
        plan.set_title(title.text().toStdString());
        plan.set_due_date(
            Date::from_string(due_date.date().toString(Qt::ISODate).toStdString()));
    } catch (const std::exception& error) {
        show_error(error);
        return false;
    }
    return true;
}

static std::unique_ptr<OrderItem> ask_order_item(QWidget* parent) {
    QDialog dialog(parent);
    dialog.setWindowTitle(QString::fromUtf8("Строка заказа"));
    QFormLayout form(&dialog);

    QComboBox kind;
    kind.addItem(QString::fromUtf8("Работа"), QString::fromUtf8("work"));
    kind.addItem(QString::fromUtf8("Расходник"), QString::fromUtf8("consumable"));

    QLineEdit title;
    QDoubleSpinBox price;
    price.setRange(0.0, 1000000.0);
    price.setDecimals(2);
    QDoubleSpinBox quantity;
    quantity.setRange(0.1, 1000.0);
    quantity.setDecimals(2);
    quantity.setValue(1.0);

    form.addRow(QString::fromUtf8("Тип"), &kind);
    form.addRow(QString::fromUtf8("Название"), &title);
    form.addRow(QString::fromUtf8("Цена"), &price);
    form.addRow(QString::fromUtf8("Количество"), &quantity);

    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog,
                     &QDialog::accept);
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog,
                     &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) {
        return std::unique_ptr<OrderItem>();
    }

    try {
        std::unique_ptr<OrderItem> item;
        if (kind.currentData().toString() == QString::fromUtf8("work")) {
            item = std::make_unique<WorkLine>();
        } else {
            item = std::make_unique<ConsumableLine>();
        }
        item->set_title(title.text().toStdString());
        item->set_unit_price(Money::from_rubles(price.value()));
        item->set_quantity(quantity.value());
        return item;
    } catch (const std::exception& error) {
        show_error(error);
        return std::unique_ptr<OrderItem>();
    }
}

MainWindow::MainWindow(AppService& service, QWidget* parent)
    : QMainWindow(parent), service(service) {
    this->setup_ui();
    this->refresh_all();
}

void MainWindow::setup_ui() {
    this->setWindowTitle(QString::fromUtf8("Учёт ТО автомобилей"));
    this->resize(1100, 720);

    QTabWidget* tabs = new QTabWidget(this);
    this->setCentralWidget(tabs);

    QWidget* owners_page = new QWidget(tabs);
    QHBoxLayout* owners_layout = new QHBoxLayout(owners_page);

    QGroupBox* owners_box = new QGroupBox(QString::fromUtf8("Владельцы"), owners_page);
    QVBoxLayout* owners_box_layout = new QVBoxLayout(owners_box);
    this->owners_table = new QTableWidget(owners_box);
    setup_table(this->owners_table,
                QStringList() << QString::fromUtf8("ID")
                              << QString::fromUtf8("ФИО")
                              << QString::fromUtf8("Телефон"));
    owners_box_layout->addWidget(this->owners_table);
    QHBoxLayout* owner_buttons = new QHBoxLayout();
    QPushButton* add_owner_button = new QPushButton(QString::fromUtf8("Добавить"));
    QPushButton* remove_owner_button = new QPushButton(QString::fromUtf8("Удалить"));
    owner_buttons->addWidget(add_owner_button);
    owner_buttons->addWidget(remove_owner_button);
    owners_box_layout->addLayout(owner_buttons);
    owners_layout->addWidget(owners_box);

    QGroupBox* vehicles_box = new QGroupBox(QString::fromUtf8("Машины"), owners_page);
    QVBoxLayout* vehicles_box_layout = new QVBoxLayout(vehicles_box);
    this->vehicles_table = new QTableWidget(vehicles_box);
    setup_table(this->vehicles_table,
                QStringList() << QString::fromUtf8("ID")
                              << QString::fromUtf8("Владелец")
                              << QString::fromUtf8("Марка")
                              << QString::fromUtf8("Модель")
                              << QString::fromUtf8("Год")
                              << QString::fromUtf8("Номер")
                              << QString::fromUtf8("Пробег"));
    vehicles_box_layout->addWidget(this->vehicles_table);
    QHBoxLayout* vehicle_buttons = new QHBoxLayout();
    QPushButton* add_vehicle_button = new QPushButton(QString::fromUtf8("Добавить"));
    QPushButton* remove_vehicle_button = new QPushButton(QString::fromUtf8("Удалить"));
    vehicle_buttons->addWidget(add_vehicle_button);
    vehicle_buttons->addWidget(remove_vehicle_button);
    vehicles_box_layout->addLayout(vehicle_buttons);
    owners_layout->addWidget(vehicles_box);

    tabs->addTab(owners_page, QString::fromUtf8("Владельцы/Машины"));

    QWidget* catalog_page = new QWidget(tabs);
    QHBoxLayout* catalog_layout = new QHBoxLayout(catalog_page);

    QGroupBox* works_box = new QGroupBox(QString::fromUtf8("Работы"), catalog_page);
    QVBoxLayout* works_layout = new QVBoxLayout(works_box);
    this->works_table = new QTableWidget(works_box);
    setup_table(this->works_table,
                QStringList() << QString::fromUtf8("ID")
                              << QString::fromUtf8("Название")
                              << QString::fromUtf8("Цена"));
    works_layout->addWidget(this->works_table);
    QHBoxLayout* work_buttons = new QHBoxLayout();
    QPushButton* add_work_button = new QPushButton(QString::fromUtf8("Добавить"));
    QPushButton* remove_work_button = new QPushButton(QString::fromUtf8("Удалить"));
    work_buttons->addWidget(add_work_button);
    work_buttons->addWidget(remove_work_button);
    works_layout->addLayout(work_buttons);
    catalog_layout->addWidget(works_box);

    QGroupBox* consumables_box =
        new QGroupBox(QString::fromUtf8("Расходники"), catalog_page);
    QVBoxLayout* consumables_layout = new QVBoxLayout(consumables_box);
    this->consumables_table = new QTableWidget(consumables_box);
    setup_table(this->consumables_table,
                QStringList() << QString::fromUtf8("ID")
                              << QString::fromUtf8("Название")
                              << QString::fromUtf8("Цена"));
    consumables_layout->addWidget(this->consumables_table);
    QHBoxLayout* consumable_buttons = new QHBoxLayout();
    QPushButton* add_consumable_button = new QPushButton(QString::fromUtf8("Добавить"));
    QPushButton* remove_consumable_button = new QPushButton(QString::fromUtf8("Удалить"));
    consumable_buttons->addWidget(add_consumable_button);
    consumable_buttons->addWidget(remove_consumable_button);
    consumables_layout->addLayout(consumable_buttons);
    catalog_layout->addWidget(consumables_box);

    tabs->addTab(catalog_page, QString::fromUtf8("Справочники"));

    QWidget* mechanics_page = new QWidget(tabs);
    QVBoxLayout* mechanics_layout = new QVBoxLayout(mechanics_page);
    this->mechanics_table = new QTableWidget(mechanics_page);
    setup_table(this->mechanics_table,
                QStringList() << QString::fromUtf8("ID")
                              << QString::fromUtf8("ФИО")
                              << QString::fromUtf8("Специализация")
                              << QString::fromUtf8("Телефон")
                              << QString::fromUtf8("Работает"));
    mechanics_layout->addWidget(this->mechanics_table);
    QHBoxLayout* mechanic_buttons = new QHBoxLayout();
    QPushButton* add_mechanic_button = new QPushButton(QString::fromUtf8("Добавить"));
    QPushButton* remove_mechanic_button = new QPushButton(QString::fromUtf8("Удалить"));
    mechanic_buttons->addWidget(add_mechanic_button);
    mechanic_buttons->addWidget(remove_mechanic_button);
    mechanics_layout->addLayout(mechanic_buttons);
    tabs->addTab(mechanics_page, QString::fromUtf8("Механики"));

    QWidget* orders_page = new QWidget(tabs);
    QVBoxLayout* orders_layout = new QVBoxLayout(orders_page);

    this->orders_table = new QTableWidget(orders_page);
    setup_table(this->orders_table,
                QStringList() << QString::fromUtf8("ID")
                              << QString::fromUtf8("Машина")
                              << QString::fromUtf8("Механик")
                              << QString::fromUtf8("Статус")
                              << QString::fromUtf8("Сумма"));
    orders_layout->addWidget(this->orders_table);

    QHBoxLayout* order_buttons = new QHBoxLayout();
    QPushButton* create_order_button = new QPushButton(QString::fromUtf8("Новый заказ"));
    QPushButton* add_item_button = new QPushButton(QString::fromUtf8("Добавить строку"));
    QPushButton* close_order_button = new QPushButton(QString::fromUtf8("Закрыть"));
    QPushButton* remove_order_button = new QPushButton(QString::fromUtf8("Удалить"));
    order_buttons->addWidget(create_order_button);
    order_buttons->addWidget(add_item_button);
    order_buttons->addWidget(close_order_button);
    order_buttons->addWidget(remove_order_button);
    orders_layout->addLayout(order_buttons);

    this->items_table = new QTableWidget(orders_page);
    setup_table(this->items_table,
                QStringList() << QString::fromUtf8("Тип")
                              << QString::fromUtf8("Название")
                              << QString::fromUtf8("Цена")
                              << QString::fromUtf8("Кол-во")
                              << QString::fromUtf8("Сумма"));
    orders_layout->addWidget(this->items_table);

    tabs->addTab(orders_page, QString::fromUtf8("Заказы"));

    QWidget* planned_page = new QWidget(tabs);
    QVBoxLayout* planned_layout = new QVBoxLayout(planned_page);
    this->planned_table = new QTableWidget(planned_page);
    setup_table(this->planned_table,
                QStringList() << QString::fromUtf8("ID")
                              << QString::fromUtf8("Машина")
                              << QString::fromUtf8("Работа")
                              << QString::fromUtf8("Срок")
                              << QString::fromUtf8("Статус"));
    planned_layout->addWidget(this->planned_table);
    QHBoxLayout* planned_buttons = new QHBoxLayout();
    QPushButton* add_planned_button = new QPushButton(QString::fromUtf8("Добавить"));
    QPushButton* complete_planned_button = new QPushButton(QString::fromUtf8("Выполнено"));
    QPushButton* remove_planned_button = new QPushButton(QString::fromUtf8("Удалить"));
    planned_buttons->addWidget(add_planned_button);
    planned_buttons->addWidget(complete_planned_button);
    planned_buttons->addWidget(remove_planned_button);
    planned_layout->addLayout(planned_buttons);
    tabs->addTab(planned_page, QString::fromUtf8("План ТО"));

    QObject::connect(add_owner_button, &QPushButton::clicked, this,
                     [this]() { this->add_owner(); });
    QObject::connect(remove_owner_button, &QPushButton::clicked, this,
                     [this]() { this->remove_owner(); });
    QObject::connect(add_vehicle_button, &QPushButton::clicked, this,
                     [this]() { this->add_vehicle(); });
    QObject::connect(remove_vehicle_button, &QPushButton::clicked, this,
                     [this]() { this->remove_vehicle(); });
    QObject::connect(add_work_button, &QPushButton::clicked, this,
                     [this]() { this->add_work_type(); });
    QObject::connect(remove_work_button, &QPushButton::clicked, this,
                     [this]() { this->remove_work_type(); });
    QObject::connect(add_consumable_button, &QPushButton::clicked, this,
                     [this]() { this->add_consumable(); });
    QObject::connect(remove_consumable_button, &QPushButton::clicked, this,
                     [this]() { this->remove_consumable(); });
    QObject::connect(add_mechanic_button, &QPushButton::clicked, this,
                     [this]() { this->add_mechanic(); });
    QObject::connect(remove_mechanic_button, &QPushButton::clicked, this,
                     [this]() { this->remove_mechanic(); });
    QObject::connect(create_order_button, &QPushButton::clicked, this,
                     [this]() { this->create_order(); });
    QObject::connect(add_item_button, &QPushButton::clicked, this,
                     [this]() { this->add_order_item(); });
    QObject::connect(close_order_button, &QPushButton::clicked, this,
                     [this]() { this->close_order(); });
    QObject::connect(remove_order_button, &QPushButton::clicked, this,
                     [this]() { this->remove_order(); });
    QObject::connect(add_planned_button, &QPushButton::clicked, this,
                     [this]() { this->add_planned_maintenance(); });
    QObject::connect(complete_planned_button, &QPushButton::clicked, this,
                     [this]() { this->complete_planned_maintenance(); });
    QObject::connect(remove_planned_button, &QPushButton::clicked, this,
                     [this]() { this->remove_planned_maintenance(); });
    QObject::connect(this->orders_table, &QTableWidget::itemSelectionChanged,
                     this, [this]() { this->refresh_items(); });
}

void MainWindow::refresh_all() {
    this->refresh_owners();
    this->refresh_vehicles();
    this->refresh_catalog();
    this->refresh_mechanics();
    this->refresh_orders();
    this->refresh_items();
    this->refresh_planned_maintenance();
}

void MainWindow::refresh_owners() {
    try {
        std::vector<Owner> owners = this->service.get_owners();
        this->owners_table->setRowCount(static_cast<int>(owners.size()));
        for (int row = 0; row < static_cast<int>(owners.size()); ++row) {
            const Owner& owner = owners[row];
            this->owners_table->setItem(row, 0, make_item(QString::number(owner.get_id()), owner.get_id()));
            this->owners_table->setItem(row, 1, new QTableWidgetItem(to_qstring(owner.get_full_name())));
            this->owners_table->setItem(row, 2, new QTableWidgetItem(to_qstring(owner.get_phone_number())));
        }
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::refresh_vehicles() {
    try {
        std::vector<Owner> owners = this->service.get_owners();
        std::vector<std::unique_ptr<Vehicle>> vehicles = this->service.get_vehicles();
        this->vehicles_table->setRowCount(static_cast<int>(vehicles.size()));
        for (int row = 0; row < static_cast<int>(vehicles.size()); ++row) {
            Vehicle& vehicle = *vehicles[row];
            std::string owner_name;
            for (const Owner& owner : owners) {
                if (owner.get_id() == vehicle.get_owner_id()) {
                    owner_name = owner.get_full_name();
                    break;
                }
            }
            this->vehicles_table->setItem(row, 0, make_item(QString::number(vehicle.get_id()), vehicle.get_id()));
            this->vehicles_table->setItem(row, 1, new QTableWidgetItem(to_qstring(owner_name)));
            this->vehicles_table->setItem(row, 2, new QTableWidgetItem(to_qstring(vehicle.get_make())));
            this->vehicles_table->setItem(row, 3, new QTableWidgetItem(to_qstring(vehicle.get_model())));
            this->vehicles_table->setItem(row, 4, new QTableWidgetItem(QString::number(vehicle.get_year())));
            this->vehicles_table->setItem(row, 5, new QTableWidgetItem(to_qstring(vehicle.get_plate())));
            this->vehicles_table->setItem(row, 6, new QTableWidgetItem(QString::number(vehicle.get_mileage())));
        }
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::refresh_catalog() {
    try {
        std::vector<WorkType> work_types = this->service.get_work_types();
        this->works_table->setRowCount(static_cast<int>(work_types.size()));
        for (int row = 0; row < static_cast<int>(work_types.size()); ++row) {
            const WorkType& work_type = work_types[row];
            this->works_table->setItem(row, 0, make_item(QString::number(work_type.get_id()), work_type.get_id()));
            this->works_table->setItem(row, 1, new QTableWidgetItem(to_qstring(work_type.get_name())));
            this->works_table->setItem(row, 2, new QTableWidgetItem(to_qstring(work_type.get_price_per_hour().to_string())));
        }

        std::vector<Consumable> consumables = this->service.get_consumables();
        this->consumables_table->setRowCount(static_cast<int>(consumables.size()));
        for (int row = 0; row < static_cast<int>(consumables.size()); ++row) {
            const Consumable& consumable = consumables[row];
            this->consumables_table->setItem(row, 0, make_item(QString::number(consumable.get_id()), consumable.get_id()));
            this->consumables_table->setItem(row, 1, new QTableWidgetItem(to_qstring(consumable.get_name())));
            this->consumables_table->setItem(row, 2, new QTableWidgetItem(to_qstring(consumable.get_price().to_string())));
        }
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::refresh_mechanics() {
    try {
        std::vector<Mechanic> mechanics = this->service.get_mechanics();
        this->mechanics_table->setRowCount(static_cast<int>(mechanics.size()));
        for (int row = 0; row < static_cast<int>(mechanics.size()); ++row) {
            const Mechanic& mechanic = mechanics[row];
            this->mechanics_table->setItem(
                row, 0,
                make_item(QString::number(mechanic.get_id()), mechanic.get_id()));
            this->mechanics_table->setItem(
                row, 1,
                new QTableWidgetItem(to_qstring(mechanic.get_full_name())));
            this->mechanics_table->setItem(
                row, 2,
                new QTableWidgetItem(to_qstring(mechanic.get_specialization())));
            this->mechanics_table->setItem(
                row, 3,
                new QTableWidgetItem(to_qstring(mechanic.get_phone_number())));
            this->mechanics_table->setItem(
                row, 4,
                new QTableWidgetItem(
                    mechanic.get_is_active() ? QString::fromUtf8("Да")
                                             : QString::fromUtf8("Нет")));
        }
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::refresh_orders() {
    try {
        std::vector<WorkOrder> orders = this->service.get_orders();
        std::vector<std::unique_ptr<Vehicle>> vehicles = this->service.get_vehicles();
        std::vector<Mechanic> mechanics = this->service.get_mechanics();
        this->orders_table->setRowCount(static_cast<int>(orders.size()));
        for (int row = 0; row < static_cast<int>(orders.size()); ++row) {
            const WorkOrder& order = orders[row];
            std::string plate;
            for (const auto& vehicle : vehicles) {
                if (vehicle->get_id() == order.get_vehicle_id()) {
                    plate = vehicle->get_plate();
                    break;
                }
            }
            std::string mechanic_name = "—";
            for (const Mechanic& mechanic : mechanics) {
                if (mechanic.get_id() == order.get_mechanic_id()) {
                    mechanic_name = mechanic.get_full_name();
                    break;
                }
            }
            this->orders_table->setItem(row, 0, make_item(QString::number(order.get_id()), order.get_id()));
            this->orders_table->setItem(row, 1, new QTableWidgetItem(to_qstring(plate)));
            this->orders_table->setItem(row, 2, new QTableWidgetItem(to_qstring(mechanic_name)));
            this->orders_table->setItem(row, 3, new QTableWidgetItem(to_qstring(order.get_status())));
            this->orders_table->setItem(row, 4, new QTableWidgetItem(to_qstring(order.get_total().to_string())));
        }
    } catch (const std::exception& error) {
        show_error(error);
    }
}

int MainWindow::selected_order_id() const {
    return selected_id(this->orders_table);
}

void MainWindow::refresh_planned_maintenance() {
    try {
        std::vector<PlannedMaintenance> plans =
            this->service.get_planned_maintenance();
        std::vector<std::unique_ptr<Vehicle>> vehicles =
            this->service.get_vehicles();
        const Date today = Date::today();
        this->planned_table->setRowCount(static_cast<int>(plans.size()));
        for (int row = 0; row < static_cast<int>(plans.size()); ++row) {
            const PlannedMaintenance& plan = plans[row];
            std::string plate;
            for (const auto& vehicle : vehicles) {
                if (vehicle->get_id() == plan.get_vehicle_id()) {
                    plate = vehicle->get_plate();
                    break;
                }
            }

            QString status = QString::fromUtf8("Запланировано");
            if (plan.get_status() == "done") {
                status = QString::fromUtf8("Выполнено");
            } else if (plan.is_overdue(today)) {
                status = QString::fromUtf8("Просрочено");
            }

            this->planned_table->setItem(
                row, 0, make_item(QString::number(plan.get_id()), plan.get_id()));
            this->planned_table->setItem(
                row, 1, new QTableWidgetItem(to_qstring(plate)));
            this->planned_table->setItem(
                row, 2, new QTableWidgetItem(to_qstring(plan.get_title())));
            this->planned_table->setItem(
                row, 3,
                new QTableWidgetItem(
                    to_qstring(plan.get_due_date().to_string())));
            this->planned_table->setItem(row, 4,
                                         new QTableWidgetItem(status));
        }
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::refresh_items() {
    this->items_table->setRowCount(0);
    const int order_id = this->selected_order_id();
    if (order_id == 0) {
        return;
    }

    try {
        std::unique_ptr<WorkOrder> order = this->service.get_order(order_id);
        if (!order) {
            return;
        }
        this->items_table->setRowCount(static_cast<int>(order->get_items().size()));
        for (int row = 0; row < static_cast<int>(order->get_items().size()); ++row) {
            const OrderItem& item = *order->get_items()[row];
            const QString kind = item.get_kind() == "work"
                                     ? QString::fromUtf8("Работа")
                                     : QString::fromUtf8("Расходник");
            this->items_table->setItem(row, 0, new QTableWidgetItem(kind));
            this->items_table->setItem(row, 1, new QTableWidgetItem(to_qstring(item.get_title())));
            this->items_table->setItem(row, 2, new QTableWidgetItem(to_qstring(item.get_unit_price().to_string())));
            this->items_table->setItem(row, 3, new QTableWidgetItem(QString::number(item.get_quantity())));
            this->items_table->setItem(row, 4, new QTableWidgetItem(to_qstring(item.get_total().to_string())));
        }
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::add_owner() {
    Owner owner;
    if (!ask_owner(owner, this)) {
        return;
    }
    try {
        this->service.save_owner(owner);
        this->refresh_all();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::remove_owner() {
    const int id = selected_id(this->owners_table);
    if (id == 0) {
        return;
    }
    try {
        this->service.remove_owner(id);
        this->refresh_all();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::add_vehicle() {
    std::unique_ptr<Vehicle> vehicle = ask_vehicle(this->service.get_owners(), this);
    if (!vehicle) {
        return;
    }
    try {
        this->service.save_vehicle(*vehicle);
        this->refresh_all();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::remove_vehicle() {
    const int id = selected_id(this->vehicles_table);
    if (id == 0) {
        return;
    }
    try {
        this->service.remove_vehicle(id);
        this->refresh_all();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::add_work_type() {
    WorkType work_type;
    if (!ask_work_type(work_type, this)) {
        return;
    }
    try {
        this->service.save_work_type(work_type);
        this->refresh_all();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::remove_work_type() {
    const int id = selected_id(this->works_table);
    if (id == 0) {
        return;
    }
    try {
        this->service.remove_work_type(id);
        this->refresh_all();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::add_consumable() {
    Consumable consumable;
    if (!ask_consumable(consumable, this)) {
        return;
    }
    try {
        this->service.save_consumable(consumable);
        this->refresh_all();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::remove_consumable() {
    const int id = selected_id(this->consumables_table);
    if (id == 0) {
        return;
    }
    try {
        this->service.remove_consumable(id);
        this->refresh_all();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::add_mechanic() {
    Mechanic mechanic;
    if (!ask_mechanic(mechanic, this)) {
        return;
    }
    try {
        this->service.save_mechanic(mechanic);
        this->refresh_all();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::remove_mechanic() {
    const int id = selected_id(this->mechanics_table);
    if (id == 0) {
        return;
    }
    try {
        this->service.remove_mechanic(id);
        this->refresh_all();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::create_order() {
    int vehicle_id = 0;
    int mechanic_id = 0;
    if (!ask_order_header(this->service.get_vehicles(),
                          this->service.get_mechanics(), vehicle_id,
                          mechanic_id, this)) {
        return;
    }
    try {
        this->service.create_order(vehicle_id, mechanic_id);
        this->refresh_all();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::add_order_item() {
    const int order_id = this->selected_order_id();
    if (order_id == 0) {
        return;
    }
    std::unique_ptr<OrderItem> item = ask_order_item(this);
    if (!item) {
        return;
    }
    try {
        this->service.add_order_item(order_id, std::move(item));
        this->refresh_orders();
        this->refresh_items();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::close_order() {
    const int order_id = this->selected_order_id();
    if (order_id == 0) {
        return;
    }
    try {
        this->service.close_order(order_id);
        this->refresh_orders();
        this->refresh_items();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::remove_order() {
    const int order_id = this->selected_order_id();
    if (order_id == 0) {
        return;
    }
    try {
        this->service.remove_order(order_id);
        this->refresh_orders();
        this->refresh_items();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::add_planned_maintenance() {
    PlannedMaintenance plan;
    if (!ask_planned_maintenance(plan, this->service.get_vehicles(), this)) {
        return;
    }
    try {
        this->service.save_planned_maintenance(plan);
        this->refresh_planned_maintenance();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::complete_planned_maintenance() {
    const int id = selected_id(this->planned_table);
    if (id == 0) {
        return;
    }
    try {
        this->service.complete_planned_maintenance(id);
        this->refresh_planned_maintenance();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

void MainWindow::remove_planned_maintenance() {
    const int id = selected_id(this->planned_table);
    if (id == 0) {
        return;
    }
    try {
        this->service.remove_planned_maintenance(id);
        this->refresh_planned_maintenance();
    } catch (const std::exception& error) {
        show_error(error);
    }
}

}
