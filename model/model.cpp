#include "../includes/model/model.h"

#include <QImage>
#include <string>
#include <utility>

namespace s21 {

void Model::loadFigure(std::string file_name) { backend.loadFigure(file_name); }

std::pair<Points, Edges> Model::getFigure() { return backend.getFigure(); }

std::pair<PointsCount, EdgesCount> Model::getFigureInfo() {
  return backend.getFigureInfo();
}

glm::mat4 Model::moveFigure(TransformType type, double shift) {
  return backend.getTransformationMatrix(type, shift);
}

Settings* Model::getSettings() { return backend.getSettings(); }

Settings* Model::updateSettings() { return backend.updateSettings(); };

void Model::setParam(Params parameter, Value new_value) {
  backend.setParam(parameter, new_value);
}

void Model::saveSettings() { backend.saveSettings(); }

void Model::saveScreen(std::string path, QImage image) {
  backend.saveScreen(path, image);
}

void Model::saveGif(std::string path, std::vector<std::vector<uint8_t>> frames,
                    int width, int height, int delay) {
  backend.saveGif(path, frames, width, height, delay);
}

}  // namespace s21
