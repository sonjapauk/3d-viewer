#ifndef _SETTINGS_
#define _SETTINGS_

#include <QOpenGLShaderProgram>

namespace s21 {

/**
 * @brief Начальный размер точек.
 */
constexpr float INIT_POINTS_SIZE = 5;

/**
 * @brief Тип проекции камеры.
 */
enum class ProjectionType {
  PERSPECTIVE,  ///< Перспективная проекция
  ORTHOGRAPHIC  ///< Ортографическая проекция
};

/**
 * @brief Тип отображения точек.
 */
enum class PointType {
  NONE,    ///< Точки не отображаются
  CIRCLE,  ///< Круглые точки
  SQUARE   ///< Квадратные точки
};

/**
 * @brief Тип отображения линий.
 */
enum class LineType {
  CASUAL,      ///< Обычные линии
  DOTTED_LINE  ///< Пунктирные линии
};

/**
 * @brief Тип настройки.
 */
enum class SettingType {
  POINTS_SIZE,  ///< Размер точек
  LINE_SIZE,    ///< Размер линий
  POINTS_TYPE   ///< Тип точек
};

/**
 * @brief Тип параметров отображения.
 */
enum class Params {
  LINE_COLOR,
  POINTS_COLOR,
  BACKGROUND_COLOR,
  LINE_SIZE,
  POINTS_SIZE,
  PROJECTION,
  LINE_TYPE,
  POINT_TYPE
};

using Value = std::variant<QVector3D, ProjectionType, PointType, LineType, int>;

/**
 * @brief Класс для хранения и управления настройками отображения.
 */
class Settings {
 private:
  QVector3D color_lines_vec{1.0f, 0.0f, 0.0f};       ///< Цвет линий
  QVector3D color_background_vec{0.1f, 0.1f, 0.1f};  ///< Цвет фона
  QVector3D color_point_vec{1.0f, 0.1f, 0.1f};       ///< Цвет точек

  ProjectionType projection_type =
      ProjectionType::ORTHOGRAPHIC;        ///< Тип проекции
  PointType point_type = PointType::NONE;  ///< Тип точек
  LineType line_type = LineType::CASUAL;   ///< Тип линий

  int line_width = 1;  ///< Толщина линий
  int point_size = 5;  ///< Размер точек

 public:
  /** @name Геттеры */
  ///@{
  QVector3D getColorLinesVec();
  QVector3D getColorBackgroundsVec();
  QVector3D getColorPointsVec();
  ProjectionType getProjectionType();
  int getLineWidth();
  int getPointSize();
  PointType getPointType();
  LineType getLineType();
  ///@}

  /** @name Сеттеры */
  ///@{
  void setColorLinesVec(QVector3D new_color_lines_vec);
  void setColorBackgroundsVec(QVector3D new_color_background_vec);
  void setColorPointsVec(QVector3D new_color_points_vec);

  void setProjectionType(ProjectionType type);
  void setPointsType(PointType type);
  void setLineType(LineType type);

  void setLineWidth(int width);
  void setPointSize(int new_point_size);
  ///@}
};

}  // namespace s21

#endif
