/**
 * @file qt_view.h
 * @brief Заголовочный файл, содержащий классы для отображения 3D-модели и UI в
 * Qt.
 */

#ifndef _QT_VIEW_
#define _QT_VIEW_

#include <OpenGL/gl.h>

#include <QApplication>
#include <QButtonGroup>
#include <QColorDialog>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <QObject>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLWidget>
#include <QOverload>
#include <QPushButton>
#include <QRadioButton>
#include <QThread>
#include <QToolButton>
#include <QVBoxLayout>
#include <vector>

#include "../adapters.h"
#include "../settings.h"

namespace s21 {
constexpr int INFO_BOX_WIDTH = 225;  ///< Ширина панели информации.
constexpr float VIEW_BOARDS =
    1.25 * NORMALIZED_BOARDS;  ///< Границы отображения.

/**
 * @brief Типы шейдеров для отрисовки.
 */
enum class ShaderType { LINE, POINT };

/**
 * @brief Фабрика для создания шейдеров.
 */
class ShaderFactory {
 public:
  /**
   * @brief Создает шейдер заданного типа.
   * @param type Тип шейдера (линии или точки).
   * @param parent Родительский виджет (опционально).
   * @return Указатель на созданный шейдер.
   */
  static QOpenGLShaderProgram *create(ShaderType type,
                                      QWidget *parent = nullptr);
};

/**
 * @brief Виджет для отображения 3D-модели с использованием OpenGL.
 */
class GLView : public QOpenGLWidget, protected QOpenGLFunctions {
  Q_OBJECT

 public:
  explicit GLView(QWidget *parent = nullptr);

  /**
   * @brief Устанавливает точки модели.
   * @param new_points Вектор координат точек.
   */
  void setPoints(std::vector<float> new_points);

  /**
   * @brief Устанавливает рёбра модели.
   * @param new_edges Вектор индексов рёбер.
   */
  void setEdges(std::vector<int> new_edges);

  /**
   * @brief Устанавливает тип проекции (перспективная/ортографическая).
   * @param new_projection_type Тип проекции.
   */
  void setProjectionType(ProjectionType new_projection_type);

  /**
   * @brief Применяет трансформацию к модели.
   * @param matrix Матрица трансформации.
   */
  void setTransformation(glm::mat4 matrix);

  /**
   * @brief Показывает индикатор загрузки.
   */
  void showLoading();

  /**
   * @brief Устанавливает цвет линий.
   * @param r, g, b Компоненты цвета (0.0–1.0).
   */
  void setLinesColor(float r, float g, float b);

  /**
   * @brief Устанавливает цвет фона.
   * @param r, g, b Компоненты цвета (0.0–1.0).
   */
  void setBackgroundColor(float r, float g, float b);

  /**
   * @brief Отрисовывает сцену (переопределение QOpenGLWidget).
   */
  void paintGL() override;

  /**
   * @brief Устанавливает настройки отображения.
   * @param new_settings Указатель на настройки.
   */
  void setSettings(Settings *new_settings);

  /**
   * @brief Скрывает индикатор загрузки.
   */
  void hideLoading();

  /**
   * @brief Устанавливает размер точек.
   * @param size Размер точек.
   */
  void setPointsSize(float size);

  /**
   * @brief Возвращает размер точек.
   * @return Текущий размер точек.
   */
  float getPointsSize();

  /**
   * @brief Устанавливает толщину линий.
   * @param width Толщина линий.
   */
  void setLineWidth(float width);

  /**
   * @brief Возвращает толщину линий.
   * @return Текущая толщина линий.
   */
  float getLineWidth();

 protected:
  void initializeGL() override;          ///< Инициализация OpenGL.
  void resizeGL(int w, int h) override;  ///< Обработка изменения размера.

 private:
  void updateProjection();  ///< Обновляет матрицу проекции.
  void updateShader(ShaderType type,
                    QOpenGLShaderProgram *shader);  ///< Обновляет шейдер.

 private:
  std::vector<float> points;
  std::vector<int> edges;

  GLuint VAO, VBO, EBO;

  QOpenGLShaderProgram *shader_program_points, *shader_program_lines;
  QMatrix4x4 proj, view, transform;

  float points_size{5};
  int viewport[4]{};
  float line_width{1};

  Settings *current_setting;

