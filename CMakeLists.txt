cmake_minimum_required(VERSION 3.14)
project(crivo_de_testes CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Detector de exemplo (o programa que o crivo executa)
add_executable(detetor tools/detector_exemplo.cpp)

# GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

# Crivo de testes
add_executable(crivo src/crivo.cpp)
target_link_libraries(crivo PRIVATE GTest::gtest_main)

# Pasta de teste: binário do detector + amostras .dat, para o crivo rodar
# com "./detetor" e "./" exatamente como no código.
set(TESTDATA_DIR ${CMAKE_BINARY_DIR}/testdata)
add_custom_command(TARGET crivo POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory ${TESTDATA_DIR}
  COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:detetor> ${TESTDATA_DIR}/detetor
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/dados ${TESTDATA_DIR}
)

enable_testing()
add_test(NAME CrivoTest COMMAND crivo)
set_tests_properties(CrivoTest PROPERTIES WORKING_DIRECTORY ${TESTDATA_DIR})
