cmake_minimum_required(VERSION 3.16)
set(CMAKE_CUDA_HOST_COMPILER /usr/bin/g++-12)
project(graph_explorer LANGUAGES CXX)
enable_language(CUDA)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_library(gpu_bfs STATIC src/gpu_bfs.cu)
find_package(TBB REQUIRED)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/graph.cpp
    src/parallel_bfs.cpp
    src/parallel_dfs_parallel_do.cpp
    src/parallel_bfs_gpu.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE src)
target_link_libraries(${PROJECT_NAME} PRIVATE TBB::tbb gpu_bfs)
