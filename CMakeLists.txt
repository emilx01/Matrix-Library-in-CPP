cmake_minimum_required(VERSION 3.16)
project(my_project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenCL REQUIRED)

add_library(matrix_lib STATIC src/matrix_lib.cpp)
target_include_directories(matrix_lib PUBLIC include)
target_compile_options(matrix_lib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(app main.cpp)
target_link_libraries(matrix_lib PUBLIC OpenCL::OpenCL)
target_link_libraries(app PRIVATE matrix_lib)
target_compile_options(app PRIVATE -Wall -Wextra -Wpedantic)
target_compile_definitions(matrix_lib PRIVATE
    MATVEC_KERNEL_PATH="${CMAKE_CURRENT_BINARY_DIR}/matvec.cl"
)

configure_file(
    src/opencl/matvec.cl
    ${CMAKE_BINARY_DIR}/matvec.cl
    COPYONLY
)
