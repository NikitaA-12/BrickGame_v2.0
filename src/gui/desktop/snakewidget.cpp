#include "snakewidget.h"  // содержит объявление класса SnakeWidget.

SnakeWidget::SnakeWidget(
    QWidget *parent)  // Конструктор запускает окно с игрой, где экран
                      // обновляется каждые 30 мс.
    : QWidget{parent}, model{}, controller{&model} {
  // Инициализирует базовый класс QWidget с указателем на родительский виджет.
  // Если родитель не указан, объект будет сам по себе. Создаёт объект модели
  // игры SnakeModel. Инициализирует объект контроллера SnakeController,
  // передавая ему указатель на модель игры.
  setFixedSize(
      470, 605);  // Устанавливает фиксированный размер окна 470x605 пикселей.
  setFocusPolicy(Qt::StrongFocus);  // Окно будет перехватывать клавиатурные
                                    // события даже при потере фокуса.
  setWindowTitle("Snake");  // Устанавливает заголовок окна как "Snake".
  timer = new QTimer;  // Создаёт таймер для обновления экрана.
  connect(timer, &QTimer::timeout, this,
          &SnakeWidget::update_paint);  //  Связывает сигнал таймера timeout с
                                        //  методом update_paint, который
                                        //  обновляет изображение на экране.
  timer->start(30);  // Запускает таймер с интервалом в 30 миллисекунд. Это
                     // будет обновлять экран примерно 33 раза в секунду.
}

SnakeWidget::~SnakeWidget() {
  delete timer;
}  // деструктор, Освобождает память, выделенную для таймера.

void SnakeWidget::paintEvent(
    QPaintEvent *e) {  // Этот метод вызывается всякий раз, когда окно должно
                       // перерисоваться.
  Q_UNUSED(e)  // Указывает, что параметр e не используется в методе, что
               // предотвращает предупреждения компилятора.
  QPainter p(this);  // Создаёт объект для рисования на экране.
  p.drawRect(0, 0, 300,
             600);  // Рисует прямоугольник размером 300x600 пикселей.
  controller.updateCurrentState();  // Обновляет состояние игры.
  GameInfo_t inf =
      controller.model->info;  // Получает информацию о текущем состоянии игры
                               // (поле, счёт, уровень, пауза и т.д.).
  for (int i{}; i < 20;
       ++i) {  // рисует поле игры. Если ячейка на поле занята
               // (inf.field[i][j]), то рисуется чёрный квадрат, иначе — белый.
    for (int j{}; j < 10; ++j) {
      if (inf.field[i][j]) {
        p.setBrush(Qt::black);  // Устанавливает цвет кисти в черный.
      } else {
        p.setBrush(Qt::white);  // Устанавливает цвет кисти в белый.
      }
      p.drawRect(30 * j, 30 * i, 30,
                 30);  // Рисует прямоугольник размером 30x30 пикселей.
    }
  }
  QFont font;  // Создаёт объект шрифта.
  font.setPointSize(14);  // Устанавливает размер шрифта в 14 пикселей.
  p.setFont(font);  // Устанавливает шрифт для рисования.
  p.drawText(305, 25, "Next: empty");  // Рисует надпись "Next: empty".
  std::string s =
      "Score: " +
      std::to_string(inf.score);  // Конвертирует целое число в строку.
  p.drawText(305, 55, s.data());  // Рисует строку s на экране.
  std::string hs =
      "High score: " +
      std::to_string(inf.high_score);  // Конвертирует целое число в строку.
  p.drawText(305, 85, hs.data());  // Рисует строку hs на экране.
  std::string l =
      "Level: " +
      std::to_string(inf.level);  // Конвертирует целое число в строку.
  p.drawText(305, 115, l.data());  // Рисует строку l на экране.
  std::string sp =
      "Speed: " +
      std::to_string(inf.speed);  // Конвертирует целое число в строку.
  p.drawText(305, 145, sp.data());  // Рисует строку sp на экране.
  if (inf.pause) {                  // Если игра на паузе
    p.drawText(305, 175, "Pause");  // Рисует строку "Pause" на экране.
  }
}  // Игровое поле перерисовывается при каждом обновлении таймера. На экране
// отображаются чёрные и белые квадраты (игровое поле) и информация об игре
// (счёт, уровень и т.д.).

void SnakeWidget::keyPressEvent(
    QKeyEvent *e) {  // метод обрабатывает нажатия клавиш пользователем. Событие
                     // клавиатуры, передающее информацию о том, какую клавишу
                     // нажал пользователь.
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
  bool hold = (act == Action) ? true : false;
  controller.userInput(
      act, hold);  // Передаёт действие пользователя в контроллер игры.
  update_paint();
  if (act == Terminate) {  // Если нажата клавиша Escape, окно закрывается
    QWidget::close();
  }
}

void SnakeWidget::update_paint() {  // Обновляет изображение на экране.
  repaint();  // Сообщает системе, что окно должно быть перерисовано.
}  // Этот метод вызывается таймером или при нажатии клавиш, чтобы перерисовать
   // игровое поле.