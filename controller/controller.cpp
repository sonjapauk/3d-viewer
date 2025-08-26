#include "../includes/controller/controller.h"

#include <string>

#include "model/backend.hpp"

namespace s21 {

Controller::Controller(Model &tmp_model, IView &v)
    : model(tmp_model), view(v) {}

void Controller::UIEventLoadFigure(std::string file_name) {
  model.loadFigure(file_name);
}

void Controller::UIEventGetFigureInfo() {
  std::pair<PointsCount, EdgesCount> figure_info = model.getFigureInfo();
  view.printInfo(figure_info);
}

void Controller::UIEventGetFigure() {
  std::pair<Points, Edges> figure = model.getFigure();
  view.printFigure(figure);
}

void Controller::UIEventTransformFigure(TransformType type, double shift) {
  glm::mat4 transforamtion_matrix = model.moveFigure(type, shift);
  view.printMoved(transforamtion_matrix);
}

void Controller::UIEventSaveSettings() { model.saveSettings(); }

void Controller::UIEventSetSettings(Params parameter, Value new_value) {
  model.setParam(parameter, new_value);
  view.updateSettings(*model.updateSettings());
}

void Controller::UIEventGetSettings() {
  view.setSettings(*model.getSettings());
}

void Controller::UIEventSaveScreen() {
  QString path = view.getSaveScreenPath();

  if (!path.isEmpty()) {
    QImage image = view.grabScreen();
    model.saveScreen(path.toStdString(), image);
  }
}

void Controller::UIEventRecordGif() {
  const int width = 640;
  const int height = 480;
  const int fps = 10;
  const int duration_sec = 5;
  const int frame_delay_ms = 1000 / fps;
  const int frame_count = fps * duration_sec;

  std::string path = view.getSaveGifPath().toStdString();
  if (!path.empty()) {
    auto frames =
        view.recordFramesForGif(frame_count, frame_delay_ms, width, height);

    if (!frames.empty()) {
      model.saveGif(path, frames, width, height, frame_delay_ms / fps);
    }
  }
}
}  // namespace s21
