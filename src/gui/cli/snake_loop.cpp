#include "snake_loop.h"

namespace s21 {
// конструктор класса SnakeNcurses
SnakeNcurses::SnakeNcurses(Controller *c)
    : controller{c} {};  // 1 — указатель на контроллер, который управляет
                         // состоянием игры. 2 — список инициализации, который
                         // присваивает переданный указатель полю класса.
SnakeNcurses::~SnakeNcurses(){};

// Включаем поддержку цвета с помощью start_color(), а затем настраиваем две
// цветовые пары 1 и 2. Здесь обе пары настроены на использование белого цвета
// для текста и фона.
void SnakeNcurses::game_snake(void) {
  start_color();
  init_pair(1, COLOR_WHITE, COLOR_WHITE);
  init_pair(2, COLOR_WHITE, COLOR_WHITE);

  WINDOW *field =
      newwin(22, 22, 0,
             0);  // — это окно 22x22 символов, где отображается игровое поле.
  WINDOW *player = newwin(
      12, 18, 0,
      24);  // — это окно 12x18 символов, где отображается информация о игроке.

  while (controller->model->state != s21::End) {  // пока игра не закончена
    timeout(50);  // 0 миллисекунд для ожидания ввода пользователя
    int c = getch();    // считывает нажатую клавишу
    bool hold = false;  // удерживается ли клавиша
    UserAction_t user_act = getAction(c);
    if (user_act == Action) hold = true;
    controller->userInput(user_act,
                          hold);  // Передаем действие пользователя контроллеру
    GameInfo_t display =
        controller->updateCurrentState();  // обновляем текущее состояние игры
    showField(field, display);  // отображаем его на экране игровое поле
    showInfo(player, display);  // отображаем его на экране информацию о игроке
  }

  delwin(field);  // Когда игра завершена, удаляем созданные окна
  delwin(player);
};
UserAction_t SnakeNcurses::getAction(
    int user_input) {  // преобразует нажатую клавишу (user_input) в действие
                       // пользователя (UserAction_t), которое затем
                       // используется для управления игрой.
  UserAction_t action;
  switch (user_input) {
    case KEY_UP:
      action = Up;
      break;
    case KEY_LEFT:
      action = Left;
      break;
    case KEY_RIGHT:
      action = Right;
      break;
    case KEY_DOWN:
      action = Down;
      break;
    case ' ':
      action = Action;
      break;
    case '\n':
      action = Start;
      break;
    case 27:
      action = Terminate;
      break;
    case 'p':
    case 'P':
      action = Pause;
      break;
    default:
      break;
  }
  return action;
};

void SnakeNcurses::showGame(
    WINDOW *field, WINDOW *player,
    GameInfo_t game) {  // функция обновляет отображение как игрового поля, так
                        // и информации об игроке
  showField(field, game);
  showInfo(player, game);
};

// Перебираем массив координат поля и, если на месте стоит какой-то объект
// (змейка или яблоко), заполняем его символами пробела с использованием
// цветовой пары 1 (белый цвет).
void SnakeNcurses::showField(
    WINDOW *field,
    GameInfo_t game) {  // Очищаем окно игрового поля (werase(field)), затем
                        // рисуем рамку вокруг поля с помощью box().
  werase(field);
  box(field, 0, 0);
  int **coordinates = game.field;
  if (coordinates) {
    for (int i = 0; i < 20; i++) {
      for (int j = 0; j < 10; j++) {
        if (coordinates[i][j]) {
          wattron(field, COLOR_PAIR(1));
          mvwaddch(field, i + 1, j * 2 + 1, ' ');
          mvwaddch(field, i + 1, j * 2 + 2, ' ');
          wattroff(field, COLOR_PAIR(1));
        }
      }
    }
  }
  wrefresh(
      field);  // Обновляем содержимое окна, чтобы изменения стали видимыми.
};

void SnakeNcurses::showInfo(
    WINDOW *info, GameInfo_t game) {  // Очищаем окно с информацией о игроке и
                                      // рисуем вокруг него рамку.
  werase(info);
  box(info, 0, 0);
  mvwprintw(info, 1, 1, "NEXT");  // — следующая фигура
  mvwprintw(info, 6, 1, "SCORE %d", game.score);  // — счёт игрока
  mvwprintw(info, 7, 1, "HIGH SCORE %d", game.high_score);  // — рекорд игрока
  mvwprintw(info, 8, 1, "LEVEL %d", game.level);  // — уровень игрока
  mvwprintw(info, 9, 1, "SPEED %d", game.speed);  // — скорость игрока
  if (game.pause) mvwprintw(info, 10, 1, "PAUSE");  // — пауза
  wrefresh(info);
};

}  // namespace s21