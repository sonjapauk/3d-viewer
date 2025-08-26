#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <utility>

#include "../includes/model/backend.hpp"

using namespace s21;

TEST(FigureTest, SetPoints) {
  Figure figure;

  Backend backend;
  backend.loadFigure("../tests/test.obj");

  Points expected_points = backend.getFigure().first;

  figure.setPoints(expected_points);
  Points current_points = figure.getPoints();

  EXPECT_EQ(expected_points, current_points);
}

TEST(FigureTest, SetPointsManual) {
  Figure figure;
  Points expected_points = {0, 0, 0, 1, 0, 0, 0, 1, 0};

  figure.setPoints(expected_points);
  Points current_points = figure.getPoints();

  EXPECT_EQ(expected_points, current_points);
}

TEST(FigureTest, GetPointsManual) {
  Figure figure, figure2;
  Points expected_points = {0, 0, 0, 1, 0, 0, 0, 1, 0};

  figure.setPoints(expected_points);
  Points current_points = figure.getPoints();

  figure2.setPoints(current_points);

  EXPECT_EQ(figure2.getPoints(), expected_points);
}

TEST(FigureTest, SetFacesManual) {
  Figure figure;
  Faces expected_faces = {1, 2, 3};

  figure.setFaces(expected_faces);
  Faces current_faces = figure.getFaces();

  EXPECT_EQ(expected_faces, current_faces);
}

TEST(FigureTest, GetFacesManual) {
  Figure figure, figure2;
  Faces expected_faces = {1, 2, 3};

  figure.setFaces(expected_faces);
  Faces current_faces = figure.getFaces();

  figure2.setFaces(current_faces);

  EXPECT_EQ(figure2.getFaces(), expected_faces);
}

TEST(FigureTest, SetEdges) {
  Figure figure;

  Backend backend;
  backend.loadFigure("../tests/test.obj");

  Edges expected_edges = backend.getFigure().second;

  figure.setEdges(expected_edges);
  Edges current_edges = figure.getEdges();

  EXPECT_EQ(expected_edges, current_edges);
}

TEST(FigureTest, SetEdgesManual) {
  Figure figure;
  Edges expected_edges = {1, 2, 1, 3, 2, 3};

  figure.setEdges(expected_edges);
  Edges current_edges = figure.getEdges();

  EXPECT_EQ(expected_edges, current_edges);
}

TEST(FigureTest, GetEdgesManual) {
  Figure figure, figure2;
  Edges expected_edges = {1, 2, 1, 3, 2, 3};

  figure.setEdges(expected_edges);
  Edges current_edges = figure.getEdges();

  figure2.setEdges(current_edges);

  EXPECT_EQ(figure2.getEdges(), expected_edges);
}

TEST(FigureTest, GetFigureInfo) {
  Figure figure;
  Points points = {0, 0, 0, 1, 0, 0, 0, 1, 0};
  Faces edges = {1, 2, 1, 3, 2, 3};

  figure.setPoints(points);
  figure.setEdges(edges);

  std::pair<PointsCount, EdgesCount> figure_info = figure.getFigureInfo();

  PointsCount current_points_count = figure_info.first;
  EdgesCount current_edges_count = figure_info.second;

  PointsCount expected_points_count = 3;
  EdgesCount expected_edges_count = 3;

  EXPECT_EQ(current_points_count, expected_points_count);
  EXPECT_EQ(current_edges_count, expected_edges_count);
}

TEST(FigureTest, GetFigureInfoZero) {
  Figure figure;

  std::pair<PointsCount, EdgesCount> figure_info = figure.getFigureInfo();

  PointsCount current_points_count = figure_info.first;
  EdgesCount current_edges_count = figure_info.second;

  PointsCount expected_points_count = 0;
  EdgesCount expected_edges_count = 0;

  EXPECT_EQ(current_points_count, expected_points_count);
  EXPECT_EQ(current_edges_count, expected_edges_count);
}

