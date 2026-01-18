#include "controller.h"  // подключает интерфейс контроллера. Контроллер управляет действиями в игре на основе ввода пользователя.

namespace s21 {

Controller::Controller(SnakeGame *model)
    : model{model} {
}  // выполняется инициализация поля model с использованием списка
   // инициализации. Это связывает контроллер с конкретной моделью игры, чтобы
   // он мог управлять состоянием игры.
Controller::~Controller() {}

void Controller::userInput(
    UserAction_t action,
    bool hold) {  // обрабатывает действия пользователя. action: действие,
                  // которое совершил пользователь. hold: показывает,
                  // удерживается ли действие.
  auto state = model->state;
  auto pause = model->info.pause;
  switch (action) {
    case Start:
      model->start =
          true;  // игра запускается, и в модели устанавливается флаг start.
      break;
    case Pause:
      if (state != StartGame)
        model->info.pause =
            !pause;  // игра на паузе, и в модели устанавливается флаг pause.
      break;
    case Terminate:
      model->state =
          End;  // игра завершается, и её состояние изменяется на End.
      break;
    case Left:
      if (model->snake_direction != RightDirection) {
        model->next_direction = LeftDirection;
      }
      break;
    case Right:
      if (model->snake_direction != LeftDirection) {
        model->next_direction = RightDirection;
      }
      break;
    case Up:
      if (model->snake_direction != DownDirection) {
        model->next_direction = UpDirection;
      }
      break;
    case Down:
      if (model->snake_direction != UpDirection) {
        model->next_direction = DownDirection;
      }
      break;
    case Action:
      if (hold) model->moveSnake();
      break;
    default:
      break;
  }
}

GameInfo_t
Controller::updateCurrentState() {  // обновляет текущее состояние игры.
  if (!model->info.pause && model->start) {
    struct timespec current;  // текущая системная дата и время.
    double difference;
    switch (model->state) {
      case StartGame:
        model->initStartInfo();  // Если игра только что началась,
                                 // инициализируется стартовое состояние
                                 // (initStartInfo), а состояние игры
                                 // переключается на Moving (движение).
        model->state = Moving;
        break;
      case Spawn:
        model->randomApple();  // Если состояние игры Spawn, генерируется
                               // случайное расположение яблока (randomApple), и
                               // игра снова переходит в состояние движения.
        model->state = Moving;
        break;
      case Shifting:  // Если игра находится в состоянии Shifting, змейка
                      // перемещается.
        model->moveSnake();
        break;
      case Moving:
        clock_gettime(CLOCK_REALTIME,
                      &current);  // Если игра находится в состоянии Moving,
                                  // рассчитывается, сколько времени прошло с
                                  // последнего движения змейки
        difference =
            (current.tv_sec - model->last_move_time.tv_sec) * 1000 +
            (current.tv_nsec - model->last_move_time.tv_nsec) / 1000000;
        if (difference >= model->info.speed) {
          model->state = Shifting;
        }
        break;
      case End:  // Если игра завершена, поле очищается, а змейка сбрасывается.
        model->clearField();
        model->snake.clear();
        break;
      default:
        break;
    }
  }
  model->connectFiguresAndField();  // После обновления состояния игра связывает
                                    // фигуры и поле
  return model->info;
}

}  // namespace s21