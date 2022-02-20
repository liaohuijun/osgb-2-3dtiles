cmake_minimum_required(VERSION 3.5)

project(Osgb23DTiles VERSION 0.1 LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

cmake_minimum_required(VERSION 3.5)

include_directories(D:/Work/vcpkg/installed/x64-windows/include
    ./gdal)
link_directories(
    D:/Work/vcpkg/installed/x64-windows/lib
    ./lib )

find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Widgets REQUIRED)

set(PROJECT_SOURCES
        main.cpp
        Osgb23DTiles.cpp
        Osgb23DTiles.h
        osgb/decompress.cpp
        osgb/dxt_img.cpp
        osgb/extern.cpp
        osgb/osgb23dtile.cpp
        osgb/OsgbModel.cpp
        osgb/shp23dtile.cpp
        osgb/tileset.cpp
        osgb/tinyxml2.cpp

        osgb/dxt_img.h
        osgb/earcut.hpp
        osgb/extern.h
        osgb/json.hpp
        osgb/osgb.h
        osgb/OsgbModel.h
        osgb/stb_image.h
        osgb/stb_image_write.h
        osgb/ThreadPool.h

        osgb/tiny_gltf.h

        osgb/tinyxml2.h

)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Osgb23DTiles
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET Osgb23DTiles APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(Osgb23DTiles SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(Osgb23DTiles
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(Osgb23DTiles PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

set_target_properties(Osgb23DTiles PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Osgb23DTiles)
endif()