TEST(TransformMatrixTest, MoveX) {
  TransformationMatrix matrix;
  TransformType type = TransformType::MOVE_X;
  double shift = 1;

  glm::mat4 init_matrix{1.0f};
  EXPECT_EQ(init_matrix, matrix.getMatrix());

  matrix.transform(type, shift);

  glm::mat4 expected_matrix{1.0f, 0.0f, 0.0f, shift, 0.0f, 1.0f, 0.0f, 0.0f,
                            0.0f, 0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 0.0f, 1.0f};
  glm::mat4 current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(expected_matrix[i][j], current_matrix[j][i]);
    }
  }

  matrix.transform(type, -shift);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }

  matrix.transform(type, 0);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }
}

TEST(TransformMatrixTest, MoveXRand) {
  TransformationMatrix matrix;
  TransformType type = TransformType::MOVE_X;
  double shift = 13.4;

  glm::mat4 init_matrix{1.0f};
  EXPECT_EQ(init_matrix, matrix.getMatrix());

  matrix.transform(type, shift);

  glm::mat4 expected_matrix{1.0f, 0.0f, 0.0f, shift, 0.0f, 1.0f, 0.0f, 0.0f,
                            0.0f, 0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 0.0f, 1.0f};
  glm::mat4 current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(expected_matrix[i][j], current_matrix[j][i]);
    }
  }

  matrix.transform(type, -shift);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }

  matrix.transform(type, 0);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }
}

TEST(TransformMatrixTest, MoveY) {
  TransformationMatrix matrix;
  TransformType type = TransformType::MOVE_Y;
  double shift = 1;

  glm::mat4 init_matrix{1.0f};
  EXPECT_EQ(init_matrix, matrix.getMatrix());

  matrix.transform(type, shift);

  glm::mat4 expected_matrix{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, shift,
                            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
  glm::mat4 current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(expected_matrix[i][j], current_matrix[j][i]);
    }
  }

  matrix.transform(type, -shift);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }

  matrix.transform(type, 0);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }
}

TEST(TransformMatrixTest, MoveYRand) {
  TransformationMatrix matrix;
  TransformType type = TransformType::MOVE_Y;
  double shift = 13.4;

  glm::mat4 init_matrix{1.0f};
  EXPECT_EQ(init_matrix, matrix.getMatrix());

  matrix.transform(type, shift);

  glm::mat4 expected_matrix{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, shift,
                            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
  glm::mat4 current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(expected_matrix[i][j], current_matrix[j][i]);
    }
  }

  matrix.transform(type, -shift);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }

  matrix.transform(type, 0);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }
}

TEST(TransformMatrixTest, MoveZ) {
  TransformationMatrix matrix;
  TransformType type = TransformType::MOVE_Z;
  double shift = 1;

  glm::mat4 init_matrix{1.0f};
  EXPECT_EQ(init_matrix, matrix.getMatrix());

  matrix.transform(type, shift);

  glm::mat4 expected_matrix{1.0f, 0.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f,
                            0.0f, 0.0f, 1.0f, shift, 0.0f, 0.0f, 0.0f, 1.0f};
  glm::mat4 current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(expected_matrix[i][j], current_matrix[j][i]);
    }
  }

  matrix.transform(type, -shift);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }

  matrix.transform(type, 0);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }
}

TEST(TransformMatrixTest, MoveZRand) {
  TransformationMatrix matrix;
  TransformType type = TransformType::MOVE_Z;
  double shift = 13.4;

  glm::mat4 init_matrix{1.0f};
  EXPECT_EQ(init_matrix, matrix.getMatrix());

  matrix.transform(type, shift);

  glm::mat4 expected_matrix{1.0f, 0.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f,
                            0.0f, 0.0f, 1.0f, shift, 0.0f, 0.0f, 0.0f, 1.0f};
  glm::mat4 current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(expected_matrix[i][j], current_matrix[j][i]);
    }
  }

  matrix.transform(type, -shift);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }

  matrix.transform(type, 0);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }
}

