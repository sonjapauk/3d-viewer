#ifndef _ADAPTERS_
#define _ADAPTERS_

#include <QImage>
#include <QString>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>

#include "settings.h"
#include "transform_types.h"

namespace s21 {

/**
 * @brief Интерфейс представления (View) в паттерне MVC.
 *
 * Представление отвечает за отображение данных пользователю
 * и за сбор данных, вводимых пользователем.
 */
class IView {
 public:
  virtual ~IView() = default;

  /**
   * @brief Отобразить фигуру.
   * @param figure Пара точек и индексов рёбер.
   */
  virtual void printFigure(
      std::pair<std::vector<float>, std::vector<int>> figure) = 0;

  /**
   * @brief Отобразить информацию о фигуре.
   * @param figure_info Пара: количество точек и рёбер.
   */
  virtual void printInfo(std::pair<int, int> figure_info) = 0;

  /**
   * @brief Отобразить результат трансформации.
   * @param matrix Матрица трансформации.
   */
  virtual void printMoved(glm::mat4 matrix) = 0;

  /**
   * @brief Установить настройки.
   * @param newSetting Указатель на структуру настроек.
   */
  virtual void setSettings(Settings newSetting) = 0;

  /**
   * @brief Обновить настройки
   * @param newSetting Новые настройки
   */
  virtual void updateSettings(Settings newSetting) = 0;

  /**
   * @brief Получить текущий скриншот.
   * @return Скриншот как QImage.
   */
  virtual QImage grabScreen() = 0;

  /**
   * @brief Получить путь для сохранения скриншота.
   * @return Путь в формате QString.
   */
  virtual QString getSaveScreenPath() = 0;

  /**
   * @brief Записать кадры для GIF-анимации.
   * @param frame_count Количество кадров.
   * @param delay_ms Задержка между кадрами в миллисекундах.
   * @param width Ширина изображения.
   * @param height Высота изображения.
   * @return Вектор кадров в виде массива байт.
   */
  virtual std::vector<std::vector<uint8_t>> recordFramesForGif(int frame_count,
                                                               int delay_ms,
                                                               int width,
                                                               int height) = 0;

  /**
   * @brief Получить путь для сохранения GIF.
   * @return Путь в формате QString.
   */
  virtual QString getSaveGifPath() = 0;
};

/**
 * @brief Интерфейс контроллера (Controller) в паттерне MVC.
 *
 * Контроллер получает команды от представления, обрабатывает их
 * и обновляет модель или представление.
 */
class IController {
 public:
  virtual ~IController() = default;

  /**
   * @brief Обработать событие загрузки фигуры.
   * @param file_name Имя файла.
   */
  virtual void UIEventLoadFigure(std::string file_name) = 0;

  /// @brief Обработать запрос на вывод фигуры.
  virtual void UIEventGetFigure() = 0;

  /// @brief Обработать запрос на вывод информации о фигуре.
  virtual void UIEventGetFigureInfo() = 0;

  /**
   * @brief Обработать трансформацию фигуры.
   * @param type Тип трансформации.
   * @param shift Значение трансформации.
   */
  virtual void UIEventTransformFigure(TransformType type, double shift) = 0;

  /// @brief Обработать запрос на получение настроек.
  virtual void UIEventGetSettings() = 0;

  /**
   * @brief Обработать запрос на установку новых настроек конкретного параметра
   * визуального отображения.
   * @param parameter Параметр (Params)
   * @param new_value Новое значение
   */
  virtual void UIEventSetSettings(Params parameter, Value new_value) = 0;

  /// @brief Обработать запрос на сохранение настроек.
  virtual void UIEventSaveSettings() = 0;

  /// @brief Обработать запрос на сохранение скриншота.
  virtual void UIEventSaveScreen() = 0;

  /// @brief Обработать запрос на запись GIF-анимации.
  virtual void UIEventRecordGif() = 0;
};

}  // namespace s21

#endif
