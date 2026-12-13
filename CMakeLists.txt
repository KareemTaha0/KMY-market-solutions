cmake_minimum_required(VERSION 3.19)
project(KMY_SuperMarket LANGUAGES CXX)

set(CMAKE_AUTOMOC_COMPILER_PREDEFINES OFF)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(KMY_SuperMarket
    WIN32 MACOSX_BUNDLE
    main.cpp
    reportslogic.cpp
    reportslogic.h
    widget.cpp
    widget.h
    widget.ui
)

qt_add_resources(KMY_SuperMarket reports_icons
    PREFIX "/icons"
    BASE assets
    FILES
        assets/arrow-down.xpm
        assets/arrow-down-small.xpm
        assets/arrow-up.xpm
        assets/checkout-mark.png
        assets/kmy-logo.png
)

target_link_libraries(KMY_SuperMarket
    PRIVATE
    Qt::Core
    Qt::Widgets
)


install(TARGETS KMY_SuperMarket
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET KMY_SuperMarket
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