TEST(TransformMatrixTest, RotateX) {
  TransformationMatrix matrix;
  TransformType type = TransformType::ROTATE_X;
  float shift = 30;

  glm::mat4 init_matrix{1.0f};
  EXPECT_EQ(init_matrix, matrix.getMatrix());

  matrix.transform(type, (double)shift);

  float shift_rad = shift * M_PI / 180;
  glm::mat4 expected_matrix{1.0f,
                            0.0f,
                            0.0f,
                            0.0f,
                            0.0f,
                            cosf(shift_rad),
                            -sinf(shift_rad),
                            0.0f,
                            0.0f,
                            sinf(shift_rad),
                            cosf(shift_rad),
                            0.0f,
                            0.0f,
                            0.0f,
                            0.0f,
                            1.0f};
  glm::mat4 current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_NEAR(expected_matrix[i][j], current_matrix[j][i], 10e-6);
    }
  }

  matrix.transform(type, -shift);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_NEAR(current_matrix[i][j], init_matrix[i][j], 10e-6);
    }
  }

  matrix.transform(type, 0);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_NEAR(current_matrix[i][j], init_matrix[i][j], 10e-6);
    }
  }
}

TEST(TransformMatrixTest, RotateY) {
  TransformationMatrix matrix;
  TransformType type = TransformType::ROTATE_Y;
  float shift = 30;

  glm::mat4 init_matrix{1.0f};
  EXPECT_EQ(init_matrix, matrix.getMatrix());

  matrix.transform(type, (double)shift);

  float shift_rad = shift * M_PI / 180;
  glm::mat4 expected_matrix{
      cosf(shift_rad),  0.0f, sinf(shift_rad), 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
      -sinf(shift_rad), 0.0f, cosf(shift_rad), 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
  glm::mat4 current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_NEAR(expected_matrix[i][j], current_matrix[j][i], 10e-6);
    }
  }

  matrix.transform(type, -shift);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_NEAR(current_matrix[i][j], init_matrix[i][j], 10e-6);
    }
  }

  matrix.transform(type, 0);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_NEAR(current_matrix[i][j], init_matrix[i][j], 10e-6);
    }
  }
}

TEST(TransformMatrixTest, RotateZ) {
  TransformationMatrix matrix;
  TransformType type = TransformType::ROTATE_Z;
  float shift = 30;

  glm::mat4 init_matrix{1.0f};
  EXPECT_EQ(init_matrix, matrix.getMatrix());

  matrix.transform(type, (double)shift);

  float shift_rad = shift * M_PI / 180;
  glm::mat4 expected_matrix{cosf(shift_rad),
                            -sinf(shift_rad),
                            0.0f,
                            0.0f,
                            sinf(shift_rad),
                            cosf(shift_rad),
                            0.0f,
                            0.0f,
                            0.0f,
                            0.0f,
                            1.0f,
                            0.0f,
                            0.0f,
                            0.0f,
                            0.0f,
                            1.0f};
  glm::mat4 current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_NEAR(expected_matrix[i][j], current_matrix[j][i], 10e-6);
    }
  }

  matrix.transform(type, -shift);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_NEAR(current_matrix[i][j], init_matrix[i][j], 10e-6);
    }
  }

  matrix.transform(type, 0);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_NEAR(current_matrix[i][j], init_matrix[i][j], 10e-6);
    }
  }
}

TEST(TransformMatrixTest, Scale) {
  TransformationMatrix matrix;
  TransformType type = TransformType::SCALE;
  float shift = 2;

  glm::mat4 init_matrix{1.0f};
  EXPECT_EQ(init_matrix, matrix.getMatrix());

  matrix.transform(type, (double)shift);

  glm::mat4 expected_matrix{shift, 0.0f, 0.0f,  0.0f, 0.0f, shift, 0.0f, 0.0f,
                            0.0f,  0.0f, shift, 0.0f, 0.0f, 0.0f,  0.0f, 1.0f};
  glm::mat4 current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_NEAR(expected_matrix[i][j], current_matrix[j][i], 10e-6);
    }
  }

  shift = 1 / shift;
  matrix.transform(type, shift);
  current_matrix = matrix.getMatrix();
  expected_matrix = {shift, 0.0f, 0.0f,  0.0f, 0.0f, shift, 0.0f, 0.0f,
                     0.0f,  0.0f, shift, 0.0f, 0.0f, 0.0f,  0.0f, 1.0f};

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_NEAR(current_matrix[i][j], current_matrix[j][i], 10e-6);
    }
  }

  matrix.transform(type, 1);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_NEAR(current_matrix[i][j], init_matrix[i][j], 10e-6);
    }
  }
}

