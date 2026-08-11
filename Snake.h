#ifndef SNAKE_H
#define SNAKE_H

#include <QWidget>
#include <QVector>
#include <QPoint>
#include <QImage>
#include <QKeyEvent>
#include <QTimerEvent>
#include <QPainter>

class Snake : public QWidget
{
    Q_OBJECT

public:
    Snake(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;      // Перерисовка окна
    void timerEvent(QTimerEvent *event) override;      // Игровой цикл
    void keyPressEvent(QKeyEvent *event) override;     // Обработка нажатий клавиш

private:
    // Методы игры
    void loadImages();            // Загрузка изображений
    void initGame();              // Инициализация игры
    void locateApple();           // Размещение яблока
    void move();                  // Перемещение змеи
    void checkCollision();        // Проверка столкновений

    // Размеры и константы
    static const int DOT_SIZE = 10;      // Размер одной части змеи/яблока
    static const int ALL_DOTS = 900;     // Максимальное количество элементов
    static const int RAND_POS = 30;      // Количество ячеек по ширине (300 / 10)
    static const int DELAY = 120;        // Задержка между кадрами (мс)

    // Переменные состояния игры
    int m_timerId;          // ID таймера
    int m_appleX;           // Координата X яблока
    int m_appleY;           // Координата Y яблока
    int m_heading;          // Направление: 0-Вверх, 1-Вправо, 2-Вниз, 3-Влево
    bool m_gameOver;        // Флаг завершения игры

    QVector<QPoint> m_dots; // Вектор, хранящий координаты всех частей змеи. Нулевой индекс - голова

    // Изображения (создаются в памяти в loadImages)
    QImage m_appleImg;
    QImage m_dotImg;
    QImage m_headImg;
};

#endif // SNAKE_H