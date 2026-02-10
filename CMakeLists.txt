cmake_minimum_required(VERSION 3.16)

project(mpd-plasmoid)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# through the extra-cmake-modules package
find_package(ECM 1.4.0 REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})


find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Qml
    Quick
)

# through the plasma-workspace package
find_package(Plasma REQUIRED)
find_package(KF6Config REQUIRED)

plasma_install_package(package com.github.jiriki.mpdclient)
add_subdirectory(plugin)