TEST(TransformMatrixTest, SetMatrix) {
  TransformationMatrix matrix;

  glm::mat4 matrix_to_set = {1, 2,  3,  4,  5,  6,  7,  8,
                             9, 10, 11, 12, 13, 14, 15, 16};

  matrix.setMatrix(matrix_to_set);
  glm::mat4 current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], matrix_to_set[i][j]);
    }
  }
}

TEST(TransformMatrixTest, ResetMatrix) {
  TransformationMatrix matrix;

  glm::mat4 matrix_to_set = {1, 2,  3,  4,  5,  6,  7,  8,
                             9, 10, 11, 12, 13, 14, 15, 16};

  glm::mat4 current_matrix = matrix.getMatrix();
  glm::mat4 init_matrix{1.0f};

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }

  matrix.setMatrix(matrix_to_set);
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], matrix_to_set[i][j]);
    }
  }

  matrix.transform(TransformType::SCALE, 1.5);
  current_matrix = matrix.getMatrix();

  EXPECT_NE(current_matrix, matrix_to_set);
  EXPECT_NE(current_matrix, init_matrix);

  matrix.reset();
  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }
}

TEST(TransformMatrixTest, ResetMatrixZero) {
  TransformationMatrix matrix;

  matrix.reset();

  glm::mat4 current_matrix = matrix.getMatrix();
  glm::mat4 init_matrix{1.0f};

  current_matrix = matrix.getMatrix();

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_EQ(current_matrix[i][j], init_matrix[i][j]);
    }
  }
}

TEST(BoardsTest, Initialize) {
  Boards boards;

  float *maxes = boards.getMaxes();
  float *mins = boards.getMins();

  for (int i = 0; i < 3; i++) {
    EXPECT_EQ(maxes[i], 0);
    EXPECT_EQ(mins[i], 0);
  }

  float coords[3] = {3.4, 8.7, 5.6};

  for (int i = 0; i < 3; i++) {
    boards.initialize(coords[i], i + 1);
  }

  for (int i = 0; i < 3; i++) {
    EXPECT_EQ(maxes[i], mins[i]);
    EXPECT_NE(mins[i], 0);
  }
}

TEST(BoardsTest, WasInitilized) {
  Boards boards;

  EXPECT_FALSE(boards.initialized());

  boards.wasInitislized();

  EXPECT_TRUE(boards.initialized());
}

TEST(BoardsTest, Reset) {
  Boards boards;

  float *maxes = boards.getMaxes();
  float *mins = boards.getMins();

  float coords[3] = {3.4, 8.7, 5.6};

  for (int i = 0; i < 3; i++) {
    boards.initialize(coords[i], i + 1);
  }

  boards.wasInitislized();

  boards.reset();

  for (int i = 0; i < 3; i++) {
    EXPECT_EQ(maxes[i], 0);
    EXPECT_EQ(mins[i], 0);
  }

  EXPECT_FALSE(boards.initialized());
}

TEST(BoardsTest, GetAbsoluteMax) {
  Boards boards;

  float *maxes = boards.getMaxes();
  float *mins = boards.getMins();

  for (int i = 0; i < 3; i++) {
    maxes[i] = i + 1;
    mins[i] = -i;
  }

  float result = boards.getAbsoluteMax();

  EXPECT_EQ(result, 3);
}

TEST(BoardsTest, GetAbsoluteMaxNegative) {
  Boards boards;

  float *maxes = boards.getMaxes();
  float *mins = boards.getMins();

  for (int i = 0; i < 3; i++) {
    maxes[i] = i;
    mins[i] = -i - 1;
  }

  float result = boards.getAbsoluteMax();

  EXPECT_EQ(result, 3);
}

class FileTest : public ::testing::Test {
 protected:
  void SetUp() override {
    createValidFile();
    createInvalidFile();
  }

