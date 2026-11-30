cmake_minimum_required(VERSION 3.16)
project(GestorClaves CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
  add_compile_options(/utf-8 /W4)
else()
  add_compile_options(-Wall -Wextra)
endif()

add_library(comun STATIC comun/formato.cpp comun/terminal.cpp comun/ui.cpp)
target_include_directories(comun PUBLIC comun)

# --- Libro: sin cripto ---
add_executable(Libro libro/main.cpp)
target_link_libraries(Libro PRIVATE comun)

# --- Traductor: con libsodium ---
if(WIN32)
  find_package(unofficial-sodium CONFIG REQUIRED)
  set(SODIUM_LIB unofficial-sodium::sodium)
else()
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(SODIUM REQUIRED IMPORTED_TARGET libsodium)
  set(SODIUM_LIB PkgConfig::SODIUM)
endif()

add_executable(Traductor traductor/main.cpp traductor/cripto.cpp)
target_link_libraries(Traductor PRIVATE comun ${SODIUM_LIB})

add_executable(test_formato pruebas/test_formato.cpp)
target_link_libraries(test_formato PRIVATE comun)