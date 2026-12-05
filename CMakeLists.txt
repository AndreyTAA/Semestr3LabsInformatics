cmake_minimum_required(VERSION 3.21)

project(Laba3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts)

qt_standard_project_setup()

# 1. Явно указываем основные файлы
set(PROJECT_SOURCES
    main.cpp
    GUI/mainwindow.cpp
    GUI/mainwindow.h
    Tests/TestRunner.cpp
    Tests/TestRunner.h
)

# 2. Собираем файлы ТОЛЬКО из конкретных папок (без рекурсии в build!)
file(GLOB INFRA_FILES "Infrastructure/*.cpp" "Infrastructure/*.h")
file(GLOB CORE_FILES "Core/*.cpp" "Core/*.h")
file(GLOB ALGO_FILES "Algorithms/*.cpp" "Algorithms/*.h")

# 3. Собираем файлы из корня (где лежат AVLTree.h, HashTable.h и т.д., если ты их не переносил)
file(GLOB ROOT_FILES "*.cpp" "*.h")
# Удаляем main.cpp из корня, чтобы не было дубликата (он уже есть в PROJECT_SOURCES)
list(REMOVE_ITEM ROOT_FILES "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")

# Объединяем всё вместе
list(APPEND PROJECT_SOURCES ${INFRA_FILES} ${CORE_FILES} ${ALGO_FILES} ${ROOT_FILES})

qt_add_executable(Laba3
    WIN32 MACOSX_BUNDLE
    ${PROJECT_SOURCES}
)

target_link_libraries(Laba3 PRIVATE
    Qt6::Widgets
    Qt6::Charts
)

target_include_directories(Laba3 PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/Infrastructure"
    "${CMAKE_CURRENT_SOURCE_DIR}/Core"
    "${CMAKE_CURRENT_SOURCE_DIR}/Algorithms"
    "${CMAKE_CURRENT_SOURCE_DIR}/GUI"
    "${CMAKE_CURRENT_SOURCE_DIR}/Tests"
)

include(GNUInstallDirs)
install(TARGETS Laba3
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Laba3
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
