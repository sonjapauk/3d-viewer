#ifndef _BACKEND_H_
#define _BACKEND_H_

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "../transform_types.h"
#include "settings_handler.h"

using Points = std::vector<float>;
using Faces = std::vector<int>;
using Edges = std::vector<int>;
using PointsCount = int;
using EdgesCount = int;

namespace s21 {

/**
 * @brief Класс, представляющий 3D-фигуру: точки, грани и рёбра.
 */
class Figure {
  Points points{};
  Faces faces{};
  Edges edges{};

 public:
  /**
   * @brief Получить список точек.
   */
  Points getPoints();

  /**
   * @brief Получить список граней.
   */
  Faces getFaces();

  /**
   * @brief Получить список рёбер.
   */
  Edges getEdges();

  /**
   * @brief Установить новые точки.
   */
  void setPoints(Points new_points);

  /**
   * @brief Установить новые грани.
   */
  void setFaces(Faces new_faces);

  /**
   * @brief Установить новые рёбра.
   */
  void setEdges(Edges new_edges);

  /**
   * @brief Получить информацию о количестве точек и рёбер.
   */
  std::pair<PointsCount, EdgesCount> getFigureInfo();
};

/**
 * @brief Класс для отслеживания габаритов (bounding box) модели.
 */
class Boards {
 private:
  float maxes[3]{0};
  float mins[3]{0};
  bool is_initialized{false};

 public:
  /**
   * @brief Проверить, были ли инициализированы границы.
   */
  bool initialized();

  /**
   * @brief Получить максимальные координаты по осям.
   */
  float *getMaxes();

  /**
   * @brief Получить минимальные координаты по осям.
   */
  float *getMins();

  /**
   * @brief Отметить, что границы были инициализированы.
   */
  void wasInitislized();

  /**
   * @brief Инициализировать границу по оси.
   * @param value Значение
   * @param i Индекс
   */
  void initialize(float value, int i);

  /**
   * @brief Сбросить границы.
   */
  void reset();

  /**
   * @brief Получить максимальное абсолютное значение координаты.
   */
  float getAbsoluteMax();
};

/**
 * @brief Класс для чтения и парсинга .obj файлов.
 */
class File {
  Points points{};
  Faces faces{};
  Edges edges{};
  Boards boards{};

 public:
  File();

  /**
   * @brief Считать координаты из файла.
   * @param path Путь к .obj файлу.
   */
  void readCoordinates(std::string path);

  /**
   * @brief Получить точки.
   */
  Points getPoints();

  /**
   * @brief Получить грани.
   */
  Faces getFaces();

  /**
   * @brief Получить рёбра.
   */
  Edges getEdges();

  /**
   * @brief Получить нормализованные точки.
   */
  Points getNormalizedPoints();

 private:
  void addEdges(int points_count, std::set<std::pair<int, int>> &tmp_edges);
  void setPoints(std::vector<std::string> current_file_line);
  void setFaces(std::vector<std::string> current_file_line,
                std::set<std::pair<int, int>> &tmp_edges);
  std::vector<std::string> split(const std::string &str);
  void clear();
};

/**
 * @brief Класс, управляющий матрицей преобразований.
 */
class TransformationMatrix {
  glm::mat4 transormation_matrix{1.0f};
  double scale = 1;

 public:
  /**
   * @brief Получить текущую матрицу.
   */
  glm::mat4 getMatrix();

  /**
   * @brief Применить преобразование.
   * @param type Тип преобразования.
   * @param shift Значение (угол, сдвиг, масштаб).
   */
  void transform(TransformType type, double shift);

  /**
   * @brief Установить пользовательскую матрицу.
   */
  void setMatrix(glm::mat4 matrix);
  void reset();
};

/**
 * @brief Главный backend-класс, управляющий данными, преобразованиями и
 * настройками.
 */
class Backend {
  Figure current_figure;
  File current_obj;
  TransformationMatrix matrix;
  SettingsHandler settings_handler;

 public:
  /**
   * @brief Сохранить текущие настройки.
   */
  void saveSettings();

  /**
   * @brief Устанавливает новые пользовательские настройки конкретного параметра
   * отображени
   * @param parameter Параметр (Params)
   * @param new_value Новое значение
   */
  void setParam(Params parameter, Value new_value);

  /**
   * @brief Получить указатель на настройки.
   */
  Settings *getSettings();

  /**
   * @brief Получает текущие настройки
   */
  Settings *updateSettings();

  /**
   * @brief Загрузить 3D-фигуру из файла.
   */
  void loadFigure(std::string file_name);

  /**
   * @brief Получить текущую фигуру (точки и грани).
   */
  std::pair<Points, Faces> getFigure();

  /**
   * @brief Получить информацию о фигуре (кол-во точек и рёбер).
   */
  std::pair<PointsCount, EdgesCount> getFigureInfo();

  /**
   * @brief Получить матрицу преобразования.
   * @param type Тип преобразования.
   * @param shift Значение сдвига/масштаба/угла поворота.
   */
  glm::mat4 getTransformationMatrix(TransformType type, double shift);

  /**
   * @brief Сохранить скриншот сцены.
   * @param path Путь сохранения.
   * @param image Изображение (QImage).
   */
  void saveScreen(std::string path, QImage image);

  /**
   * @brief Сохранить gif-анимацию.
   * @param path Путь.
   * @param frames Кадры (вектор RGB-байтов).
   * @param width Ширина.
   * @param height Высота.
   * @param delay Задержка между кадрами.
   */
  void saveGif(std::string path, std::vector<std::vector<uint8_t>> frames,
               int width, int height, int delay);
};

}  // namespace s21

#endif
