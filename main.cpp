#include <QApplication>
#include "Snake.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    Snake window;
    window.setWindowTitle("Snake");
    window.resize(300, 300); // Устанавливаем размер игрового поля (например, 300x300 пикселей)
    window.show();
    
    return app.exec();
}