  void TearDown() override {
    std::filesystem::remove(validFilePath);
    std::filesystem::remove(invalidFilePath);
  }

  void createValidFile() {
    std::ofstream out(validFilePath);
    out << "v 0 0 0\n";
    out << "v 1 0 0\n";
    out << "v 0 1 0\n";
    out << "f 1 2 3\n";
    out.close();
  }

  void createInvalidFile() {
    std::ofstream out(invalidFilePath);
    out << "v a b c\n";
    out << "f 1 2\n";
    out.close();
  }

  File file;
  const std::string validFilePath = "valid_temp.obj";
  const std::string invalidFilePath = "invalid_temp.obj";
};

TEST_F(FileTest, ReadValidFile) {
  EXPECT_NO_THROW(file.readCoordinates(validFilePath));

  Points points = file.getPoints();
  ASSERT_EQ(points.size(), 9);
  EXPECT_FLOAT_EQ(points[0], 0.0f);
  EXPECT_FLOAT_EQ(points[1], 0.0f);
  EXPECT_FLOAT_EQ(points[2], 0.0f);
  EXPECT_FLOAT_EQ(points[3], 1.0f);
  EXPECT_FLOAT_EQ(points[4], 0.0f);
  EXPECT_FLOAT_EQ(points[5], 0.0f);
  EXPECT_FLOAT_EQ(points[6], 0.0f);
  EXPECT_FLOAT_EQ(points[7], 1.0f);
  EXPECT_FLOAT_EQ(points[8], 0.0f);

  Faces faces = file.getFaces();
  ASSERT_EQ(faces.size(), 3);
  EXPECT_EQ(faces[0], 0);
  EXPECT_EQ(faces[1], 1);
  EXPECT_EQ(faces[2], 2);

  Edges edges = file.getEdges();
  ASSERT_EQ(edges.size(), 6);
}

TEST_F(FileTest, EmptyFile) {
  std::ofstream emptyFile("empty.obj");
  emptyFile.close();

  EXPECT_NO_THROW(file.readCoordinates("empty.obj"));
  EXPECT_TRUE(file.getPoints().empty());
  EXPECT_TRUE(file.getFaces().empty());
  remove("empty.obj");
}

TEST_F(FileTest, LargeCoordinates) {
  std::ofstream largeFile("large.obj");
  largeFile << "v 1000 2000 3000\nv -1000 -2000 -3000\nf 1 2\n";
  largeFile.close();

  file.readCoordinates("large.obj");
  Points norm = file.getNormalizedPoints();
  for (float coord : norm) {
    EXPECT_NEAR(coord, 0.0f, NORMALIZED_BOARDS * 1.0001f);
  }
  remove("large.obj");
}

TEST_F(FileTest, NegativeIndices) {
  std::ofstream negFile("negative.obj");
  negFile << "v 1 1 1\nv 2 2 2\nv 3 3 3\nf -1 -2 -3\n";
  negFile.close();

  file.readCoordinates("negative.obj");
  Faces faces = file.getFaces();
  EXPECT_EQ(faces.size(), 3);
  EXPECT_EQ(faces[0], 2);
  EXPECT_EQ(faces[1], 1);
  EXPECT_EQ(faces[2], 0);
  remove("negative.obj");
}

TEST_F(FileTest, FileWithSpaces) {
  std::ofstream spaceFile("spaces.obj");
  spaceFile << "v  1.0  2.0  3.0  \n\n  v 4.0 5.0 6.0\nf  1  2 \n";
  spaceFile.close();

  file.readCoordinates("spaces.obj");
  EXPECT_EQ(file.getPoints().size(), 6);
  EXPECT_EQ(file.getFaces().size(), 2);
  remove("spaces.obj");
}

TEST_F(FileTest, NormalizePoints) {
  std::ofstream tmpFile("tmp.obj");
  tmpFile << "v -1 -1 -1\nv 1 1 1\nf 1 2\n";
  tmpFile.close();

  file.readCoordinates("tmp.obj");
  Points normalized = file.getNormalizedPoints();

  float sumX = 0, sumY = 0, sumZ = 0;

  for (size_t i = 0; i < normalized.size(); i += 3) {
    sumX += normalized[i];
    sumY += normalized[i + 1];
    sumZ += normalized[i + 2];
  }

  EXPECT_NEAR(sumX, 0.0f, 1e-5f);
  EXPECT_NEAR(sumY, 0.0f, 1e-5f);
  EXPECT_NEAR(sumZ, 0.0f, 1e-5f);
  remove("tmp.obj");
}

