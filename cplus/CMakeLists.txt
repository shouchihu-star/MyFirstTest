cmake_minimum_required(VERSION 3.16)
project(woody_cplus CXX)

# --- 全域設定 ---------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 產生 compile_commands.json，供 clangd / VS Code C/C++ 外掛做 IntelliSense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 沒指定 build type 時預設 Debug
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()

# 執行檔統一輸出到 build/bin
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 開發用的警告等級
add_compile_options(-Wall -Wextra -Wpedantic)

# --- 目標 -----------------------------------------------------------------
add_executable(calculator src/calculator.cpp)
add_executable(king       src/king.cpp)

# 之後要新增程式，複製一行即可：
# add_executable(<名稱> src/<檔名>.cpp)
