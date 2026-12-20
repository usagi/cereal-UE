cmake_minimum_required(VERSION 3.20)
project(cereal_ue VERSION 2.0.0 LANGUAGES CXX)

add_library(cereal_ue INTERFACE)
add_library(cereal::ue ALIAS cereal_ue)
target_include_directories(cereal_ue INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)
target_compile_features(cereal_ue INTERFACE cxx_std_17)

option(CEREAL_UE_BUILD_TESTS "Build standalone UE4 & UE5 mock unit tests" OFF)
set(CEREAL_UE_TEST_CXX_STANDARD "23" CACHE STRING "C++ standard used to compile unit tests (17, 20, or 23)")
set(CEREAL_INCLUDE_DIR "" CACHE PATH "Path to USCiLab/cereal include directory for unit tests")

if(CEREAL_UE_BUILD_TESTS)
  enable_testing()
  if(NOT CEREAL_INCLUDE_DIR)
    include(FetchContent)
    FetchContent_Declare(
      uscilab_cereal
      GIT_REPOSITORY https://github.com/USCiLab/cereal.git
      GIT_TAG v1.3.2
      GIT_SHALLOW TRUE
    )
    FetchContent_GetProperties(uscilab_cereal)
    if(NOT uscilab_cereal_POPULATED)
      FetchContent_Populate(uscilab_cereal)
    endif()
    set(CEREAL_INCLUDE_DIR "${uscilab_cereal_SOURCE_DIR}/include")
  endif()

  foreach(ue_ver IN ITEMS 4 5)
    set(tgt "test_cereal_ue${ue_ver}")
    add_executable(${tgt} tests/test_cereal_ue.cpp)
    target_link_libraries(${tgt} PRIVATE cereal_ue)
    target_include_directories(${tgt} SYSTEM PRIVATE "${CEREAL_INCLUDE_DIR}")
    target_include_directories(${tgt} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
    set_target_properties(${tgt} PROPERTIES
      CXX_STANDARD ${CEREAL_UE_TEST_CXX_STANDARD}
      CXX_STANDARD_REQUIRED ON
      CXX_EXTENSIONS OFF
    )
    target_compile_definitions(${tgt} PRIVATE
      ENGINE_MAJOR_VERSION=${ue_ver}
      # Upstream USCiLab/cereal v1.3.2 uses std::aligned_storage internally, deprecated in C++23
      _SILENCE_CXX23_ALIGNED_STORAGE_DEPRECATION_WARNING
    )
    if(MSVC)
      target_compile_options(${tgt} PRIVATE /W4 /WX /external:anglebrackets /external:W0 /utf-8 /EHsc /permissive-)
    else()
      target_compile_options(${tgt} PRIVATE -Wall -Wextra -Wpedantic -Werror -Wno-deprecated-declarations)
    endif()
    add_test(NAME ${tgt} COMMAND ${tgt})
  endforeach()
endif()
