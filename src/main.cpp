#include <QApplication>
#include <QLabel>
#include <QMainWindow>
#include <QString>

int main(int argc, char** argv) {
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle(QString::fromUtf8("Учёт ТО автомобилей"));
    window.resize(1100, 720);

    QLabel* label = new QLabel(QString::fromUtf8("Тест"));
    label->setAlignment(Qt::AlignCenter);
    window.setCentralWidget(label);

    window.show();
    return app.exec();
}
