
#include <QColorDialog>
#include <cstddef>
#include <string>
#include <utility>

#include "../includes/view/qt_view.h"
#include "settings.h"
#include "transform_types.h"

namespace s21 {

QToolButton *ControlPanel::getTransformButton(Arrow arrow, TransformType type) {
  return transform_panel->getButton(arrow, type);
}

QDoubleSpinBox *ControlPanel::getTransformSpinBox(TransformType type) {
  return transform_panel->getSpinBox(type);
}

ControlPanel::ControlPanel(QWidget *parent) : QWidget(parent) {
  QVBoxLayout *layout = new QVBoxLayout(this);
  layout->setSpacing(25);

  info_box = new QGroupBox("ИНФОРМАЦИЯ О ФИГУРЕ:", this);
  info_box->setFixedSize(INFO_BOX_WIDTH, 150);

  QVBoxLayout *info_layout = new QVBoxLayout(info_box);

  points_count = new QLabel(this);
  edges_count = new QLabel(this);
  file_name = new QLabel(this);

  file_name->setWordWrap(true);

  info_layout->addWidget(points_count);
  info_layout->addWidget(edges_count);
  info_layout->addWidget(file_name);

  layout->addWidget(info_box);

  load_file_button = new QPushButton("Выбрать файл", this);
  save_screen_button = new QPushButton("Сохранить скриншот", this);
  save_gif_button = new QPushButton("Сохранить GIF", this);

  projection_button = new QPushButton("Ортография", this);
  projection_button->setCheckable(true);

  color_lines_button = new QPushButton("Выбрать цвет модели");
  color_background_button = new QPushButton("Выбрать цвет фона");
  color_points_button = new QPushButton("Выбрать цвет точек");

  layout->addWidget(load_file_button);
  layout->addWidget(save_screen_button);
  layout->addWidget(save_gif_button);
  layout->addWidget(projection_button);
  layout->addWidget(color_lines_button);
  layout->addWidget(color_background_button);
  layout->addWidget(color_points_button);

  points_type = new PointsType("Тип точек");
  layout->addWidget(points_type);

  lines_type = new LinesType("Тип линии");
  layout->addWidget(lines_type);

  setting_panel = new SettingPanel(this);
  layout->addWidget(setting_panel);

  transform_panel = new TransformPanel(this);
  layout->addWidget(transform_panel);

  layout->addStretch();
}

QPushButton *ControlPanel::getLoadFileButton() const {
  return load_file_button;
}

QPushButton *ControlPanel::getProjectionButton() const {
  return projection_button;
}

QPushButton *ControlPanel::getLinesColorButton() const {
  return color_lines_button;
}
QPushButton *ControlPanel::getBackgroundColorButton() const {
  return color_background_button;
}

bool ControlPanel::setFileName(QString file_name) {
  current_file = file_name;
  return !file_name.isEmpty();
}

QString ControlPanel::getFileName() { return current_file; }

void ControlPanel::setFigureInfo(std::pair<int, int> figure_info) {
  points_count->setText(QString::fromStdString(
      "Количество точек: " + std::to_string(figure_info.first)));

  edges_count->setText(QString::fromStdString(
      "Количество ребер: " + std::to_string(figure_info.second)));

  file_name->setText(QString::fromStdString("Файл: ") +
                     formatFileName(current_file));
}

QString ControlPanel::formatFileName(QString file_path) {
  QStringList path_parts = current_file.split("/");
  QString name = path_parts.last();

  int insertion_step = INFO_BOX_WIDTH / 10;
  int insertions_count = name.length() / insertion_step;

  for (int i = 1; i <= insertions_count; ++i) {
    name.insert(insertion_step * i, '\n');
  }

  return name;
}

void ControlPanel::setProjectionButtonName(ProjectionType newType) {
  if (newType == ProjectionType::ORTHOGRAPHIC) {
    projection_button->setText("Ортография");
  } else {
    projection_button->setText("Перспектива");
  }
}

double ControlPanel::getSpinBoxPreviousValue(TransformType type) {
  return transform_panel->getSpinBoxPreviousValue(type);
}

void ControlPanel::setSpinBoxPreviousValue(TransformType type,
                                           double new_value) {
  return transform_panel->setSpinBoxPreviousValue(type, new_value);
}

void ControlPanel::resetSettings() { transform_panel->resetSettings(); }

QDoubleSpinBox *ControlPanel::getSettingSpinBox(SettingType type) {
  return setting_panel->getSpinBox(type);
}

QToolButton *ControlPanel::getSettingButton(Arrow arrow, SettingType type) {
  return setting_panel->getButton(arrow, type);
}

QPushButton *ControlPanel::getPointsColorButton() const {
  return color_points_button;
}

QButtonGroup *ControlPanel::getPointsTypeButton() {
  return points_type->getButtonGroup();
}
QButtonGroup *ControlPanel::getLinesTypeButton() {
  return lines_type->getButtonGroup();
}

void ControlPanel::setSettings(Settings *new_settings) {
  settings = new_settings;

  if (settings->getProjectionType() == ProjectionType::PERSPECTIVE) {
    projection_button->setText("Перспектива");
    projection_button->blockSignals(true);
    projection_button->setChecked(true);
    projection_button->blockSignals(false);
  }

  setting_panel->getSpinBox(SettingType::POINTS_SIZE)
      ->setValue(settings->getPointSize());
  setting_panel->getSpinBox(SettingType::LINE_SIZE)
      ->setValue(settings->getLineWidth());

  points_type->getButtonGroup()
      ->button((int)settings->getPointType())
      ->setChecked(true);
  lines_type->getButtonGroup()
      ->button((int)settings->getLineType())
      ->setChecked(true);
}

QPushButton *ControlPanel::getSaveScreenButton() const {
  return save_screen_button;
}

QPushButton *ControlPanel::getSaveGifButton() const { return save_gif_button; }

}  // namespace s21