BUILD_DIR := build
CMAKE_BINARY := 3DViewerPrototype
TEST_BINARY := BackendTests
TARGET_NAME := 3dviewer
CMAKE := cmake
DOXY := doxygen
PREFIX ?= .

SRC_DIRS := . includes model view controller settings tests
CPP_FILES := $(shell find $(SRC_DIRS) -type f \( -name "*.cpp" -o -name "*.h" -o -name "*.hpp" \))

CLANG_FORMAT := clang-format
CLANG_FORMAT_FLAGS := --dry-run --Werror



.PHONY: all cmake_config clean install uninstall tests dvi dist help

all: cmake_config
	@$(CMAKE) --build $(BUILD_DIR) --config Release

cmake_config:
	@mkdir -p $(BUILD_DIR)
	@cd $(BUILD_DIR) && $(CMAKE) -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=ON ..

install: all
	@install_dir="$$(dirname $(PREFIX)/bin/$(TARGET_NAME))"; \
	mkdir -p "$$install_dir"; \
	if cp "$(BUILD_DIR)/$(CMAKE_BINARY)" "$$install_dir/$(TARGET_NAME)"; then \
	  chmod 755 "$$install_dir/$(TARGET_NAME)"; \
	  echo "Installed $(TARGET_NAME) to $$install_dir/$(TARGET_NAME)"; \
	else \
	  echo "Error: cannot copy to $$install_dir/$(TARGET_NAME)."; \
	  exit 1; \
	fi

uninstall:
	@if [ -f "$(PREFIX)/bin/$(TARGET_NAME)" ]; then \
	  rm -f "$(PREFIX)/bin/$(TARGET_NAME)"; \
	  echo "Removed $(PREFIX)/bin/$(TARGET_NAME)"; \
	else \
	  echo "Nothing to uninstall."; \
	fi

tests: cmake_config
	@$(CMAKE) --build $(BUILD_DIR) --target $(TEST_BINARY) --config Release
	@cd $(BUILD_DIR) && ./$(TEST_BINARY)

dvi:
	@if [ -f Doxyfile ]; then \
	  $(DOXY) Doxyfile; \
	  echo "Docs in output directory"; \
	else \
	  echo "Doxyfile not found."; \
	  exit 1; \
	fi

dist: all
	@tar czf $(PROJECT_NAME)-build.tar.gz $(BUILD_DIR)
	@echo "Packed $(BUILD_DIR) into $(PROJECT_NAME)-build.tar.gz"

format-check:
	@echo "Checking formatting..."
	@$(CLANG_FORMAT) $(CLANG_FORMAT_FLAGS) $(CPP_FILES)

format:
	@echo "Formatting all source files..."
	@$(CLANG_FORMAT) -i $(CPP_FILES)

help:
	@echo "Available targets:"
	@echo "  all         — build project"
	@echo "  clean       — remove build/"
	@echo "  install     — copy binary to $(PREFIX)/bin/$(TARGET_NAME)"
	@echo "  uninstall   — remove $(PREFIX)/bin/$(TARGET_NAME)"
	@echo "  tests       — build and run ./build/BackendTests"
	@echo "  dvi         — run doxygen Doxyfile"
	@echo "  dist        — create tar.gz of build/"
	@echo "  help        — show this list"


CXX = g++-14
QT_PATH = $(shell brew --prefix qt)
GLM_PATH = $(shell brew --prefix glm)

CXXFLAGS = -std=c++20 -I$(QT_PATH)/include \
           -I$(QT_PATH)/include/QtCore \
           -I$(QT_PATH)/include/QtGui \
           -I$(QT_PATH)/include/QtOpenGL \
           -I$(QT_PATH)/include/QtWidgets \
           -I$(GLM_PATH)/include

LDFLAGS = -F$(QT_PATH)/lib \
          -framework QtCore \
          -framework QtGui \
          -framework QtOpenGL \
          -framework QtWidgets

LCOV_TOOL =

GCOVFLAGS = -fprofile-arcs -ftest-coverage
GTEST_FLAGS = -lgtest -lgmock -pthread

BUILD_GCOV_DIR = out
MODEL_DIR = $(BUILD_GCOV_DIR)/library
TESTS_DIR = $(BUILD_GCOV_DIR)/tests
TEST_REPORT = test_report.txt

HEADERS = $(wildcard includes/*.{h, hpp})
SOURCES_MODEL = model/model.cpp model/settings_handler.cpp
SOURCES_BACKEND = model/backend.cpp
SOURCES_SETTINGS = $(wildcard settings/*.cpp)
SOURCES_TESTS = $(wildcard tests/*.cpp)

OBJ_MODEL := $(patsubst %.cpp, $(MODEL_DIR)/%.o, $(SOURCES_MODEL))
OBJ_TESTS := $(patsubst %.cpp, $(TESTS_DIR)/%.o, $(SOURCES_TESTS))
OBJ_SET:= $(patsubst %.cpp, $(MODEL_DIR)/%.o, $(SOURCES_SETTINGS))

$(MODEL_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(HEADERS) -c $< -o $@

$(TESTS_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(HEADERS) -c $< -o $@

gcov_report: $(OBJ_TESTS)  $(OBJ_MODEL) $(OBJ_SET) test_main.cpp
	$(CXX) $(CXXFLAGS) $(GCOVFLAGS) test_main.cpp $(OBJ_TESTS) $(OBJ_MODEL) $(OBJ_SET) $(SOURCES_BACKEND) -o report.out $(GTEST_FLAGS) $(LDFLAGS)
	./report.out > $(TEST_REPORT)
	lcov $(LCOV_TOOL) -t "gcov_report" -o coverage_report.info -c -d . --ignore-errors inconsistent --no-external
	lcov --remove coverage_report.info 'main.cpp' --remove coverage_report.info 'external/*' -o filtered_coverage_report.info
	genhtml -o ./report filtered_coverage_report.info
	rm -f *.gcno *.gcda *.info report.out *.gcov	
	open ./report/index.html

clean:
	-rm -f $(BUILD_GCOV_DIR)/*.o *.a *.gcno *.gcda *.info *.out *.gcov
	-rm -f $(TEST_REPORT)
	-rm -rf ./report $(BUILD_GCOV_DIR)
	-rm -rf $(BUILD_DIR)
	-rm -rf docs
	-rm -rf bin
