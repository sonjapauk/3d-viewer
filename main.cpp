#include <QApplication>

#include "includes/controller/controller.h"
#include "includes/view/qt_view.h"

int main(int argc, char **argv) {
  QApplication app(argc, argv);

  s21::Model model;

  s21::QtView qt_view;
  s21::Controller controller(model, qt_view);

  qt_view.setController(&controller);
  qt_view.initSettings();
  app.exec();
  return 0;
}
