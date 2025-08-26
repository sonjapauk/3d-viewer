#include "../includes/view/qt_view.h"

#include <QTimer>
#include <cstddef>
#include <thread>
#include <utility>

#include "settings.h"
#include "transform_types.h"

namespace s21 {

QtView::QtView(QWidget *parent) : QMainWindow(parent) {
  QSurfaceFormat format;
  format.setVersion(3, 3);
  format.setProfile(QSurfaceFormat::CoreProfile);
  QSurfaceFormat::setDefaultFormat(format);

  setWindowTitle("Cat Viwiwiewer?");

  central_widget = new QWidget(this);
  setCentralWidget(central_widget);

  layout = new QHBoxLayout(central_widget);

  gl_widget = new GLView(this);
  control_widget = new ControlPanel(this);

  control_widget->setFixedWidth(250);

  layout->addWidget(control_widget, 0, Qt::AlignLeft);
  layout->addWidget(gl_widget, 1);

  connectUI();

  resize(1200, 1000);
}

void QtView::connectUI() {
  connect(control_widget->getLoadFileButton(), &QPushButton::clicked, [this]() {
    if (control_widget->setFileName(QFileDialog::getOpenFileName(
            this, "Выберите OBJ-файл", "../samples", "OBJ Files (*.obj)"))) {
      std::thread loading_thread([this]() {
        controller->UIEventLoadFigure(
            control_widget->getFileName().toStdString());
        emit figureReady();
      });

      loading_thread.detach();

      gl_widget->showLoading();

      control_widget->resetSettings();
      gl_widget->setPointsSize(settings.getPointSize());
      gl_widget->setLineWidth(settings.getLineWidth());
      gl_widget->setTransformation(glm::mat4(1.0f));
    }
  });

  connect(this, &QtView::figureReady, [this]() {
    gl_widget->hideLoading();
    controller->UIEventGetFigure();
    controller->UIEventGetFigureInfo();
  });

  connect(control_widget->getSaveScreenButton(), &QPushButton::clicked,
          [this]() { controller->UIEventSaveScreen(); });

  connect(control_widget->getSaveGifButton(), &QPushButton::clicked,
          [this]() { controller->UIEventRecordGif(); });

  connect(control_widget->getProjectionButton(), &QPushButton::toggled,
          [this](bool checked) {
            ProjectionType type = checked ? ProjectionType::PERSPECTIVE
                                          : ProjectionType::ORTHOGRAPHIC;

            controller->UIEventSetSettings(Params::PROJECTION, type);
          });

  connect(control_widget->getLinesColorButton(), &QPushButton::clicked,
          [this]() {
            QColor chosen_color =
                QColorDialog::getColor(Qt::white, this, "Выбор цвета");

            if (chosen_color.isValid()) {
              QVector3D color = {chosen_color.redF(), chosen_color.greenF(),
                                 chosen_color.blueF()};
              controller->UIEventSetSettings(Params::LINE_COLOR, color);
            }
          });

  connect(control_widget->getBackgroundColorButton(), &QPushButton::clicked,
          [this]() {
            QColor chosen_color =
                QColorDialog::getColor(Qt::white, this, "Выбор цвета");

            if (chosen_color.isValid()) {
              QVector3D color = {chosen_color.redF(), chosen_color.greenF(),
                                 chosen_color.blueF()};
              controller->UIEventSetSettings(Params::BACKGROUND_COLOR, color);
            }
          });

  connect(control_widget->getPointsColorButton(), &QPushButton::clicked,
          [this]() {
            QColor chosen_color =
                QColorDialog::getColor(Qt::white, this, "Выбор цвета");

            if (chosen_color.isValid()) {
              QVector3D color = {chosen_color.redF(), chosen_color.greenF(),
                                 chosen_color.blueF()};
              controller->UIEventSetSettings(Params::POINTS_COLOR, color);
            }
          });

  connect(control_widget->getPointsTypeButton(), &QButtonGroup::buttonClicked,
          [this](QAbstractButton *button) {
            int id = control_widget->getPointsTypeButton()->id(button);
            controller->UIEventSetSettings(Params::POINT_TYPE, (PointType)id);
          });

  connect(control_widget->getLinesTypeButton(), &QButtonGroup::buttonClicked,
          [this](QAbstractButton *button) {
            int id = control_widget->getLinesTypeButton()->id(button);
            controller->UIEventSetSettings(Params::LINE_TYPE, (LineType)id);
          });

  connectArrow(Arrow::RIGHT, SettingType::POINTS_SIZE);
  connectArrow(Arrow::LEFT, SettingType::POINTS_SIZE);

  connectSpinBox(SettingType::POINTS_SIZE);

  connectArrow(Arrow::RIGHT, SettingType::LINE_SIZE);
  connectArrow(Arrow::LEFT, SettingType::LINE_SIZE);

  connectSpinBox(SettingType::LINE_SIZE);

  connectArrow(Arrow::RIGHT, TransformType::MOVE_X);
  connectArrow(Arrow::LEFT, TransformType::MOVE_X);

  connectArrow(Arrow::RIGHT, TransformType::MOVE_Y);
  connectArrow(Arrow::LEFT, TransformType::MOVE_Y);

  connectArrow(Arrow::RIGHT, TransformType::MOVE_Z);
  connectArrow(Arrow::LEFT, TransformType::MOVE_Z);

  connectArrow(Arrow::RIGHT, TransformType::ROTATE_X);
  connectArrow(Arrow::LEFT, TransformType::ROTATE_X);

  connectArrow(Arrow::RIGHT, TransformType::ROTATE_Y);
  connectArrow(Arrow::LEFT, TransformType::ROTATE_Y);

  connectArrow(Arrow::RIGHT, TransformType::ROTATE_Z);
  connectArrow(Arrow::LEFT, TransformType::ROTATE_Z);

  connectArrow(Arrow::RIGHT, TransformType::SCALE);
  connectArrow(Arrow::LEFT, TransformType::SCALE);

  connectSpinBox(TransformType::MOVE_X);
  connectSpinBox(TransformType::MOVE_Y);
  connectSpinBox(TransformType::MOVE_Z);
  connectSpinBox(TransformType::ROTATE_X);
  connectSpinBox(TransformType::ROTATE_Y);
  connectSpinBox(TransformType::ROTATE_Z);
  connectSpinBox(TransformType::SCALE);
}

void QtView::connectSpinBox(TransformType type) {
  connect(control_widget->getTransformSpinBox(type),
          &QDoubleSpinBox::editingFinished, [this, type]() {
            double value = control_widget->getTransformSpinBox(type)->value();
            double relative_value = value;

            if (type != TransformType::SCALE) {
              relative_value =
                  value - control_widget->getSpinBoxPreviousValue(type);
            } else {
              gl_widget->setPointsSize(value * settings.getPointSize());
              gl_widget->setLineWidth(value * settings.getLineWidth());
            }

            controller->UIEventTransformFigure(type, relative_value);
            control_widget->setSpinBoxPreviousValue(type, value);
          });
}

void QtView::connectArrow(Arrow arrow, TransformType type) {
  QToolButton *button = control_widget->getTransformButton(arrow, type);
  QTimer *hold_timer = new QTimer(button);

  hold_timer->setInterval(10);

  auto repeatAction = [this, arrow, type]() {
    QDoubleSpinBox *spin_box = control_widget->getTransformSpinBox(type);
    double add_value = (type == TransformType::SCALE)
                           ? (arrow == Arrow::LEFT ? -0.01 : 0.01)
                           : (arrow == Arrow::LEFT ? -1 : 1);
    spin_box->setValue(spin_box->value() + add_value);
    emit spin_box->editingFinished();
  };

  connect(hold_timer, &QTimer::timeout, this, repeatAction);

  connect(button, &QPushButton::pressed, this, [=]() {
    repeatAction();
    hold_timer->start();
  });

  connect(button, &QPushButton::released, this, [=]() { hold_timer->stop(); });
}

void QtView::connectSpinBox(SettingType type) {
  connect(control_widget->getSettingSpinBox(type),
          &QDoubleSpinBox::editingFinished, [this, type]() {
            int value = control_widget->getSettingSpinBox(type)->value();

            if (type == SettingType::LINE_SIZE) {
              controller->UIEventSetSettings(Params::LINE_SIZE, value);
            } else if (type == SettingType::POINTS_SIZE) {
              controller->UIEventSetSettings(Params::POINTS_SIZE, value);
            }
          });
}

void QtView::connectArrow(Arrow arrow, SettingType type) {
  connect(control_widget->getSettingButton(arrow, type), &QPushButton::clicked,
          [this, arrow, type]() {
            QDoubleSpinBox *spin_box = control_widget->getSettingSpinBox(type);
            double add_value;

            add_value = arrow == Arrow::LEFT ? -1 : 1;

            spin_box->setValue(spin_box->value() + add_value);
            emit spin_box->editingFinished();
          });
}

void QtView::printInfo(std::pair<int, int> figure_info) {
  control_widget->setFigureInfo(figure_info);
  gl_widget->update();
}

void QtView::setController(IController *ctrl) { controller = ctrl; }

void QtView::printFigure(
    std::pair<std::vector<float>, std::vector<int>> figure) {
  gl_widget->setPoints(figure.first);
  gl_widget->setEdges(figure.second);
  gl_widget->update();
}

void QtView::printMoved(glm::mat4 matrix) {
  gl_widget->setTransformation(matrix);
  gl_widget->update();
}

void QtView::setSettings(Settings new_settings) {
  settings = new_settings;
  gl_widget->setSettings(&settings);
  control_widget->setSettings(&settings);
}

void QtView::updateSettings(Settings new_settings) {
  settings = new_settings;

  control_widget->setProjectionButtonName(settings.getProjectionType());

  gl_widget->setLineWidth(
      settings.getLineWidth() *
      control_widget->getTransformSpinBox(TransformType::SCALE)->value());

  gl_widget->setPointsSize(
      settings.getPointSize() *
      control_widget->getTransformSpinBox(TransformType::SCALE)->value());

  gl_widget->update();
  gl_widget->paintGL();
}

void QtView::initSettings() {
  controller->UIEventGetSettings();
  show();
}

void QtView::saveSettings() { controller->UIEventSaveSettings(); }

void QtView::closeEvent(QCloseEvent *event) { saveSettings(); }

QImage QtView::grabScreen() { return gl_widget->grabFramebuffer(); }

QString QtView::getSaveScreenPath() {
  QStringList filters;
  filters << "BMP Image (*.bmp)"
          << "JPEG Image (*.jpg *.jpeg)";

  QFileDialog dialog(this, "Сохранить скриншот", QDir::homePath());
  dialog.setAcceptMode(QFileDialog::AcceptSave);
  dialog.setFileMode(QFileDialog::AnyFile);
  dialog.setNameFilters(filters);
  dialog.setDefaultSuffix("bmp");

  if (dialog.exec()) {
    return dialog.selectedFiles().first();
  }

  return "";
}

std::vector<std::vector<uint8_t>> QtView::recordFramesForGif(int frame_count,
                                                             int delay_ms,
                                                             int width,
                                                             int height) {
  std::vector<std::vector<uint8_t>> result;
  result.reserve(frame_count);

  for (int i = 0; i < frame_count; ++i) {
    QImage frame_raw = gl_widget->grabFramebuffer();

    if (frame_raw.isNull()) {
      qWarning() << "Failed to grab frame";
      continue;
    }

    QImage frame_scaled = frame_raw.scaled(width, height, Qt::IgnoreAspectRatio,
                                         Qt::SmoothTransformation);

    QImage frame = frame_scaled.convertToFormat(QImage::Format_ARGB32);

    std::vector<uint8_t> raw_frame(width * height * 4);

    for (int y = 0; y < height; ++y) {
      const uint32_t *line =
          reinterpret_cast<const uint32_t *>(frame.constScanLine(y));

      for (int x = 0; x < width; ++x) {
        uint32_t pixel = line[x];
        size_t pos = (y * width + x) * 4;

        raw_frame[pos + 0] = (pixel >> 16) & 0xFF;  // R
        raw_frame[pos + 1] = (pixel >> 8) & 0xFF;   // G
        raw_frame[pos + 2] = pixel & 0xFF;          // B
        raw_frame[pos + 3] = (pixel >> 24) & 0xFF;  // A
      }
    }

    result.push_back(std::move(raw_frame));
    QThread::msleep(delay_ms);
    QCoreApplication::processEvents();
  }

  return result;
}

QString QtView::getSaveGifPath() {
  QFileDialog dialog(this, "Сохранить скриншот", QDir::homePath());
  dialog.setAcceptMode(QFileDialog::AcceptSave);
  dialog.setFileMode(QFileDialog::AnyFile);

  if (dialog.exec()) {
    return dialog.selectedFiles().first() + ".gif";
  }

  return "";
}
}  // namespace s21
