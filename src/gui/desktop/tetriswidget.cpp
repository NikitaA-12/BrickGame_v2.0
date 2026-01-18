#include "tetriswidget.h"  // содержит объявление класса TetrisWidget. Как именно должна работать графика игры Тетрис.

// конструктор класса TetrisWidget, создаёт окно для игры в Тетрис и настраивает
// все параметры.
TetrisWidget::TetrisWidget(QWidget *parent)
    : QWidget{parent} {  // Передаёт родительский виджет (если есть)
                         // конструктору базового класса QWidget. Родитель — это
                         // окно, в котором отображается виджет.
  setFixedSize(470, 605);  // Задаёт фиксированный размер окна (470 пикселей в
                           // ширину и 605 в высоту).
  setFocusPolicy(Qt::StrongFocus);  // Устанавливает фокус на виджет, чтобы он
                                    // мог принимать события с клавиатуры.
  setWindowTitle("Tetris");  // Устанавливает заголовок окна ("Tetris").
  timer = new QTimer;  // Создаёт объект таймера, который будет срабатывать
                       // через определённые интервалы времени.
  initAllInfo();  // Вызывает метод, который инициализирует всю информацию для
                  // игры (например, игровое поле, очки, уровень и т.д.).
  connect(timer, &QTimer::timeout, this,
          &TetrisWidget::update_paint);  // Подключает сигнал таймера к слоту
                                         // update_paint. Это значит, что когда
                                         // таймер сработает, будет вызываться
                                         // функция для перерисовки окна.
  timer->start(50);  // Запускает таймер, который будет срабатывать каждые 50
                     // миллисекунд (это обновляет экран игры).
}

TetrisWidget::~TetrisWidget() {
  delete timer;
}  // Деструктор, освобождает память, которую занимал таймер.

void TetrisWidget::paintEvent(
    QPaintEvent *e) {  // метод отвечает за отрисовку всего окна игры. Он
                       // вызывается, когда нужно перерисовать окно (например,
                       // после обновления состояния игры).
  Q_UNUSED(e)
  QPainter p(this);  // Создаёт объект QPainter, который используется для
                     // рисования на виджете.
  p.drawRect(
      0, 0, 300,
      600);  // Рисует прямоугольник, который будет границей игрового поля.
  GameInfo_t inf = updateCurrentState();  // Обновляет текущее состояние игры
                                          // (поле, очки, уровень и т.д.).
  ;
  for (int i{}; i < 20;
       ++i) {  // Пробегают по всем клеткам поля и рисуют их: если клетка занята
               // фигурой, то она чёрная, если нет — белая.
    for (int j{}; j < 10; ++j) {
      if (inf.field[i][j]) {  // Если клетка занята фигурой
        p.setBrush(Qt::black);  // Устанавливает цвет кисти в черный.
      } else {
        p.setBrush(Qt::white);  // Устанавливает цвет кисти в белый.
      }
      p.drawRect(30 * j, 30 * i, 30,
                 30);  // Рисует прямоугольник с координатами (30*j, 30*i),
                       // шириной 30 пикселей и высотой 30 пикселей.
    }
  }
  if (inf.next) {  // Если есть следующая фигура
    int len = getAllInfo()->next->length;  // Длина следующей фигуры
    for (int i{}; i < len; ++i) {
      for (int j{}; j < len; ++j) {
        if (inf.next[i][j]) {  // Если клетка занята фигурой
          p.setBrush(Qt::black);  // Устанавливает цвет кисти в черный.
        } else {
          p.setBrush(Qt::white);  // Устанавливает цвет кисти в белый.
        }
        p.drawRect(
            30 * j + 310, 30 * i + 30, 30,
            30);  // Рисует прямоугольник с координатами (30*j + 310, 30*i +
                  // 30), шириной 30 пикселей и высотой 30 пикселей.
      }
    }
  }
  QFont font;  // Создаёт объект шрифта.
  font.setPointSize(14);  // Устанавливает размер шрифта в 14 пикселей.
  p.setFont(font);  // Устанавливает шрифт в объект p.
  p.drawText(305, 25,
             "Next:");  // Рисует текст "Next:" с координатами (305, 25).
  std::string s =
      "Score: " +
      std::to_string(inf.score);  // Конвертирует целое число в строку.
  p.drawText(305, 205, s.data());  // Рисует текст s с координатами (305, 205).
  std::string hs =
      "High score: " +
      std::to_string(inf.high_score);  // Конвертирует целое число в строку.
  p.drawText(305, 235,
             hs.data());  // Рисует текст hs с координатами (305, 235).
  std::string l =
      "Level: " +
      std::to_string(inf.level);  // Конвертирует целое число в строку.
  p.drawText(305, 265, l.data());  // Рисует текст l с координатами (305, 265).
  std::string sp =
      "Speed: " +
      std::to_string(inf.speed);  // Конвертирует целое число в строку.
  p.drawText(305, 295,
             sp.data());  // Рисует текст sp с координатами (305, 295).
  if (inf.pause) {  // Если игра на паузе
    p.drawText(305, 325,
               "Pause");  // Рисует текст "Pause" с координатами (305, 325).
  }
}

void TetrisWidget::keyPressEvent(
    QKeyEvent
        *e) {  // метод обрабатывает нажатия клавиш, которые управляют игрой.
  UserAction_t act = Start;  // В зависимости от того, какую клавишу нажал
                             // пользователь, устанавливается действие (act).
  if (e->key() == Qt::Key_Down) {
    act = Down;
  } else if (e->key() == Qt::Key_Up) {
    act = Up;
  } else if (e->key() == Qt::Key_Left) {
    act = Left;
  } else if (e->key() == Qt::Key_Right) {
    act = Right;
  } else if (e->key() == Qt::Key_Enter || e->key() == Qt::Key_Return) {
    act = Start;
  } else if (e->key() == Qt::Key_Escape) {
    act = Terminate;
  } else if (e->key() == 'p' || e->key() == 'P') {
    act = Pause;
  } else if (e->key() == ' ') {
    act = Action;
  }
  bool hold = (act == Down) ? true : false;
  userInput(act, hold);  // Передаёт действие пользователя в контроллер игры.
  update_paint();  // Обновляет изображение на экране.
  if (act == Terminate) {  // Если нажата клавиша Escape, окно закрывается
    QWidget::close();  // Закрывает окно
  }
}

void TetrisWidget::update_paint(void) {
  repaint();
}  // Обновляет изображение на экране.