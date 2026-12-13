cmake_minimum_required(VERSION 3.19)
project(MiniPOS VERSION 1.0 LANGUAGES CXX)   # K Market Yalla

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Core Widgets Sql)
find_package(Qt6 6.4 QUIET OPTIONAL_COMPONENTS Test)

qt_standard_project_setup()

# ---- Core library: models + database (no GUI code) -------------------------
# Shared by the app and the unit tests.
qt_add_library(minipos_core STATIC
    src/models/Money.h
    src/models/Product.h
    src/models/Sale.h
    src/models/Cart.h        src/models/Cart.cpp
    src/models/Receipt.h     src/models/Receipt.cpp
    src/db/Database.h        src/db/Database.cpp
)
target_include_directories(minipos_core PUBLIC src)
target_link_libraries(minipos_core PUBLIC Qt6::Core Qt6::Sql)

# ---- The application --------------------------------------------------------
qt_add_executable(MiniPOS
    WIN32 MACOSX_BUNDLE
    src/main.cpp
    src/ui/MainWindow.h        src/ui/MainWindow.cpp
    src/ui/LoginDialog.h       src/ui/LoginDialog.cpp
    src/ui/CheckoutPage.h      src/ui/CheckoutPage.cpp
    src/ui/PaymentDialog.h     src/ui/PaymentDialog.cpp
    src/ui/ReceiptDialog.h     src/ui/ReceiptDialog.cpp
    src/ui/InventoryPage.h     src/ui/InventoryPage.cpp
    src/ui/ProductDialog.h     src/ui/ProductDialog.cpp
    src/ui/ReportsPage.h       src/ui/ReportsPage.cpp
    resources.qrc              # app icon (icon.png)
)
target_link_libraries(MiniPOS PRIVATE minipos_core Qt6::Widgets)

# Windows: embeds icon.ico as the .exe file icon
if(WIN32)
    target_sources(MiniPOS PRIVATE app.rc)
endif()

# App icon: embedded in the program (window/taskbar) and, on Windows, in the .exe file
target_sources(MiniPOS PRIVATE resources.qrc)
if(WIN32)
    target_sources(MiniPOS PRIVATE app.rc)
endif()

# ---- Unit tests (run with: ctest) -------------------------------------------
if(Qt6Test_FOUND)
    enable_testing()
    foreach(t tst_cart tst_database)
        qt_add_executable(${t} tests/${t}.cpp)
        target_link_libraries(${t} PRIVATE minipos_core Qt6::Test)
        add_test(NAME ${t} COMMAND ${t})
    endforeach()
endif()

# ---- Install / deploy -------------------------------------------------------
include(GNUInstallDirs)
install(TARGETS MiniPOS
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
# Deployment helper (needs Qt 6.5+; skipped on older versions)
if(Qt6_VERSION VERSION_GREATER_EQUAL 6.5)
    qt_generate_deploy_app_script(
        TARGET MiniPOS
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
    install(SCRIPT ${deploy_script})
endif()
