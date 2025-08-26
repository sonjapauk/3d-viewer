#include <cstddef>
#include <utility>

#include "../includes/view/qt_view.h"
#include "settings.h"
#include "transform_types.h"

namespace s21 {

SpinBoxUI::SpinBoxUI(QString name, QWidget *parent, int precision,
                     std::pair<double, double> boards, double init_value)
    : QWidget(parent) {
  QVBoxLayout *general_layout = new QVBoxLayout(this);
  general_layout->setSpacing(0);
  general_layout->setContentsMargins(0, 0, 0, 0);

  QWidget *spin_box_widget = new QWidget(this);
  QHBoxLayout *spin_box_layout = new QHBoxLayout(spin_box_widget);

  header = new QLabel(name);
  header->setAlignment(Qt::AlignCenter);

  spin_box = new QDoubleSpinBox;
  spin_box->setButtonSymbols(QAbstractSpinBox::NoButtons);

  spin_box->setRange(boards.first, boards.second);
  spin_box->setDecimals(precision);
  spin_box->setValue(init_value);

  spin_box->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

  left_arrow = new QToolButton;
  left_arrow->setText("◀");

  right_arrow = new QToolButton;
  right_arrow->setText("▶");

  spin_box_layout->addWidget(left_arrow);
  spin_box_layout->addWidget(spin_box);
  spin_box_layout->addWidget(right_arrow);

  general_layout->addWidget(header);
  general_layout->addWidget(spin_box_widget);
}

QToolButton *SpinBoxUI::getLeftArrow() { return left_arrow; }

QToolButton *SpinBoxUI::getRightArrow() { return right_arrow; }

QDoubleSpinBox *SpinBoxUI::getSpinBox() { return spin_box; }

double SpinBoxUI::getPreviousValue() { return previous_value; }

void SpinBoxUI::setPreviousValue(double new_value) {
  previous_value = new_value;
}

TransformPanel::TransformPanel(QWidget *parent) : QWidget(parent) {
  QVBoxLayout *general_layout = new QVBoxLayout(this);
  general_layout->setSpacing(0);
  general_layout->setContentsMargins(0, 0, 0, 0);

  move_x = new SpinBoxUI("Сдвиг по x", this);
  move_y = new SpinBoxUI("Сдвиг по y", this);
  move_z = new SpinBoxUI("Сдвиг по z", this);
  rotate_x = new SpinBoxUI("Поворот по x", this);
  rotate_y = new SpinBoxUI("Поворот по y", this);
  rotate_z = new SpinBoxUI("Поворот по z", this);
  scale = new SpinBoxUI("Мастшаб", this, 2, {0.01, 100}, 1.0);

  general_layout->addWidget(move_x);
  general_layout->addWidget(move_y);
  general_layout->addWidget(move_z);
  general_layout->addWidget(rotate_x);
  general_layout->addWidget(rotate_y);
  general_layout->addWidget(rotate_z);
  general_layout->addWidget(scale);
}

QToolButton *TransformPanel::getButton(Arrow arrow, TransformType type) {
  if (arrow == Arrow::LEFT) {
    switch (type) {
      case TransformType::MOVE_X:
        return move_x->getLeftArrow();
      case TransformType::MOVE_Y:
        return move_y->getLeftArrow();
      case TransformType::MOVE_Z:
        return move_z->getLeftArrow();
      case TransformType::ROTATE_X:
        return rotate_x->getLeftArrow();
      case TransformType::ROTATE_Y:
        return rotate_y->getLeftArrow();
      case TransformType::ROTATE_Z:
        return rotate_z->getLeftArrow();
      case TransformType::SCALE:
        return scale->getLeftArrow();
    }
  } else {
    switch (type) {
      case TransformType::MOVE_X:
        return move_x->getRightArrow();
      case TransformType::MOVE_Y:
        return move_y->getRightArrow();
      case TransformType::MOVE_Z:
        return move_z->getRightArrow();
      case TransformType::ROTATE_X:
        return rotate_x->getRightArrow();
      case TransformType::ROTATE_Y:
        return rotate_y->getRightArrow();
      case TransformType::ROTATE_Z:
        return rotate_z->getRightArrow();
      case TransformType::SCALE:
        return scale->getRightArrow();
    }
  }
}

QDoubleSpinBox *TransformPanel::getSpinBox(TransformType type) {
  switch (type) {
    case TransformType::MOVE_X:
      return move_x->getSpinBox();
    case TransformType::MOVE_Y:
      return move_y->getSpinBox();
    case TransformType::MOVE_Z:
      return move_z->getSpinBox();
    case TransformType::ROTATE_X:
      return rotate_x->getSpinBox();
    case TransformType::ROTATE_Y:
      return rotate_y->getSpinBox();
    case TransformType::ROTATE_Z:
      return rotate_z->getSpinBox();
    case TransformType::SCALE:
      return scale->getSpinBox();
  }
}

double TransformPanel::getSpinBoxPreviousValue(TransformType type) {
  switch (type) {
    case TransformType::MOVE_X:
      return move_x->getPreviousValue();
    case TransformType::MOVE_Y:
      return move_y->getPreviousValue();
    case TransformType::MOVE_Z:
      return move_z->getPreviousValue();
    case TransformType::ROTATE_X:
      return rotate_x->getPreviousValue();
    case TransformType::ROTATE_Y:
      return rotate_y->getPreviousValue();
    case TransformType::ROTATE_Z:
      return rotate_z->getPreviousValue();
    case TransformType::SCALE:
      return scale->getPreviousValue();
  }
}

void TransformPanel::setSpinBoxPreviousValue(TransformType type,
                                             double new_value) {
  switch (type) {
    case TransformType::MOVE_X:
      return move_x->setPreviousValue(new_value);
    case TransformType::MOVE_Y:
      return move_y->setPreviousValue(new_value);
    case TransformType::MOVE_Z:
      return move_z->setPreviousValue(new_value);
    case TransformType::ROTATE_X:
      return rotate_x->setPreviousValue(new_value);
    case TransformType::ROTATE_Y:
      return rotate_y->setPreviousValue(new_value);
    case TransformType::ROTATE_Z:
      return rotate_z->setPreviousValue(new_value);
    case TransformType::SCALE:
      return scale->setPreviousValue(new_value);
  }
}

void TransformPanel::resetSettings() {
  getSpinBox(TransformType::MOVE_X)->setValue(0);
  getSpinBox(TransformType::MOVE_Y)->setValue(0);
  getSpinBox(TransformType::MOVE_Z)->setValue(0);
  getSpinBox(TransformType::ROTATE_X)->setValue(0);
  getSpinBox(TransformType::ROTATE_Y)->setValue(0);
  getSpinBox(TransformType::ROTATE_Z)->setValue(0);
  getSpinBox(TransformType::SCALE)->setValue(1);

  move_x->setPreviousValue(0);
  move_y->setPreviousValue(0);
  move_z->setPreviousValue(0);
  rotate_x->setPreviousValue(0);
  rotate_y->setPreviousValue(0);
  rotate_z->setPreviousValue(0);
  scale->setPreviousValue(1);
}

SettingPanel::SettingPanel(QWidget *parent) : QWidget(parent) {
  QVBoxLayout *general_layout = new QVBoxLayout(this);
  general_layout->setSpacing(0);
  general_layout->setContentsMargins(0, 0, 0, 0);

  points_size = new SpinBoxUI("Размер точек", this, 0, {1, 1000}, 1);
  line_width = new SpinBoxUI("Толщина линий", this, 0, {1, 1000}, 1);

  general_layout->addWidget(points_size);
  general_layout->addWidget(line_width);
}

QToolButton *SettingPanel::getButton(Arrow arrow, SettingType type) {
  if (arrow == Arrow::LEFT) {
    switch (type) {
      case SettingType::POINTS_SIZE:
        return points_size->getLeftArrow();
      case SettingType::LINE_SIZE:
        return line_width->getLeftArrow();
      default:
        return nullptr;
    }
  } else {
    switch (type) {
      case SettingType::POINTS_SIZE:
        return points_size->getRightArrow();
      case SettingType::LINE_SIZE:
        return line_width->getRightArrow();
      default:
        return nullptr;
    }
  }
}

QDoubleSpinBox *SettingPanel::getSpinBox(SettingType type) {
  switch (type) {
    case SettingType::POINTS_SIZE:
      return points_size->getSpinBox();
    case SettingType::LINE_SIZE:
      return line_width->getSpinBox();
    default:
      return nullptr;
  }
}

PointsType::PointsType(QString name, QWidget *parent) {
  QVBoxLayout *general_layout = new QVBoxLayout(this);

  header = new QLabel(name);
  header->setAlignment(Qt::AlignCenter);
  general_layout->addWidget(header);

  group = new QButtonGroup(this);

  none_button = new QRadioButton("Нет");
  square_button = new QRadioButton("Квадрат");
  circle_button = new QRadioButton("Круг");

  group->addButton(none_button, (int)PointType::NONE);
  group->addButton(square_button, (int)PointType::SQUARE);
  group->addButton(circle_button, (int)PointType::CIRCLE);

  QHBoxLayout *layout = new QHBoxLayout();
  layout->addWidget(none_button);
  layout->addWidget(square_button);
  layout->addWidget(circle_button);

  general_layout->addLayout(layout);

  none_button->setChecked(true);
}

LinesType::LinesType(QString name, QWidget *parent) {
  QVBoxLayout *general_layout = new QVBoxLayout(this);

  header = new QLabel(name);
  header->setAlignment(Qt::AlignCenter);
  general_layout->addWidget(header);

  group = new QButtonGroup(this);

  casual = new QRadioButton("Сплошная");
  dotted_line = new QRadioButton("Пунктир");

  group->addButton(casual, (int)LineType::CASUAL);
  group->addButton(dotted_line, (int)LineType::DOTTED_LINE);

  QHBoxLayout *layout = new QHBoxLayout();
  layout->addWidget(casual);
  layout->addWidget(dotted_line);

  general_layout->addLayout(layout);
}

QButtonGroup *PointsType::getButtonGroup() { return group; }
QButtonGroup *LinesType::getButtonGroup() { return group; }

}  // namespace s21