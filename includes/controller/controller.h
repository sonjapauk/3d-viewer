#ifndef _CONTROLLER_H_
#define _CONTROLLER_H_

#include "../adapters.h"
#include "../model/model.h"

namespace s21 {

/**
 * @brief Контроллер, реализующий взаимодействие между моделью и представлением.
 *
 * Обрабатывает события пользовательского интерфейса, делегирует задачи модели,
 * а также обновляет представление.
 */
class Controller : public IController {
  IView &view;
  Model &model;

 public:
  /**
   * @brief Конструктор контроллера.
   * @param tmp_model Ссылка на модель.
   * @param v Ссылка на представление.
   */
  Controller(Model &tmp_model, IView &v);

  /**
   * @brief Обработка события загрузки фигуры.
   * @param file_name Имя файла для загрузки.
   */
  void UIEventLoadFigure(std::string file_name) override;

  /// @brief Обработка запроса на получение фигуры.
  void UIEventGetFigure() override;

  /// @brief Обработка запроса на получение информации о фигуре.
  void UIEventGetFigureInfo() override;

  /**
   * @brief Обработка трансформации фигуры.
   * @param type Тип трансформации.
   * @param shift Величина смещения/поворота/масштабирования.
   */
  void UIEventTransformFigure(TransformType type, double shift) override;

  /// @brief Обработка запроса на сохранение настроек.
  void UIEventSaveSettings() override;

  void UIEventSetSettings(Params parameter, Value new_value) override;

  /// @brief Обработка запроса на получение настроек.
  void UIEventGetSettings() override;

  /// @brief Обработка события сохранения скриншота.
  void UIEventSaveScreen() override;

  /// @brief Обработка события записи GIF-анимации.
  void UIEventRecordGif() override;
};

}  // namespace s21

#endif
