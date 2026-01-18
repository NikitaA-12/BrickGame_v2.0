#ifndef C7_BRICKGAME_V_1_0_FSM_H_
#define C7_BRICKGAME_V_1_0_FSM_H_

#include "objects.h"  // общие данные или функции, используемые в разных частях игры.

GameInfo_t updateCurrentState(void);  // процедура обновления состояния игры
void userInput(UserAction_t action,
               bool hold);  // процедура ввода действия пользователя

#endif  // C7_BRICKGAME_V_1_0_FSM_H_