  QLabel *loading_label;
};

/**
 * @brief Виджет для выбора типа отображения точек.
 */
class PointsType : public QWidget {
 public:
  explicit PointsType(QString name, QWidget *parent = nullptr);

  /**
   * @brief Возвращает группу кнопок.
   * @return Указатель на QButtonGroup.
   */
  QButtonGroup *getButtonGroup();

 private:
  QButtonGroup *group;
  QRadioButton *none_button;
  QRadioButton *square_button;
  QRadioButton *circle_button;
  QLabel *header;
};

/**
 * @brief Виджет для выбора типа отображения линий.
 */
class LinesType : public QWidget {
 public:
  explicit LinesType(QString name, QWidget *parent = nullptr);

  /**
   * @brief Возвращает группу кнопок.
   * @return Указатель на QButtonGroup.
   */
  QButtonGroup *getButtonGroup();

 private:
  QButtonGroup *group;
  QRadioButton *casual;
  QRadioButton *dotted_line;
  QLabel *header;
};

/**
 * @brief Виджет с SpinBox для ввода числовых значений.
 */
class SpinBoxUI : public QWidget {
 public:
  explicit SpinBoxUI(QString name, QWidget *parent = nullptr, int precision = 2,
                     std::pair<double, double> boards = {-9999, 9999},
                     double init_value = 0.0);

  /**
   * @brief Возвращает левую стрелку.
   * @return Указатель на QToolButton.
   */
  QToolButton *getLeftArrow();

  /**
   * @brief Возвращает правую стрелку.
   * @return Указатель на QToolButton.
   */
  QToolButton *getRightArrow();

  /**
   * @brief Возвращает SpinBox.
   * @return Указатель на QDoubleSpinBox.
   */
  QDoubleSpinBox *getSpinBox();

  /**
   * @brief Возвращает предыдущее значение.
   * @return Предыдущее значение.
   */
  double getPreviousValue();

  /**
   * @brief Устанавливает предыдущее значение.
   * @param new_value Новое значение.
   */
  void setPreviousValue(double new_value);

 private:
  double previous_value{0};
  QDoubleSpinBox *spin_box;
  QToolButton *left_arrow;
  QToolButton *right_arrow;
  QLabel *header;
};

/**
 * @brief Направление стрелки (влево/вправо).
 */
enum class Arrow { LEFT, RIGHT };

/**
 * @brief Панель для управления трансформациями модели.
 */
class TransformPanel : public QWidget {
 public:
  explicit TransformPanel(QWidget *parent = nullptr);

  /**
   * @brief Возвращает кнопку-стрелку.
   * @param arrow Направление стрелки.
   * @param type Тип трансформации.
   * @return Указатель на QToolButton.
   */
  QToolButton *getButton(Arrow arrow, TransformType type);

  /**
   * @brief Возвращает SpinBox для трансформации.
   * @param type Тип трансформации.
   * @return Указатель на QDoubleSpinBox.
   */
  QDoubleSpinBox *getSpinBox(TransformType type);

  /**
   * @brief Возвращает предыдущее значение SpinBox.
   * @param type Тип трансформации.
   * @return Предыдущее значение.
   */
  double getSpinBoxPreviousValue(TransformType type);

  /**
   * @brief Устанавливает предыдущее значение SpinBox.
   * @param type Тип трансформации.
   * @param new_value Новое значение.
   */
  void setSpinBoxPreviousValue(TransformType type, double new_value);

  /**
   * @brief Сбрасывает настройки трансформаций.
   */
  void resetSettings();

 private:
  SpinBoxUI *move_x;
  SpinBoxUI *move_y;
  SpinBoxUI *move_z;
  SpinBoxUI *rotate_x;
  SpinBoxUI *rotate_y;
  SpinBoxUI *rotate_z;
  SpinBoxUI *scale;
};

/**
 * @brief Панель для управления настройками отображения.
 */
class SettingPanel : public QWidget {
 public:
  explicit SettingPanel(QWidget *parent = nullptr);

  /**
   * @brief Возвращает кнопку-стрелку.
   * @param arrow Направление стрелки.
   * @param type Тип настройки.
   * @return Указатель на QToolButton.
   */
  QToolButton *getButton(Arrow arrow, SettingType type);

  /**
   * @brief Возвращает SpinBox для настройки.
   * @param type Тип настройки.
   * @return Указатель на QDoubleSpinBox.
   */
  QDoubleSpinBox *getSpinBox(SettingType type);

