#ifndef C7_BRICKGAME_V_1_0_TETRIS_LOOP_H_
#define C7_BRICKGAME_V_1_0_TETRIS_LOOP_H_

#include <ncurses.h>

#include "../../brick_game/tetris/headers/tetris.h"

void game_tetris(void);  // функция запускает игру
UserAction_t getAction(int user_input);  // функция преобразует нажатую клавишу
                                         // в действие пользователя

void showGame(WINDOW *field, WINDOW *player,
              GameInfo_t game);  // функция обновляет отображение как игрового
                                 // поля, так и информации об игроке
void showField(
    WINDOW *field,
    GameInfo_t game);  // функция обновляет отображение как игрового поля
void showNext(
    WINDOW *player,
    GameInfo_t game);  // функция обновляет отображение как информации об игроке
void showInfo(
    WINDOW *player,
    GameInfo_t game);  // функция обновляет отображение как информации об игроке

#endif  // C7_BRICKGAME_V_1_0_TETRIS_LOOP_H_