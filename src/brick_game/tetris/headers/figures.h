#ifndef C7_BRICKGAME_V_1_0_FIGURES_H_
#define C7_BRICKGAME_V_1_0_FIGURES_H_

#include <stdlib.h>  // выделение памяти и динамическое освобождение памяти
#include <time.h>    // время в миллисекундах

#include "objects.h"  // структуры и функции объектов
#include "tetris.h"   // структуры и функции игры

Figure_t *randomFigure(void);  // функция создания случайной фигуры
void freeFigure(Figure_t *figure);  // функция освобождения памяти
int getLength(int id);  // функция получения длины фигуры
int **getFigure(int id, int length);  // функция получения координат фигуры

bool moveLeft(AllInfo_t *info);  // функция движения фигуры влево
bool moveRight(AllInfo_t *info);  // функция движения фигуры вправо
bool moveDown(AllInfo_t *info);  // функция движения фигуры вниз
void rotation(AllInfo_t *info);  // функция поворота фигуры

void connectionFigure(AllInfo_t *info);  // функция подключения фигуры к игре
void spawnFigure(AllInfo_t *info);  // функция создания случайной фигуры

int **initMatrix(int rows, int cols);  // функция инициализации матрицы
void freeMatrix(int **matrix, int length);  // функция освобождения памяти

#endif  // C7_BRICKGAME_V_1_0_FIGURES_H_