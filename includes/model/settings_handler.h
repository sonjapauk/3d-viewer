#ifndef _SETTINGS_HANDLER
#define _SETTINGS_HANDLER

#include <string>

#include "../settings.h"

namespace s21 {

/**
 * @brief Класс, управляющий загрузкой и сохранением настроек приложения.
 */
class SettingsHandler {
 private:
  Settings settings{};

 public:
  /**
   * @brief Загрузить настройки из файла.
   * @param path Путь к файлу настроек.
   */
  void loadSettings(std::string path);

  /**
   * @brief Устанавливает новые пользовательские настройки конкретного параметра
   * отображени
   * @param parameter Параметр (Params)
   * @param new_value Новое значение
   */

  void setParam(Params parameter, Value new_value);

  /**
   * @brief Сохранить текущие настройки в файл.
   * @param path Путь для сохранения.
   */
  void saveSettings(const std::string& path);

  /**
   * @brief Получить указатель на текущие настройки.
   * @return Указатель на структуру Settings.
   */
  Settings* getSettings();
};

}  // namespace s21

#endif
