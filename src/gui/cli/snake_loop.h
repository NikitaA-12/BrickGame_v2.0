#ifndef C7_BRICKGAME_V_1_0_SNAKE_LOOP_H_
#define C7_BRICKGAME_V_1_0_SNAKE_LOOP_H_

#include <ncurses.h>

#include "../../brick_game/snake/controller/controller.h"

namespace s21 {

class SnakeNcurses {
 private:
  Controller *controller;

 public:
  SnakeNcurses(Controller *controller);  // конструктор класса
  ~SnakeNcurses();

  void game_snake(void);  // функция запускает игру
  UserAction_t getAction(int user_input);  // функция преобразует нажатую
                                           // клавишу в действие пользователя

  void showGame(WINDOW *field, WINDOW *player,
                GameInfo_t game);  // функция обновляет отображение как игрового
                                   // поля, так и информации об игроке
  void showField(
      WINDOW *field,
      GameInfo_t game);  // функция обновляет отображение как игрового поля
  void showInfo(WINDOW *player,
                GameInfo_t game);  // функция обновляет отображение как
                                   // информации об игроке
};

}  // namespace s21

#endif  // C7_BRICKGAME_V_1_0_SNAKE_LOOP_H_