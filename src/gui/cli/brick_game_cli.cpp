#include "brick_game_cli.h"

int main(void) {
  init_ncurses();
  int key = getch();   // считывает нажатую клавишу
  while (key != 27) {  // пока не нажата клавиша Escape
    erase();
    mvprintw(
        1, 7,
        "BrickGame v2.0");  // выводит надпись в консоль (1 строка, 7 столбец)
    mvprintw(3, 1, "Tetris - Enter \'T\' or \'t\' for start");
    mvprintw(4, 1, "Snake  - Enter \'S\' or \'s\' for start");
    mvprintw(5, 1, "Exit   - Enter \'Esc\'");
    if (key == 't' || key == 'T') {
      clear();        // очищает экран
      game_tetris();  // запускает Tetris
    } else if (key == 's' || key == 'S') {
      clear();
      s21::SnakeGame model{};  // создает объект с игрой
      s21::Controller controller{&model};  // создает объект контроллера
      s21::SnakeNcurses view{&controller};  // создает объект представления
      view.game_snake();  // запускает игру
    }
    key = getch();  // считывает нажатую клавишу
  }
  end_ncurses();  // завершает ncurses
  return 0;
}

void init_ncurses(void) {
  initscr();  // инициализирует библиотеку и переводит терминал в режим, в
              // котором можно работать с окнами и символами, используя ncurses.
  cbreak();  // функция переводит терминал в режим "немедленного ввода"
  noecho();  // отключает отображение вводимых символов в терминале
  keypad(stdscr,
         true);  // включает поддержку функциональных клавиш (например, стрелок)
  timeout(50);  // Устанавливает таймаут для ожидания ввода с клавиатуры. В
                // данном случае, программа будет ждать 50 миллисекунд ввода
                // перед тем, как продолжить выполнение.
  curs_set(0);  // скрывает курсор в терминале
}

void end_ncurses(void) { endwin(); };  // завершает ncurses