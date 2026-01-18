#ifndef CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_SNAKE_MODEL_HPP_
#define CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_SNAKE_MODEL_HPP_

#include <time.h>  // предоставляет доступ к функциям для работы со временем

#include <algorithm>  // одержит различные алгоритмы (например, сортировка)
#include <random>  // инструменты для генерации случайных чисел

#include "../../library_specification.h"

namespace s21 {

#define WIDTH 10   // ширина игрового поля
#define HEIGTH 20  // высота игрового поля

typedef enum StateSnake_t {  // описывает различные состояния игры "Змейка"
  StartGame,                 // — начало игры.
  Spawn,     // — появление змейки или яблока.
  Moving,    //  — змейка двигается.
  Shifting,  // — змейка завершает движение.
  End        // — конец игры.
} StateSnake_t;

typedef enum Direction {  // описывает возможные направления движения змейки:
                          // вверх, вниз, вправо и влево.
  UpDirection,
  DownDirection,
  RightDirection,
  LeftDirection
} Direction;

class Point {  // описывает точку на игровом поле с координатами x и y. Эти
               // координаты будут использоваться для описания местоположения
               // элементов (змейки, яблока).
 public:
  int x;    // координата x
  int y;    // координата y
  Point();  // конструктор по умолчанию, инициализирует объект Point
  Point(int x, int y);  // инициализирует объект с заданными координатами x и y.
  Point randomPoint(
      std::vector<Point>& snake);  // возвращает случайную точку, не совпадающую
                                   // с координатами змейки, чтобы, например,
                                   // сгенерировать местоположение яблока.
  Point(const Point& other);  // конструктор копирования, создает копию объекта
                              // Point на основе другого объекта Point.
  Point& operator=(
      const Point& other);  // переопределяет оператор присваивания = для
                            // объекта Point, чтобы можно было присваивать
                            // значения от одного объекта Point к другому.
};

class SnakeGame {  // описывает логику игры "Змейка"
 public:
  GameInfo_t info;  // — структура с информацией об игре.
  StateSnake_t state;  // — текущее состояние игры (например, движется ли
                       // змейка, закончилась ли игра).
  std::vector<Point> snake;  // — вектор (список) точек, каждая из которых
                             // представляет часть тела змейки.
  Direction snake_direction;  //  — текущее направление движения змейки.
  Direction next_direction;  // — направление, которое выберет змейка в
                             // следующем шаге.
  Point apple;  // — точка, где находится яблоко.
  bool start;  // — флаг, который указывает, началась ли игра.
  struct timespec last_move_time;  // — переменная для хранения времени
                                   // последнего движения змейки.

  SnakeGame();  // Конструктор, который инициализирует игру. Устанавливаются
                // начальные значения всех полей.
  ~SnakeGame();

  int getSnakeScore(void);  // метод возвращает текущий счет игрока.
  void setSnakeScore(
      int high_score);  // устанавливает максимальный счет для змейки.
  void initStartInfo(
      void);  // инициализирует начальные данные игры, состояние змейки и поля.
  void initSnakeVector(void);  // инициализирует вектор snake, который содержит
                               // начальные координаты тела змейки.
  void randomApple(void);  // Генерирует случайную позицию для яблока, которая
                           // не пересекается с телом змейки.
  void clearField(void);  // очищает игровое поле, удаляя все элементы.
  void connectSnakeAndField(
      void);  // Связывает координаты змейки с игровым полем.
  void connectAppleAndField(
      void);  // Связывает координаты яблока с игровым полем.
  GameInfo_t connectFiguresAndField(
      void);  // Связывает змейку и яблоко с полем и возвращает обновленную
              // информацию о текущем состоянии игры.
  bool checkCollision(void);  // проверяет, произошло ли столкновение змейки с
                              // самим собой или с границами поля.
  void updateInfo(void);  // обновляет информацию об игре (скорость змейки,
                          // количество очков).
  void moveSnake(void);  // перемещает змейку на одно "клетку" в зависимости от
                         // направления её движения.
};
}  // namespace s21

#endif  // CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_SNAKE_MODEL_HPP_