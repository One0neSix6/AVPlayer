#include <iostream>

#include <QApplication>
#include <QPushButton>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    QPushButton button("Hello world!", nullptr);
    button.resize(200, 100);
    button.show();
#ifdef DEBUG
    std::cout << "[one]debug test" << std::endl;
#endif
    return QApplication::exec();
}