cmake_minimum_required(VERSION 3.16)
project(problem_016_bpt CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Optimize for speed within limits
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(code src/main.cpp)

# Prefer static linking of libstdc++ if available (OJ often isolates runtime)
include(CheckCXXCompilerFlag)
check_cxx_compiler_flag("-static-libstdc++" HAS_STATIC_LIBSTDCPP)
if(HAS_STATIC_LIBSTDCPP)
  target_link_options(code PRIVATE -static-libstdc++)
endif()

# On some environments, -static may exceed disk/mem; avoid full static
# Keep binary name exactly 'code' per OJ requirements
