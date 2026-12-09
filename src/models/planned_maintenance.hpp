#pragma once

#include <string>

#include "models/date.hpp"

namespace auto_service {

/**
 * \brief Ручной пункт плана технического обслуживания.
 */
class PlannedMaintenance {
    int id = 0;
    int vehicle_id = 0;
    std::string title;
    Date due_date;
    std::string status = "planned";

public:
    int get_id() const;
    void set_id(int value);

    int get_vehicle_id() const;
    void set_vehicle_id(int value);

    std::string get_title() const;
    void set_title(const std::string& value);

    Date get_due_date() const;
    void set_due_date(const Date& value);

    std::string get_status() const;
    void set_status(const std::string& value);

    /**
     * \brief Проверяет просрочку по дате.
     * \param today текущая дата
     * \return true, если план активен и срок уже прошёл
     */
    bool is_overdue(const Date& today) const;
};

} 