  /**
   * @brief Возвращает предыдущее значение SpinBox.
   * @param type Тип настройки.
   * @return Предыдущее значение.
   */
  double getSpinBoxPreviousValue(SettingType type);

  /**
   * @brief Устанавливает предыдущее значение SpinBox.
   * @param type Тип настройки.
   * @param new_value Новое значение.
   */
  void setSpinBoxPreviousValue(SettingType type, double new_value);

 private:
  SpinBoxUI *points_size;
  SpinBoxUI *line_width;
};

/**
 * @brief Главная панель управления (загрузка, сохранение, настройки).
 */
class ControlPanel : public QWidget {
 public:
  explicit ControlPanel(QWidget *parent = nullptr);

  /**
   * @brief Возвращает кнопку загрузки файла.
   * @return Указатель на QPushButton.
   */
  QPushButton *getLoadFileButton() const;

  /**
   * @brief Возвращает кнопку сохранения скриншота.
   * @return Указатель на QPushButton.
   */
  QPushButton *getSaveScreenButton() const;

  /**
   * @brief Возвращает кнопку сохранения GIF.
   * @return Указатель на QPushButton.
   */
  QPushButton *getSaveGifButton() const;

  /**
   * @brief Возвращает кнопку переключения проекции.
   * @return Указатель на QPushButton.
   */
  QPushButton *getProjectionButton() const;

  /**
   * @brief Возвращает кнопку выбора цвета линий.
   * @return Указатель на QPushButton.
   */
  QPushButton *getLinesColorButton() const;

  /**
   * @brief Возвращает кнопку выбора цвета фона.
   * @return Указатель на QPushButton.
   */
  QPushButton *getBackgroundColorButton() const;

  /**
   * @brief Возвращает кнопку выбора цвета точек.
   * @return Указатель на QPushButton.
   */
  QPushButton *getPointsColorButton() const;

  /**
   * @brief Устанавливает имя файла.
   * @param file_name Имя файла.
   * @return true, если имя установлено.
   */
  bool setFileName(QString file_name);

  /**
   * @brief Возвращает имя файла.
   * @return Текущее имя файла.
   */
  QString getFileName();

  /**
   * @brief Форматирует имя файла (убирает путь).
   * @param file_path Полный путь к файлу.
   * @return Короткое имя файла.
   */
  QString formatFileName(QString file_path);

  /**
   * @brief Устанавливает информацию о модели (число точек/рёбер).
   * @param figure_info Пара (точки, рёбра).
   */
  void setFigureInfo(std::pair<int, int> figure_info);

  /**
   * @brief Устанавливает текст кнопки проекции.
   * @param newType Тип проекции.
   */
  void setProjectionButtonName(ProjectionType new_type);

  /**
   * @brief Возвращает кнопку трансформации.
   * @param arrow Направление стрелки.
   * @param type Тип трансформации.
   * @return Указатель на QToolButton.
   */
  QToolButton *getTransformButton(Arrow arrow, TransformType type);

  /**
   * @brief Возвращает SpinBox трансформации.
   * @param type Тип трансформации.
   * @return Указатель на QDoubleSpinBox.
   */
  QDoubleSpinBox *getTransformSpinBox(TransformType type);

  /**
   * @brief Возвращает предыдущее значение SpinBox трансформации.
   * @param type Тип трансформации.
   * @return Предыдущее значение.
   */
  double getSpinBoxPreviousValue(TransformType type);

  /**
   * @brief Устанавливает предыдущее значение SpinBox трансформации.
   * @param type Тип трансформации.
   * @param new_value Новое значение.
   */
  void setSpinBoxPreviousValue(TransformType type, double new_value);

  /**
   * @brief Возвращает кнопку настройки.
   * @param arrow Направление стрелки.
   * @param type Тип настройки.
   * @return Указатель на QToolButton.
   */
  QToolButton *getSettingButton(Arrow arrow, SettingType type);

  /**
   * @brief Возвращает SpinBox настройки.
   * @param type Тип настройки.
   * @return Указатель на QDoubleSpinBox.
   */
  QDoubleSpinBox *getSettingSpinBox(SettingType type);

  /**
   * @brief Возвращает группу кнопок типа точек.
   * @return Указатель на QButtonGroup.
   */
  QButtonGroup *getPointsTypeButton();

