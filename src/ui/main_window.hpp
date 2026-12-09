#pragma once

#include <QMainWindow>

#include <cstddef>

class QTableWidget;

namespace auto_service {

class AppService;

class MainWindow : public QMainWindow {
    AppService& service;

    QTableWidget* owners_table = NULL;
    QTableWidget* vehicles_table = NULL;
    QTableWidget* works_table = NULL;
    QTableWidget* consumables_table = NULL;
    QTableWidget* mechanics_table = NULL;
    QTableWidget* orders_table = NULL;
    QTableWidget* items_table = NULL;
    QTableWidget* planned_table = NULL;

public:
    explicit MainWindow(AppService& service, QWidget* parent = NULL);

private:
    void setup_ui();
    void refresh_all();
    void refresh_owners();
    void refresh_vehicles();
    void refresh_catalog();
    void refresh_mechanics();
    void refresh_orders();
    void refresh_items();
    void refresh_planned_maintenance();

    void add_owner();
    void remove_owner();
    void add_vehicle();
    void remove_vehicle();
    void add_work_type();
    void remove_work_type();
    void add_consumable();
    void remove_consumable();
    void add_mechanic();
    void remove_mechanic();
    void create_order();
    void add_order_item();
    void close_order();
    void remove_order();
    void add_planned_maintenance();
    void complete_planned_maintenance();
    void remove_planned_maintenance();

    int selected_order_id() const;
};

}
