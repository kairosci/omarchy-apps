cmake_minimum_required(VERSION 3.21)
project(ssh-askpass LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SODIUM REQUIRED IMPORTED_TARGET libsodium)

add_executable(omarchy-ssh-askpass
  src/main.cpp
  src/askpasscontroller.cpp
  src/askpasscontroller.h
  src/theme.cpp
  src/theme.h
  src/translator.cpp
  src/translator.h
  src/resources.qrc
)
target_link_libraries(omarchy-ssh-askpass PRIVATE
  Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2 PkgConfig::SODIUM)
target_compile_options(omarchy-ssh-askpass PRIVATE -Wall -Wextra -Wpedantic -Werror)

include(GNUInstallDirs)
install(TARGETS omarchy-ssh-askpass RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES LICENSE DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/omarchy-ssh-askpass)
