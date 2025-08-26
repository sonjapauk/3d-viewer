#ifndef _TRANSFORM_TYPES_H_
#define _TRANSFORM_TYPES_H_
namespace s21 {
constexpr float NORMALIZED_BOARDS = 50;

enum class TransformType {
  MOVE_X,
  MOVE_Y,
  MOVE_Z,
  ROTATE_X,
  ROTATE_Y,
  ROTATE_Z,
  SCALE
};
}  // namespace s21
#endif
