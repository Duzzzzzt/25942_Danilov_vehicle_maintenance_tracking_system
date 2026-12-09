#include "services/seed_service.hpp"

#include <memory>

#include "models/consumable.hpp"
#include "models/mechanic.hpp"
#include "models/order_item.hpp"
#include "models/owner.hpp"
#include "models/planned_maintenance.hpp"
#include "models/vehicle.hpp"
#include "models/work_type.hpp"

namespace auto_service {

SeedService::SeedService(AppService& service) : service(service) {}

std::vector<Mechanic> SeedService::seed_mechanics() {
    Mechanic mechanic1;
    mechanic1.set_full_name("Смирнов Алексей Петрович");
    mechanic1.set_specialization("Двигатели");
    mechanic1.set_phone_number("+7 913 000-00-11");
    this->service.save_mechanic(mechanic1);

    Mechanic mechanic2;
    mechanic2.set_full_name("Кузнецов Дмитрий Олегович");
    mechanic2.set_specialization("Ходовая часть");
    mechanic2.set_phone_number("+7 913 000-00-12");
    this->service.save_mechanic(mechanic2);

    return {mechanic1, mechanic2};
}

void SeedService::seed_plans() {
    std::vector<std::unique_ptr<Vehicle>> vehicles = this->service.get_vehicles();
    if (vehicles.empty()) {
        return;
    }

    PlannedMaintenance plan1;
    plan1.set_vehicle_id(vehicles[0]->get_id());
    plan1.set_title("Замена масла");
    plan1.set_due_date(Date::today().add_months(1));
    this->service.save_planned_maintenance(plan1);

    if (vehicles.size() < 2) {
        return;
    }

    PlannedMaintenance plan2;
    plan2.set_vehicle_id(vehicles[1]->get_id());
    plan2.set_title("Диагностика ходовой части");
    plan2.set_due_date(Date::today().add_months(-1));
    this->service.save_planned_maintenance(plan2);
}

void SeedService::seed_if_empty() {
    if (!this->service.get_owners().empty()) {
        if (this->service.get_mechanics().empty()) {
            this->seed_mechanics();
        }
        if (this->service.get_planned_maintenance().empty()) {
            this->seed_plans();
        }
        return;
    }

    Owner owner1;
    owner1.set_full_name("Иванов Иван Иванович");
    owner1.set_phone_number("+7 913 000-00-01");
    owner1.set_email("ivanov@example.com");
    owner1.set_address("Новосибирск, ул. Ленина, 1");
    this->service.save_owner(owner1);

    Owner owner2;
    owner2.set_full_name("Петров Пётр Петрович");
    owner2.set_phone_number("+7 913 000-00-02");
    owner2.set_email("petrov@example.com");
    owner2.set_address("Новосибирск, ул. Мира, 2");
    this->service.save_owner(owner2);

    Owner owner3;
    owner3.set_full_name("Сидорова Анна Сергеевна");
    owner3.set_phone_number("+7 913 000-00-03");
    owner3.set_email("sidorova@example.com");
    owner3.set_address("Новосибирск, ул. Кирова, 3");
    this->service.save_owner(owner3);

    std::vector<Mechanic> mechanics = this->seed_mechanics();

    std::unique_ptr<Vehicle> car1 = VehicleFactory::create("passenger");
    car1->set_owner_id(owner1.get_id());
    car1->set_make("Lada");
    car1->set_model("Vesta");
    car1->set_vin("XTA210990Y2765432");
    car1->set_plate("А123ВС77");
    car1->set_year(2020);
    car1->set_mileage(50000);
    this->service.save_vehicle(*car1);

    std::unique_ptr<Vehicle> car2 = VehicleFactory::create("passenger");
    car2->set_owner_id(owner2.get_id());
    car2->set_make("Toyota");
    car2->set_model("Camry");
    car2->set_vin("JTNBE46K073012345");
    car2->set_plate("В456ЕК54");
    car2->set_year(2021);
    car2->set_mileage(30000);
    this->service.save_vehicle(*car2);

    std::unique_ptr<Vehicle> truck = VehicleFactory::create("truck");
    truck->set_owner_id(owner3.get_id());
    truck->set_make("GAZ");
    truck->set_model("Next");
    truck->set_vin("X96241300M1234567");
    truck->set_plate("С789МН55");
    truck->set_year(2019);
    truck->set_mileage(120000);
    this->service.save_vehicle(*truck);

    std::unique_ptr<Vehicle> motorcycle = VehicleFactory::create("motorcycle");
    motorcycle->set_owner_id(owner3.get_id());
    motorcycle->set_make("Yamaha");
    motorcycle->set_model("MT-07");
    motorcycle->set_vin("JYARM33E0KA000123");
    motorcycle->set_plate("М321ОР77");
    motorcycle->set_year(2022);
    motorcycle->set_mileage(8000);
    this->service.save_vehicle(*motorcycle);

    this->seed_plans();

    WorkType oil_change;
    oil_change.set_name("Замена масла");
    oil_change.set_price_per_hour(Money(150000));
    this->service.save_work_type(oil_change);

    WorkType diagnostics;
    diagnostics.set_name("Диагностика");
    diagnostics.set_price_per_hour(Money(120000));
    this->service.save_work_type(diagnostics);

    WorkType brakes;
    brakes.set_name("Замена тормозных колодок");
    brakes.set_price_per_hour(Money(180000));
    this->service.save_work_type(brakes);

    Consumable oil;
    oil.set_name("Масло моторное");
    oil.set_price(Money(50000));
    this->service.save_consumable(oil);

    Consumable filter;
    filter.set_name("Масляный фильтр");
    filter.set_price(Money(80000));
    this->service.save_consumable(filter);

    Consumable pads;
    pads.set_name("Тормозные колодки");
    pads.set_price(Money(250000));
    this->service.save_consumable(pads);

    WorkOrder order1 = this->service.create_order(car1->get_id(),
                                                  mechanics[0].get_id());
    auto work1 = std::make_unique<WorkLine>();
    work1->set_title("Замена масла");
    work1->set_unit_price(Money(150000));
    work1->set_quantity(2.0);
    this->service.add_order_item(order1.get_id(), std::move(work1));

    auto part1 = std::make_unique<ConsumableLine>();
    part1->set_title("Масло моторное");
    part1->set_unit_price(Money(50000));
    part1->set_quantity(4.0);
    this->service.add_order_item(order1.get_id(), std::move(part1));
    this->service.close_order(order1.get_id());

    WorkOrder order2 = this->service.create_order(car2->get_id(),
                                                  mechanics[1].get_id());
    auto work2 = std::make_unique<WorkLine>();
    work2->set_title("Диагностика");
    work2->set_unit_price(Money(120000));
    work2->set_quantity(1.0);
    this->service.add_order_item(order2.get_id(), std::move(work2));
}

}
