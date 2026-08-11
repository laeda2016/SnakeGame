#include "Snake.h"
#include <QPainter>
#include <QRandomGenerator>

Snake::Snake(QWidget *parent) : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus); // Чтобы виджет мог принимать события клавиатуры
    loadImages();
    initGame();
    m_timerId = startTimer(DELAY); // Запускаем игровой цикл
}

// Загрузка изображений (так как файлов у нас нет, рисуем их прямо в QImage)
void Snake::loadImages()
{
    // Создаем яблоко (красный круг)
    m_appleImg = QImage(DOT_SIZE, DOT_SIZE, QImage::Format_ARGB32);
    m_appleImg.fill(Qt::transparent);
    QPainter applePainter(&m_appleImg);
    applePainter.setBrush(Qt::red);
    applePainter.setPen(Qt::NoPen);
    applePainter.drawEllipse(0, 0, DOT_SIZE, DOT_SIZE);

    // Создаем сегмент тела (зеленый круг)
    m_dotImg = QImage(DOT_SIZE, DOT_SIZE, QImage::Format_ARGB32);
    m_dotImg.fill(Qt::transparent);
    QPainter dotPainter(&m_dotImg);
    dotPainter.setBrush(Qt::green);
    dotPainter.setPen(Qt::NoPen);
    dotPainter.drawEllipse(0, 0, DOT_SIZE, DOT_SIZE);

    // Создаем голову (желтый круг, так как на скриншоте голова желтая, а тело зеленое)
    m_headImg = QImage(DOT_SIZE, DOT_SIZE, QImage::Format_ARGB32);
    m_headImg.fill(Qt::transparent);
    QPainter headPainter(&m_headImg);
    headPainter.setBrush(Qt::yellow);
    headPainter.setPen(Qt::NoPen);
    headPainter.drawEllipse(0, 0, DOT_SIZE, DOT_SIZE);
}

// Инициализация игры
void Snake::initGame()
{
    m_gameOver = false;
    m_heading = 1; // Сначала движемся направо

    m_dots.clear();
    // Создаем змею из 3 сегментов (длина шага = DOT_SIZE)
    for (int i = 0; i < 3; ++i) {
        m_dots.append(QPoint(50 - i * DOT_SIZE, 50));
    }

    locateApple();
}

// Случайное размещение яблока
void Snake::locateApple()
{
    int maxX = (width() / DOT_SIZE);
    int maxY = (height() / DOT_SIZE);
    
    m_appleX = (QRandomGenerator::global()->bounded(maxX)) * DOT_SIZE;
    m_appleY = (QRandomGenerator::global()->bounded(maxY)) * DOT_SIZE;
}

// Перемещение змеи
void Snake::move()
{
    QPoint newHead = m_dots.first(); // Координаты текущей головы

    // Определяем следующее положение головы в зависимости от направления
    switch (m_heading) {
        case 0: newHead.ry() -= DOT_SIZE; break; // Вверх
        case 1: newHead.rx() += DOT_SIZE; break; // Вправо
        case 2: newHead.ry() += DOT_SIZE; break; // Вниз
        case 3: newHead.rx() -= DOT_SIZE; break; // Влево
    }

    // Вставляем новую голову в начало списка
    m_dots.prepend(newHead);

    // Проверяем, не съела ли змея яблоко
    if (newHead.x() == m_appleX && newHead.y() == m_appleY) {
        locateApple(); // Если съела, генерируем новое яблоко (хвост не отрезается)
    } else {
        // Если не съела, удаляем последнюю часть (хвост), сохраняя длину
        m_dots.pop_back();
    }
}

// Проверка столкновений
void Snake::checkCollision()
{
    QPoint head = m_dots.first();

    // 1. Столкновение со стенами
    if (head.x() < 0 || head.x() >= width() || 
        head.y() < 0 || head.y() >= height()) {
        m_gameOver = true;
    }

    // 2. Столкновение с собственным телом
    for (int i = 1; i < m_dots.size(); ++i) {
        if (m_dots[i] == head) {
            m_gameOver = true;
            break;
        }
    }
}

// Игровой цикл (вызывается по таймеру)
void Snake::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_timerId) {
        if (!m_gameOver) {
            move();         // Двигаем змею
            checkCollision(); // Проверяем столкновения
        }
        repaint(); // Перерисовываем окно
    } else {
        QWidget::timerEvent(event);
    }
}

// Отрисовка окна
void Snake::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    
    // Заливаем фон черным цветом (как на скриншоте)
    painter.fillRect(rect(), Qt::black);

    // Если игра окончена
    if (m_gameOver) {
        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 18, QFont::Bold));
        painter.drawText(rect(), Qt::AlignCenter, "Game Over");
        return;
    }

    // Рисуем яблоко
    painter.drawImage(m_appleX, m_appleY, m_appleImg);

    // Рисуем змею
    for (int i = 0; i < m_dots.size(); ++i) {
        if (i == 0) {
            painter.drawImage(m_dots[i].x(), m_dots[i].y(), m_headImg); // Голова
        } else {
            painter.drawImage(m_dots[i].x(), m_dots[i].y(), m_dotImg);  // Тело
        }
    }
}

// Обработка нажатий клавиш (стрелки)
void Snake::keyPressEvent(QKeyEvent *event)
{
    const int key = event->key();
    
    // Защита от поворота на 180 градусов
    if ((key == Qt::Key_Left) && (m_heading != 1)) m_heading = 3;
    else if ((key == Qt::Key_Right) && (m_heading != 3)) m_heading = 1;
    else if ((key == Qt::Key_Up) && (m_heading != 2)) m_heading = 0;
    else if ((key == Qt::Key_Down) && (m_heading != 0)) m_heading = 2;
    
    QWidget::keyPressEvent(event);
}