TEST_F(FileTest, ReadInvalidFile) {
  EXPECT_THROW(file.readCoordinates(invalidFilePath), std::invalid_argument);

  EXPECT_TRUE(file.getPoints().empty());
  EXPECT_TRUE(file.getFaces().empty());
  EXPECT_TRUE(file.getEdges().empty());
}

class BackendTest : public ::testing::Test {
 protected:
 protected:
  void SetUp() override {
    createValidFile();
    createInvalidFile();
  }

  void TearDown() override {
    std::filesystem::remove(validFilePath);
    std::filesystem::remove(invalidFilePath);
  }

  void createValidFile() {
    std::ofstream out(validFilePath);
    out << "v 0 0 0\n";
    out << "v 1 0 0\n";
    out << "v 0 1 0\n";
    out << "f 1 2 3\n";
    out.close();
  }

  void createInvalidFile() {
    std::ofstream out(invalidFilePath);
    out << "v a b c\n";
    out << "f 1 2\n";
    out.close();
  }

  File file;
  const std::string validFilePath = "valid_temp.obj";
  const std::string invalidFilePath = "invalid_temp.obj";
  Backend backend;
};

TEST_F(BackendTest, MultipleTransformations) {
  backend.loadFigure(validFilePath);

  backend.getTransformationMatrix(TransformType::MOVE_X, 2.0);
  backend.getTransformationMatrix(TransformType::ROTATE_Z, 45.0);
  glm::mat4 matrix = backend.getTransformationMatrix(TransformType::SCALE, 1.5);

  EXPECT_NE(matrix, glm::mat4(1.0f));
}

TEST_F(BackendTest, LoadNonexistentFile) {
  EXPECT_NO_THROW(backend.loadFigure("nonexistent.obj"));
  auto [pointsCount, edgesCount] = backend.getFigureInfo();
  EXPECT_EQ(pointsCount, 0);
}

TEST_F(BackendTest, LoadFigure) {
  EXPECT_NO_THROW(backend.loadFigure(validFilePath));

  auto [points, faces] = backend.getFigure();
  ASSERT_GE(points.size(), 9);
  ASSERT_GE(faces.size(), 3);

  auto [pointsCount, edgesCount] = backend.getFigureInfo();
  EXPECT_EQ(pointsCount, 3);
  EXPECT_EQ(edgesCount, 3);
}

TEST_F(BackendTest, TransformationMatrix) {
  backend.loadFigure(validFilePath);

  glm::mat4 moveMatrix =
      backend.getTransformationMatrix(TransformType::MOVE_X, 5.0);
  EXPECT_FLOAT_EQ(moveMatrix[3][0], 5.0f);

  backend.loadFigure(validFilePath);

  glm::mat4 rotateMatrix =
      backend.getTransformationMatrix(TransformType::ROTATE_Y, 90.0);
  EXPECT_NEAR(rotateMatrix[0][0], 0.0f, 1e-5f);
  EXPECT_NEAR(rotateMatrix[0][2], -1.0f, 1e-5f);

  backend.loadFigure(validFilePath);

  glm::mat4 scaleMatrix =
      backend.getTransformationMatrix(TransformType::SCALE, 2.0);
  EXPECT_NEAR(scaleMatrix[0][0], 2.0f, 1e-5f);
  EXPECT_NEAR(scaleMatrix[1][1], 2.0f, 1e-5f);
  EXPECT_NEAR(scaleMatrix[2][2], 2.0f, 1e-5f);
}

TEST_F(BackendTest, EmptyFigureInfo) {
  auto [pointsCount, edgesCount] = backend.getFigureInfo();
  EXPECT_EQ(pointsCount, 0);
  EXPECT_EQ(edgesCount, 0);
}
