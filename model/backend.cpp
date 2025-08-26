#include "../includes/model/backend.hpp"

#include <QImage>
#include <algorithm>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../external/gif.h"

namespace s21 {

std::pair<Points, Edges> Backend::getFigure() {
  return {current_figure.getPoints(), current_figure.getEdges()};
}

void Backend::loadFigure(std::string file_name) {
  current_obj.readCoordinates(file_name);

  current_figure.setPoints(current_obj.getNormalizedPoints());
  current_figure.setFaces(current_obj.getFaces());
  current_figure.setEdges(current_obj.getEdges());

  matrix.reset();
}

glm::mat4 Backend::getTransformationMatrix(TransformType type, double shift) {
  matrix.transform(type, shift);
  return matrix.getMatrix();
}

std::pair<PointsCount, EdgesCount> Backend::getFigureInfo() {
  return current_figure.getFigureInfo();
}

void Backend::saveSettings() {
  settings_handler.saveSettings("settings/settings.txt");
}

void Backend::setParam(Params parameter, Value new_value) {
  settings_handler.setParam(parameter, new_value);
}

Settings *Backend::getSettings() {
  settings_handler.loadSettings("settings/settings.txt");
  return settings_handler.getSettings();
}

Settings *Backend::updateSettings() { return settings_handler.getSettings(); }

void Backend::saveScreen(std::string path, QImage image) {
  char *new_path = (std::to_address(path.begin()));
  image.save(new_path);
}

void Backend::saveGif(std::string path,
                      std::vector<std::vector<uint8_t>> frames, int width,
                      int height, int delay) {
  GifWriter writer = {};

  if (GifBegin(&writer, path.c_str(), width, height, delay)) {
    for (const auto &frame : frames) {
      GifWriteFrame(&writer, frame.data(), width, height, delay);
    }

    GifEnd(&writer);
  }
}

File::File() {
  points.reserve(100000);
  faces.reserve(100000);
}

Points File::getNormalizedPoints() {
  float *maxes = boards.getMaxes();
  float *mins = boards.getMins();

  float shifts[3]{0};

  for (int i = 0; i < 3; i++) {
    shifts[i] = (maxes[i] + mins[i]) / 2;
    maxes[i] -= shifts[i];
    mins[i] -= shifts[i];
  }

  Points normalized_points = points;

  for (int i = 0; i < normalized_points.size(); ++i) {
    normalized_points[i] -= shifts[i % 3];
  }

  float absolute_max = boards.getAbsoluteMax();
  float normalization_coefficient = NORMALIZED_BOARDS / absolute_max;

  for (int i = 0; i < normalized_points.size(); ++i) {
    normalized_points[i] *= normalization_coefficient;
  }

  return normalized_points;
}

std::vector<std::string> File::split(const std::string &str) {
  std::istringstream iss(str);
  std::vector<std::string> result;
  std::string word;

  while (iss >> word) {
    result.push_back(word);
  }

  return result;
}

void File::clear() {
  while (!points.empty()) {
    points.pop_back();
  }

  while (!faces.empty()) {
    faces.pop_back();
  }

  edges.clear();
  boards.reset();
}

void File::readCoordinates(std::string path) {
  clear();

  std::ifstream in;
  in.open(path);

  if (in.is_open()) {
    std::string line;
    std::set<std::pair<int, int>> tmp_edges;

    while (std::getline(in, line)) {
      std::vector<std::string> current_str = split(line);

      if (current_str.empty()) {
        continue;
      }

      if (current_str[0][0] == 'v' && current_str[0].length() == 1) {
        setPoints(current_str);
      } else if (current_str[0][0] == 'f' && current_str[0].length() == 1) {
        setFaces(current_str, tmp_edges);
      }
    }

    for (auto it = tmp_edges.begin(); it != tmp_edges.end(); ++it) {
      edges.push_back((*it).first);
      edges.push_back((*it).second);
    }
  }
}

void File::setPoints(std::vector<std::string> current_file_line) {
  if (current_file_line.size() < 4 || current_file_line.size() > 5) {
    throw std::invalid_argument("неверное количество точек");
  }

  try {
    float *maxes = boards.getMaxes();
    float *mins = boards.getMins();

    for (int i = 1; i < 4; i++) {
      float coord = std::stof(current_file_line[i]);
      points.push_back(coord);

      if (!boards.initialized()) {
        boards.initialize(coord, i);
      }

      if (coord > maxes[(i - 1) % 3]) {
        maxes[(i - 1) % 3] = coord;
      } else if (coord < mins[(i - 1) % 3]) {
        mins[(i - 1) % 3] = coord;
      }
    }

    boards.wasInitislized();
  } catch (...) {
    throw;
  }
}

void File::setFaces(std::vector<std::string> current_file_line,
                    std::set<std::pair<int, int>> &tmp_edges) {
  try {
    int line_size = current_file_line.size();

    for (int i = 1; i < line_size; i++) {
      int idx = std::stoi(current_file_line[i]);

      if (idx < 0) {
        faces.push_back((points.size() / 3) + idx);  // v 1 2 3 4
      } else {                                       // 3 4 5 6
        faces.push_back(idx - 1);
      }
    }

    addEdges(line_size - 1, tmp_edges);
  } catch (...) {
    throw;
  }
}

void File::addEdges(int points_count,
                    std::set<std::pair<int, int>> &tmp_edges) {
  for (int i = 0; i < points_count; ++i) {
    int a = faces[(faces.size() - 1) - (i % points_count)];  // 0 1 2
    int b = faces[(faces.size() - 1) - ((i + 1) % points_count)];

    if (a > b) {
      std::swap(a, b);
    }

    tmp_edges.insert({a, b});
  }
}

Points File::getPoints() { return points; }
Faces File::getFaces() { return faces; }
Edges File::getEdges() { return edges; }

Points Figure::getPoints() { return points; }
Faces Figure::getFaces() { return faces; }
Edges Figure::getEdges() { return edges; }

void Figure::setPoints(Points new_points) { points = new_points; }
void Figure::setFaces(Faces new_faces) { faces = new_faces; }
void Figure::setEdges(Edges new_edges) { edges = new_edges; }

std::pair<PointsCount, EdgesCount> Figure::getFigureInfo() {
  return {points.size() / 3, edges.size() / 2};
}

void TransformationMatrix::transform(TransformType type, double shift) {
  switch (type) {
    case TransformType::MOVE_X:
      transormation_matrix =
          glm::translate(transormation_matrix, glm::vec3(1.0f * shift, 0, 0));
      break;
    case TransformType::MOVE_Y:
      transormation_matrix =
          glm::translate(transormation_matrix, glm::vec3(0, 1.0f * shift, 0));
      break;
    case TransformType::MOVE_Z:
      transormation_matrix =
          glm::translate(transormation_matrix, glm::vec3(0, 0, 1.0f * shift));
      break;
    case TransformType::ROTATE_X:
      transormation_matrix =
          glm::rotate(transormation_matrix, glm::radians((float)shift),
                      glm::vec3(1.0f, 0, 0));
      break;
    case TransformType::ROTATE_Y:
      transormation_matrix =
          glm::rotate(transormation_matrix, glm::radians((float)shift),
                      glm::vec3(0, 1.0f, 0));
      break;
    case TransformType::ROTATE_Z:
      transormation_matrix =
          glm::rotate(transormation_matrix, glm::radians((float)shift),
                      glm::vec3(0, 0, 1.0f));
      break;
    case TransformType::SCALE:
      scale = shift;
      break;
  }
}

glm::mat4 TransformationMatrix::getMatrix() {
  return glm::scale(transormation_matrix, glm::vec3((float)scale));
}

void TransformationMatrix::setMatrix(glm::mat4 matrix) {
  transormation_matrix = matrix;
}

void TransformationMatrix::reset() {
  transormation_matrix = glm::mat4(1.0f);
  scale = 1;
}

float Boards::getAbsoluteMax() {
  float max = *std::max_element(std::begin(maxes), std::end(maxes));
  float min = *std::min_element(std::begin(mins), std::end(mins));

  return -min < max ? max : -min;
}

void Boards::reset() {
  is_initialized = false;

  for (int i = 0; i < 3; i++) {
    maxes[i] = 0;
    mins[i] = 0;
  }
}

bool Boards::initialized() { return is_initialized; }

float *Boards::getMaxes() { return maxes; }

float *Boards::getMins() { return mins; }

void Boards::wasInitislized() { is_initialized = true; }

void Boards::initialize(float value, int i) {
  maxes[i - 1] = mins[i - 1] = value;
}

}  // namespace s21
