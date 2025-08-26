#ifndef _MODEL_H_
#define _MODEL_H_

#include <string>

#include "backend.hpp"

namespace s21 {

/**
 * @brief Класс для управления 3D-моделью
 *
 * Этот класс инкапсулирует загрузку модели, получение информации,
 * а также трансформации и экспорт данных.
 */
class Model {
  Backend backend;

 public:
  /**
   * @brief Загружает 3D-фигуру из файла
   * @param file_name Путь к .obj файлу
   */
  void loadFigure(std::string file_name);

  /**
   * @brief Возвращает координаты точек и список граней
   * @return Пара точек и граней
   */
  std::pair<Points, Edges> getFigure();

  /**
   * @brief Возвращает количество точек и рёбер
   * @return Пара количества точек и рёбер
   */
  std::pair<PointsCount, EdgesCount> getFigureInfo();

  /**
   * @brief Применяет аффинное преобразование к фигуре
   * @param type Тип преобразования (перемещение, поворот и т.д.)
   * @param shift Значение сдвига/угла
   * @return Матрица преобразования
   */
  glm::mat4 moveFigure(TransformType type, double shift);

  /**
   * @brief Получает указатель на настройки отображения
   * @return Указатель на структуру настроек
   */
  Settings* getSettings();

  /**
   * @brief Получает текущие настройки
   */
  Settings* updateSettings();

  /**
   * @brief Устанавливает новые пользовательские настройки конкретного параметра
   * отображени
   * @param parameter Параметр (Params)
   * @param new_value Новое значение
   */
  void setParam(Params parameter, Value new_value);

  /**
   * @brief Сохраняет текущие настройки в файл
   */
  void saveSettings();

  /**
   * @brief Сохраняет скриншот сцены
   * @param path Путь сохранения
   * @param image Объект изображения (QImage)
   */
  void saveScreen(std::string path, QImage image);

  /**
   * @brief Сохраняет gif-анимацию из кадров
   * @param path Путь сохранения
   * @param frames Вектор кадров (RGB)
   * @param width Ширина кадра
   * @param height Высота кадра
   * @param delay Задержка между кадрами (в мс)
   */
  void saveGif(std::string path, std::vector<std::vector<uint8_t>> frames,
               int width, int height, int delay);
};

}  // namespace s21

#endif
