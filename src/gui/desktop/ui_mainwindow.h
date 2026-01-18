// код интерфейса пользователя (UI) на основе XML-файла .ui, созданного с
// помощью графического редактора Qt Designer. описывает визуальный интерфейс
// приложения

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

// необходимые библиотеки из фреймворка Qt, такие как QApplication (для запуска
// приложения), QMainWindow (главное окно), QPushButton (кнопки)
#include <QtCore/QVariant>  // Библиотека Qt, содержащая базовые типы данных и функции для работы с ними.
#include <QtWidgets/QApplication>  // Библиотека Qt, предоставляющая функции для запуска приложения.
#include <QtWidgets/QGridLayout>  // Библиотека Qt, предоставляющая функции для создания сетки (макета) в виджете.
#include <QtWidgets/QLabel>  // Библиотека Qt, предоставляющая функции для отображения текста.
#include <QtWidgets/QMainWindow>  // Библиотека Qt, предоставляющая функции для создания главного окна.
#include <QtWidgets/QPushButton>  // Библиотека Qt, предоставляющая функции для создания кнопок.
#include <QtWidgets/QSpacerItem>  // Библиотека Qt, предоставляющая функции для создания разделителя.
#include <QtWidgets/QWidget>  // Библиотека Qt, предоставляющая функции для создания виджетов.

