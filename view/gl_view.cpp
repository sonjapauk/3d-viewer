#include <OpenGL/gl.h>

#include <cstddef>

#include "../includes/view/qt_view.h"
#include "settings.h"

namespace s21 {

GLView::GLView(QWidget *parent) : QOpenGLWidget(parent) {
  loading_label = new QLabel("Файл загружается...", this);
  loading_label->setStyleSheet(
      "color: white; background-color: rgba(0,0,0,128);");
  loading_label->setAlignment(Qt::AlignCenter);
  loading_label->hide();
}

void GLView::paintGL() {
  QVector3D background = current_setting->getColorBackgroundsVec();
  glClearColor(background[0], background[1], background[2], 1.0f);

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  if (!points.empty()) {
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, points.size() * sizeof(float), points.data(),
                 GL_STATIC_DRAW);

    shader_program_lines->bind();
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, edges.size() * sizeof(unsigned int),
                 edges.data(), GL_STATIC_DRAW);

    float dash_size, gap_size;

    if (current_setting->getLineType() == LineType::CASUAL) {
      dash_size = 1;
      gap_size = 0;
    } else if (current_setting->getLineType() == LineType::DOTTED_LINE) {
      dash_size = 0.01;
      gap_size = 0.01;
    }

    shader_program_lines->setUniformValue("dashSize", dash_size);
    shader_program_lines->setUniformValue("gapSize", gap_size);

    shader_program_lines->setUniformValue("uColor",
                                          current_setting->getColorLinesVec());

    glEnableVertexAttribArray(0);

    glDrawElements(GL_LINES, edges.size(), GL_UNSIGNED_INT, 0);

    if (current_setting->getLineType() == LineType::CASUAL) {
      shader_program_points->bind();
      shader_program_points->setUniformValue(
          "uColor", current_setting->getColorLinesVec());
      glDrawElements(GL_LINES, edges.size(), GL_UNSIGNED_INT, 0);
    }

    if (current_setting->getPointType() != PointType::NONE) {
      shader_program_points->bind();

      if (current_setting->getPointType() == PointType::CIRCLE) {
        shader_program_points->setUniformValue("isCirclePoint", true);
      }

      shader_program_points->setUniformValue(
          "uColor", current_setting->getColorPointsVec());
      glDrawArrays(GL_POINTS, 0, points.size() / 3);
    }

    updateProjection();
  }
}

void GLView::resizeGL(int w, int h) {
  loading_label->setGeometry(this->rect());
  glViewport(0, 0, w, h);

  updateProjection();
}

void GLView::initializeGL() {
  initializeOpenGLFunctions();

  glEnable(GL_DEPTH_TEST);
  glEnable(GL_POLYGON_OFFSET_FILL);
  glPolygonOffset(-1.0f, -1.0f);

  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glGenBuffers(1, &EBO);

  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  glBindVertexArray(0);

  glEnable(GL_PROGRAM_POINT_SIZE);

  view.setToIdentity();
  view.lookAt(QVector3D(0, 0, 3 * VIEW_BOARDS), QVector3D(0.0f, 0.0f, 0.0f),
              QVector3D(0.0f, 1.0f, 0.0f));

  shader_program_lines = ShaderFactory::create(ShaderType::LINE, this);
  shader_program_points = ShaderFactory::create(ShaderType::POINT, this);

  updateProjection();
}

void GLView::updateProjection() {
  proj.setToIdentity();

  if (current_setting->getProjectionType() == ProjectionType::PERSPECTIVE) {
    proj.perspective(45.0f, float(width()) / height(), 0.1f, 200 * VIEW_BOARDS);
  } else {
    proj.ortho(-VIEW_BOARDS, VIEW_BOARDS, -VIEW_BOARDS, VIEW_BOARDS,
               -VIEW_BOARDS, 200 * VIEW_BOARDS);
  }

  shader_program_lines->bind();
  updateShader(ShaderType::LINE, shader_program_lines);
  shader_program_lines->release();

  shader_program_points->bind();
  updateShader(ShaderType::POINT, shader_program_points);
  shader_program_points->release();
}

void GLView::hideLoading() { loading_label->hide(); };

void GLView::showLoading() {
  loading_label->setGeometry(this->rect());
  loading_label->show();
};

void GLView::setTransformation(glm::mat4 matrix) {
  const float *data = glm::value_ptr(matrix);
  transform = QMatrix4x4(data).transposed();
  updateProjection();
}

void GLView::setPointsSize(float size) {
  points_size = INIT_POINTS_SIZE + size - 1;
}

void GLView::updateShader(ShaderType type, QOpenGLShaderProgram *shader) {
  shader->setUniformValue("projection", proj);
  shader->setUniformValue("view", view);
  shader->setUniformValue("transform", transform);

  if (type == ShaderType::LINE) {
    glGetIntegerv(GL_VIEWPORT, viewport);
    QVector2D shader_viewport{static_cast<float>(viewport[2]),
                              static_cast<float>(viewport[3])};

    shader->setUniformValue("thickness", line_width);
    shader->setUniformValue("viewport", shader_viewport);
  } else if (type == ShaderType::POINT) {
    shader->setUniformValue("isCirclePoint", false);
    shader->setUniformValue("pointSize", points_size);
  }
}

void GLView::setPoints(std::vector<float> new_points) { points = new_points; }

void GLView::setEdges(std::vector<int> new_edges) { edges = new_edges; }

void GLView::setSettings(Settings *new_settings) {
  current_setting = new_settings;
}

float GLView::getPointsSize() { return points_size; }

void GLView::setLineWidth(float width) { line_width = width; }

float GLView::getLineWidth() { return line_width; }

QOpenGLShaderProgram *ShaderFactory::create(ShaderType type, QWidget *parent) {
  QOpenGLShaderProgram *shader = new QOpenGLShaderProgram(parent);

  if (type == ShaderType::LINE) {
    shader->addShaderFromSourceFile(QOpenGLShader::Vertex,
                                    "view/shaders/line/vertex.glsl");
    shader->addShaderFromSourceFile(QOpenGLShader::Geometry,
                                    "view/shaders/line/geometry.glsl");
    shader->addShaderFromSourceFile(QOpenGLShader::Fragment,
                                    "view/shaders/line/fragment.glsl");
  } else if (type == ShaderType::POINT) {
    shader->addShaderFromSourceFile(QOpenGLShader::Vertex,
                                    "view/shaders/point/vertex.glsl");
    shader->addShaderFromSourceFile(QOpenGLShader::Fragment,
                                    "view/shaders/point/fragment.glsl");
  }

  shader->link();

  return shader;
}
}  // namespace s21
