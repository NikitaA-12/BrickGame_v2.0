#include "tetris_loop.h"

void game_tetris(void) {
  start_color();  // — инициализирует поддержку цветов в ncurses.
  init_pair(1, COLOR_WHITE, COLOR_WHITE);  //  — создает цветовую пару с белым
                                           //  цветом для текста и фона.
  init_pair(2, COLOR_WHITE, COLOR_WHITE);

  WINDOW *field = newwin(
      22, 22, 0, 0);  // — создаём окно размером 22x22 символа для отображения
                      // игрового поля, которое начинается в позиции (0,0).
  WINDOW *player =
      newwin(12, 18, 0, 24);  // — создаём окно размером 12x18 символов для
                              // отображения информации о следующей фигуре и
                              // других параметров, начиная с позиции (0, 24).

  initAllInfo();  // Инициализация всех данных игры, состояния поля, фигуры,
                  // счёта.
  while (*getState() != End) {  //цикл продолжается, пока состояние игры не End
    int c = getch();  // считывает нажатую клавишу
    UserAction_t user_act =
        getAction(c);  // преобразует нажатую клавишу в действие пользователя
    bool hold = (user_act == Down) ? true : false;  // удерживается ли клавиша
    userInput(user_act, hold);  // Передаем действие пользователя контроллеру

    GameInfo_t display = updateCurrentState();  // Обновляем состояние игры
    showGame(field, player, display);  // отображаем его на экране игровое поле
                                       // и информацию о игроке
  }
  destroyGame();  // завершает игру и освобождает ресурсы, которые были выделены
                  // во время игры
  delwin(field);  // Когда игра завершена, удаляем созданные окна
  delwin(player);
}

void showGame(WINDOW *field, WINDOW *player,
              GameInfo_t game) {  // функция обновляет отображение как игрового
                                  // поля, так и информации об игроке
  showField(field, game);  // обновляем состояние игры
  showNext(player, game);  // отображаем следующую фигуру
  showInfo(player, game);  // отображаем информацию об игроке
}

void showField(
    WINDOW *field,
    GameInfo_t game) {  // функция обновляет отображение как игрового поля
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
  wrefresh(field);  // обновляем состояние игры
}

void showNext(WINDOW *player,
              GameInfo_t game) {  // функция обновляет отображение как
                                  // информации об игроке
  werase(player);
  box(player, 0, 0);
  int **next = game.next;
  if (next) {
    int len = getAllInfo()->next->length;
    for (int i = 0; i < len; i++) {
      for (int j = 0; j < len; j++) {
        if (next[i][j]) {
          wattron(player, COLOR_PAIR(1));
          mvwaddch(player, i + 3, j * 2 + 5, ' ');
          mvwaddch(player, i + 3, j * 2 + 6, ' ');
          wattroff(player, COLOR_PAIR(1));
        }
      }
    }
  }
}

void showInfo(WINDOW *player,
              GameInfo_t game) {  // Очищаем окно с информацией о игроке и
                                  // рисуем вокруг него рамку.
  mvwprintw(player, 1, 1, "NEXT FIGURE");
  mvwprintw(player, 6, 1, "SCORE %d", game.score);
  mvwprintw(player, 7, 1, "HIGH SCORE %d", game.high_score);
  mvwprintw(player, 8, 1, "LEVEL %d", game.level);
  mvwprintw(player, 9, 1, "SPEED %d", game.speed);
  if (game.pause) mvwprintw(player, 10, 1, "PAUSE");
  wrefresh(player);
}

UserAction_t getAction(int user_input) {  // функция преобразует нажатую клавишу
                                          // в действие пользователя
  StateTetris_t *state = getState();
  UserAction_t action = -1;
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
  if ((*state == Spawn || *state == Shifting) && action >= Left &&
      action <= Action) {
    ungetch(user_input);  // если состояние игры не Spawn или Shifting, то
                          // возвращаем нажатую клавишу в буфер ввода
  }
  return action;
}