QT_BEGIN_NAMESPACE  // далее будет использоваться пространство имён QT

    class Ui_MainWindow {  // содержит все элементы интерфейса главного окна
                           // приложения. Этот класс будет использоваться для
                           // создания и управления интерфейсом.
 public:
  QWidget
      *centralwidget;  // Главный виджет, содержащий все элементы интерфейса.
  QWidget *gridLayoutWidget;  // Виджет, который будет содержать сетку для
                              // размещения кнопок.
  QGridLayout
      *gridLayout;  // Сетка (QGridLayout), в которой кнопки будут расположены.
  QPushButton *snakeButton;  // Кнопка "SNAKE" для запуска игры "Змейка".
  QPushButton *tetrisButton;  // Кнопка "TETRIS" для запуска игры "Тетрис".
  QSpacerItem *horizontalSpacer;  // Промежуток между кнопками для оформления.
  QLabel *label;  // Метка, отображающая текст "Brick Game v2.0" в верхней части
                  // окна.

  void setupUi(
      QMainWindow *MainWindow) {  // метод используется для создания и настройки
                                  // элементов интерфейса главного окна. Он
                                  // принимает указатель на объект MainWindow —
                                  // это главное окно приложения.
    if (MainWindow->objectName()
            .isEmpty())  // Если у окна не установлено имя объекта, оно получает
                         // имя "MainWindow", чтобы можно было ссылаться на неё.
      MainWindow->setObjectName(
          "MainWindow");  // Устанавливает имя объекта MainWindow.
    MainWindow->resize(300,
                       243);  // Устанавливает размеры главного окна (ширина 300
                              // пикселей и высота 243 пикселя) и минимальный
                              // размер окна по ширине (300 пикселей).
    MainWindow->setMinimumSize(QSize(300, 0));
    centralwidget = new QWidget(
        MainWindow);  // Создаёт основной виджет для окна, на котором будут
                      // размещены другие элементы. Основная панель, на которую
                      // можно прикреплять другие элементы (например, кнопки или
                      // метки).
    centralwidget->setObjectName(
        "centralwidget");  // Устанавливает имя объекта основного виджета.
    gridLayoutWidget =
        new QWidget(centralwidget);  // Создаёт виджет для размещения сетки и
                                     // саму сетку. Также задаёт размеры сетки.
    gridLayoutWidget->setObjectName(
        "gridLayoutWidget");  // Устанавливает имя объекта виджета сетки.
    gridLayoutWidget->setGeometry(QRect(
        10, 130, 281, 51));  // Устанавливает положение и размеры виджета сетки.
    gridLayout = new QGridLayout(
        gridLayoutWidget);  // Создаёт сетку (QGridLayout) внутри виджета сетки.
    gridLayout->setObjectName(
        "gridLayout");  // Устанавливает имя объекта сетки.
    gridLayout->setContentsMargins(0, 0, 0,
                                   0);  // Устанавливает отступы внутри сетки.
    snakeButton = new QPushButton(
        gridLayoutWidget);  // Создаёт кнопку с надписью "SNAKE".
    snakeButton->setObjectName(
        "snakeButton");  // Устанавливает имя объекта кнопки.
    QSizePolicy sizePolicy(
        QSizePolicy::Policy::Minimum,  // Устанавливает размеры кнопки.
        QSizePolicy::Policy::Preferred);
    sizePolicy.setHorizontalStretch(
        0);  // Устанавливает горизонтальный отступ между кнопками.
    sizePolicy.setVerticalStretch(
        0);  // Устанавливает вертикальный отступ между кнопками.
    sizePolicy.setHeightForWidth(
        snakeButton->sizePolicy()
            .hasHeightForWidth());  // Устанавливает ширину кнопки.
    snakeButton->setSizePolicy(sizePolicy);  // Устанавливает размеры кнопки.

    gridLayout->addWidget(snakeButton, 0, 2, 1,
                          1);  // Добавляет кнопку в сетку.

    tetrisButton = new QPushButton(
        gridLayoutWidget);  // Создаёт кнопку с надписью "TETRIS".
    tetrisButton->setObjectName(
        "tetrisButton");  // Устанавливает имя объекта кнопки.
    sizePolicy.setHeightForWidth(  // Устанавливает ширину кнопки.
        tetrisButton->sizePolicy().hasHeightForWidth());
    tetrisButton->setSizePolicy(sizePolicy);  // Устанавливает размеры кнопки.

    gridLayout->addWidget(tetrisButton, 0, 0, 1,
                          1);  // Добавляет кнопку в сетку.

    horizontalSpacer = new QSpacerItem(
        10, 20,
        QSizePolicy::Policy::Fixed,  // Создаёт промежуток между кнопками.
        QSizePolicy::Policy::Minimum);

    gridLayout->addItem(horizontalSpacer, 0, 1, 1,
                        1);  // Добавляет промежуток в сетку.

    label = new QLabel(
        centralwidget);  // Создаёт метку с надписью "Brick_Game_v2.0".
    label->setObjectName("label");  // Устанавливает имя объекта метки.
    label->setGeometry(
        QRect(40, 50, 216, 50));  // Устанавливает положение и размеры метки.
    QFont font;  // Создаёт шрифт метки.
    font.setFamilies({QString::fromUtf8(
        "Noto Mono")});  // Устанавливает название шрифта метки.
    font.setPointSize(18);  // Устанавливает размер шрифта метки.
    font.setBold(true);  // Устанавливает начертание шрифта метки.
    font.setItalic(false);  // Устанавливает жирность шрифта метки.
    font.setUnderline(false);  // Устанавливает подчеркивание шрифта метки.
    font.setStrikeOut(false);  // Устанавливает зачеркивание шрифта метки.
    label->setFont(font);  // Устанавливает шрифт метки.
    label->setTextFormat(Qt::PlainText);  // Устанавливает формат текста метки.
    MainWindow->setCentralWidget(
        centralwidget);  // Устанавливает центральный виджет окна.

    retranslateUi(MainWindow);  // Устанавливает надписи в интерфейсе.

    QMetaObject::connectSlotsByName(
        MainWindow);  // Подключает слоты к сигналам.
  }                   // setupUi

  void retranslateUi(
      QMainWindow *MainWindow) {  // Устанавливает надписи в интерфейсе.
    MainWindow->setWindowTitle(  // Устанавливает заголовок окна.
        QCoreApplication::translate("MainWindow", "Brick Game v2.0",
                                    nullptr));  // Заголовок окна.
    snakeButton->setText(  // Устанавливает надпись на кнопке.
        QCoreApplication::translate("MainWindow", "SNAKE",
                                    nullptr));  // Надпись на кнопке.
    tetrisButton->setText(  // Устанавливает надпись на кнопке.
        QCoreApplication::translate("MainWindow", "TETRIS",
                                    nullptr));  // Надпись на кнопке.
    label->setText(  // Устанавливает надпись на метке.
        QCoreApplication::translate("MainWindow", "Brick Game v2.0",
                                    nullptr));  //  Надпись на метке.
  }                                             // retranslateUi
};

namespace Ui {  // Содержит все элементы интерфейса главного окна приложения.
class MainWindow : public Ui_MainWindow {};
}  // namespace Ui

QT_END_NAMESPACE

#endif  // UI_MAINWINDOW_H