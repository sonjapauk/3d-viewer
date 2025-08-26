#include "../includes/model/settings_handler.h"

#include <fstream>
#include <iostream>

namespace s21 {

void SettingsHandler::loadSettings(std::string path) {
  std::ifstream in;
  in.open(path);

  if (in.is_open()) {
    std::string key;

    while (in >> key) {
      if (key == "color_lines") {
        float r, g, b;
        in >> r >> g >> b;
        settings.setColorLinesVec({r, g, b});
      }

      if (key == "color_background") {
        float r, g, b;
        in >> r >> g >> b;
        settings.setColorBackgroundsVec({r, g, b});
      }

      if (key == "color_point") {
        float r, g, b;
        in >> r >> g >> b;
        settings.setColorPointsVec({r, g, b});
      }

      if (key == "projection_type") {
        std::string type;
        in >> type;

        if (type == "orthographic") {
          settings.setProjectionType(ProjectionType::ORTHOGRAPHIC);
        } else {
          settings.setProjectionType(ProjectionType::PERSPECTIVE);
        }
      }

      if (key == "point_type") {
        std::string type;
        in >> type;

        if (type == "none") {
          settings.setPointsType(PointType::NONE);
        } else if (type == "circle") {
          settings.setPointsType(PointType::CIRCLE);
        } else {
          settings.setPointsType(PointType::SQUARE);
        }
      }

      if (key == "line_type") {
        std::string type;
        in >> type;

        if (type == "casual") {
          settings.setLineType(LineType::CASUAL);
        } else {
          settings.setLineType(LineType::DOTTED_LINE);
        }
      }

      if (key == "line_width") {
        int width;
        in >> width;

        settings.setLineWidth(width);
      }

      if (key == "point_size") {
        int size;
        in >> size;

        settings.setPointSize(size);
      }
    }
  }
}

void SettingsHandler::saveSettings(const std::string& path) {
  std::ofstream out(path);

  if (out.is_open()) {
    const auto& color_lines = settings.getColorLinesVec();
    out << "color_lines " << color_lines[0] << " " << color_lines[1] << " "
        << color_lines[2] << "\n";

    const auto& color_background = settings.getColorBackgroundsVec();
    out << "color_background " << color_background[0] << " "
        << color_background[1] << " " << color_background[2] << "\n";

    const auto& color_point = settings.getColorPointsVec();
    out << "color_point " << color_point[0] << " " << color_point[1] << " "
        << color_point[2] << "\n";

    out << "projection_type ";

    if (settings.getProjectionType() == ProjectionType::ORTHOGRAPHIC) {
      out << "orthographic\n";
    } else {
      out << "perspective\n";
    }

    out << "point_type ";

    switch (settings.getPointType()) {
      case PointType::NONE:
        out << "none\n";
        break;
      case PointType::CIRCLE:
        out << "circle\n";
        break;
      case PointType::SQUARE:
        out << "square\n";
        break;
    }

    out << "line_type ";

    switch (settings.getLineType()) {
      case LineType::CASUAL:
        out << "casual\n";
        break;
      case LineType::DOTTED_LINE:
        out << "dotted\n";
        break;
    }

    out << "line_width " << settings.getLineWidth() << "\n";

    out << "point_size " << settings.getPointSize() << "\n";
  }
}

Settings* SettingsHandler::getSettings() { return &settings; }

void SettingsHandler::setParam(Params parameter, Value new_value) {
  switch (parameter) {
    case Params::LINE_COLOR:
      settings.setColorLinesVec(std::get<QVector3D>(new_value));
      break;
    case Params::BACKGROUND_COLOR:
      settings.setColorBackgroundsVec(std::get<QVector3D>(new_value));
      break;
    case Params::POINTS_COLOR:
      settings.setColorPointsVec(std::get<QVector3D>(new_value));
      break;
    case Params::POINT_TYPE:
      settings.setPointsType(std::get<PointType>(new_value));
      break;
    case Params::LINE_TYPE:
      settings.setLineType(std::get<LineType>(new_value));
      break;
    case Params::PROJECTION:
      settings.setProjectionType(std::get<ProjectionType>(new_value));
      break;
    case Params::LINE_SIZE:
      settings.setLineWidth(std::get<int>(new_value));
      break;
    case Params::POINTS_SIZE:
      settings.setPointSize(std::get<int>(new_value));
      break;
    default:
      break;
  }
}
}  // namespace s21