  /**
   * @brief Возвращает группу кнопок типа линий.
   * @return Указатель на QButtonGroup.
   */
  QButtonGroup *getLinesTypeButton();

  /**
   * @brief Сбрасывает настройки.
   */
  void resetSettings();

  /**
   * @brief Устанавливает настройки.
   * @param new_settings Указатель на настройки.
   */
  void setSettings(Settings *new_settings);

 private:
  QGroupBox *info_box;
  QPushButton *load_file_button;
  QPushButton *save_screen_button;
  QPushButton *save_gif_button;
  QPushButton *projection_button;
  QPushButton *color_lines_button;
  QPushButton *color_background_button;
  QPushButton *color_points_button;

  PointsType *points_type;
  LinesType *lines_type;

  TransformPanel *transform_panel;
  SettingPanel *setting_panel;

  QString current_file;

  QLabel *points_count;
  QLabel *edges_count;
  QLabel *file_name;
  Settings *settings;
};

/**
 * @brief Главное окно приложения (реализация интерфейса IView).
 */
class QtView : public QMainWindow, public IView {
  Q_OBJECT

 signals:
  void figureReady();  ///< Сигнал о готовности модели.

 public:
  explicit QtView(QWidget *parent = nullptr);

  /**
   * @brief Устанавливает контроллер.
   * @param ctrl Указатель на контроллер.
   */
  void setController(IController *ctrl);

  /**
   * @brief Подключает сигналы UI.
   */
  void connectUI();

  /**
   * @brief Отображает 3D-модель.
   * @param figure Пара (точки, рёбра).
   */
  void printFigure(
      std::pair<std::vector<float>, std::vector<int>> figure) override;

  /**
   * @brief Отображает информацию о модели.
   * @param figure_info Пара (число точек, число рёбер).
   */
  void printInfo(std::pair<int, int> figure_info) override;

  /**
   * @brief Применяет трансформацию к модели.
   * @param matrix Матрица трансформации.
   */
  void printMoved(glm::mat4 matrix) override;

  /**
   * @brief Подключает кнопку трансформации.
   * @param arrow Направление стрелки.
   * @param type Тип трансформации.
   */
  void connectArrow(Arrow arrow, TransformType type);

  /**
   * @brief Подключает SpinBox трансформации.
   * @param type Тип трансформации.
   */
  void connectSpinBox(TransformType type);

  /**
   * @brief Подключает кнопку настройки.
   * @param arrow Направление стрелки.
   * @param type Тип настройки.
   */
  void connectArrow(Arrow arrow, SettingType type);

  /**
   * @brief Подключает SpinBox настройки.
   * @param type Тип настройки.
   */
  void connectSpinBox(SettingType type);

  /**
   * @brief Инициализирует настройки.
   */
  void initSettings();

  /**
   * @brief Возвращает текущие настройки.
   * @return Указатель на настройки.
   */
  Settings getSettings() { return settings; }

  /**
   * @brief Устанавливает настройки.
   * @param new_setting Новые настройки.
   */
  void setSettings(Settings new_setting) override;

  void updateSettings(Settings new_setting) override;

  /**
   * @brief Сохраняет настройки.
   */
  void saveSettings();

  /**
   * @brief Обрабатывает закрытие окна.
   * @param event Событие закрытия.
   */
  void closeEvent(QCloseEvent *event) override;

  /**
   * @brief Делает скриншот виджета.
   * @return Изображение в QImage.
   */
  QImage grabScreen() override;

  /**
   * @brief Возвращает путь для сохранения скриншота.
   * @return Путь к файлу.
   */
  QString getSaveScreenPath() override;

  /**
   * @brief Записывает кадры для GIF.
   * @param frameCount Число кадров.
   * @param delayMs Задержка между кадрами (мс).
   * @param width Ширина.
   * @param height Высота.
   * @return Вектор кадров.
   */
  std::vector<std::vector<uint8_t>> recordFramesForGif(int frame_count,
                                                       int delay_ms, int width,
                                                       int height) override;

  /**
   * @brief Возвращает путь для сохранения GIF.
   * @return Путь к файлу.
   */
  QString getSaveGifPath() override;

 private:
  QWidget *central_widget;
  QHBoxLayout *layout;
  IController *controller;
  GLView *gl_widget;
  ControlPanel *control_widget;

  Settings settings;
};
}  // namespace s21

#endif  // _QT_VIEW_