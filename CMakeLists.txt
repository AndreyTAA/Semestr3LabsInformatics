cmake_minimum_required(VERSION 3.19)
project(Laba2 LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts Multimedia)

qt_standard_project_setup()

# 1. Сначала создаем исполняемый файл (цель)
qt_add_executable(Laba2
    WIN32 MACOSX_BUNDLE
    main.cpp
    UI/mainwindow.cpp
    UI/mainwindow.h
    UI/stickmanitem.cpp
    UI/stickmanitem.h
    DataStructures/ArraySequence.h
    DataStructures/AVLTree.h
    DataStructures/ControlBlock.h
    DataStructures/DynamicArray.h
    DataStructures/ExceptionsDA.h
    TestsCSV/PerformanceTests.h
    DataStructures/Sequence.h
    DataStructures/ShrdPtr.h
    TestsCSV/TestRunner.h
    TestsCSV/TestsAVLTree.h
    DataStructures/TreeExceptions.h
    DataStructures/TreeIterators.h
    DataStructures/UnqPtr.h
    DataStructures/IDictionary.h
    DataStructures/HashTable.h
    Core/Person.h
    Core/Statistics.h
    Core/Histogram.h
    TestsCSV/Benchmark.h
    TestsCSV/CSVHandler.h
    DataStructures/LinkedList.h
    DataStructures/LinkedListSequence.h
    TestsCSV/TestsHashTable.h
)

# 2. Теперь привязываем библиотеки (строго после создания таргета)
target_link_libraries(Laba2 PRIVATE
    Qt6::Widgets
    Qt6::Charts
    Qt6::Multimedia
)

# Добавляем пути к заголовочным файлам (на всякий случай)
target_include_directories(Laba2 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

include(GNUInstallDirs)

install(TARGETS Laba2
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Laba2
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
