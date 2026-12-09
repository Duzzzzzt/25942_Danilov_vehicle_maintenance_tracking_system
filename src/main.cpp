#include <QApplication>
#include <QMessageBox>
#include <QString>

#include <exception>
#include <string>

#include "database/database.hpp"
#include "services/app_service.hpp"
#include "services/seed_service.hpp"
#include "ui/main_window.hpp"

int main(int argc, char** argv) {
    QApplication app(argc, argv);

    std::string path = "vmt.sqlite";
    if (argc >= 3 && std::string(argv[1]) == "--db") {
        path = argv[2];
    }

    try {
        auto_service::Database db(path);
        auto_service::AppService service(db);
        auto_service::SeedService seed(service);
        seed.seed_if_empty();
        auto_service::MainWindow window(service);
        window.show();
        return app.exec();
    } catch (const std::exception& error) {
        QMessageBox::critical(NULL, QString::fromUtf8("Ошибка"),
                              QString::fromUtf8(error.what()));
        return 1;
    }
}
