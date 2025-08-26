#include "../includes/settings.h"

namespace s21 {

QVector3D Settings::getColorLinesVec() { return color_lines_vec; }

QVector3D Settings::getColorBackgroundsVec() { return color_background_vec; }
QVector3D Settings::getColorPointsVec() { return color_point_vec; }

ProjectionType Settings::getProjectionType() { return projection_type; }

int Settings::getLineWidth() { return line_width; }

int Settings::getPointSize() { return point_size; }

PointType Settings::getPointType() { return point_type; }

LineType Settings::getLineType() { return line_type; }

void Settings::setColorLinesVec(QVector3D new_color_lines_vec) {
  color_lines_vec = new_color_lines_vec;
}

void Settings::setColorBackgroundsVec(QVector3D new_color_background_vec) {
  color_background_vec = new_color_background_vec;
}

void Settings::setColorPointsVec(QVector3D new_color_points_vec) {
  color_point_vec = new_color_points_vec;
}

void Settings::setProjectionType(ProjectionType type) {
  projection_type = type;
}
void Settings::setPointsType(PointType type) { point_type = type; }
void Settings::setLineType(LineType type) { line_type = type; }

void Settings::setLineWidth(int width) { line_width = width; }

void Settings::setPointSize(int new_point_size) { point_size = new_point_size; }

};  // namespace s21
