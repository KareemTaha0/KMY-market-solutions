cmake_minimum_required(VERSION 3.19)
project(KMYMarket VERSION 1.0 LANGUAGES CXX)   # K Market Yalla  (KMY)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Core Widgets Sql)
find_package(Qt6 6.4 QUIET OPTIONAL_COMPONENTS Test)

qt_standard_project_setup()
set(CMAKE_AUTORCC ON)   # embeds resources.qrc (logos, icon, spin-box arrows); not on by default in Qt 6.4

# ---- Core library: models + database + report maths (no GUI code) ------------
# Shared by the app and the unit tests.
qt_add_library(kmy_core STATIC
    src/models/Money.h
    src/models/Product.h
    src/models/Sale.h
    src/models/Cart.h        src/models/Cart.cpp
    src/models/Receipt.h     src/models/Receipt.cpp
    src/db/Database.h        src/db/Database.cpp
    src/reports/ReportsLogic.h src/reports/ReportsLogic.cpp
)
target_include_directories(kmy_core PUBLIC src)
target_link_libraries(kmy_core PUBLIC Qt6::Core Qt6::Sql)

# ---- The application ---------------------------------------------------------
qt_add_executable(KMYMarket
    WIN32 MACOSX_BUNDLE
    src/main.cpp
    src/ui/MainWindow.h        src/ui/MainWindow.cpp
    src/ui/LoginDialog.h       src/ui/LoginDialog.cpp
    src/ui/CheckoutPage.h      src/ui/CheckoutPage.cpp      src/ui/CheckoutPage.ui
    src/ui/ReceiptDialog.h     src/ui/ReceiptDialog.cpp
    src/ui/InventoryPage.h     src/ui/InventoryPage.cpp
    src/ui/ProductDialog.h     src/ui/ProductDialog.cpp
    src/ui/ReportsPage.h       src/ui/ReportsPage.cpp       src/ui/ReportsPage.ui
    resources.qrc              # app icon, logos, spin-box arrows
)
target_link_libraries(KMYMarket PRIVATE kmy_core Qt6::Widgets)

# Windows: embeds icon.ico as the .exe file icon
if(WIN32)
    target_sources(KMYMarket PRIVATE app.rc)
endif()

# ---- Unit tests (run with: ctest) --------------------------------------------
if(Qt6Test_FOUND)
    enable_testing()
    foreach(t tst_cart tst_database tst_reports)
        qt_add_executable(${t} tests/${t}.cpp)
        target_link_libraries(${t} PRIVATE kmy_core Qt6::Test)
        add_test(NAME ${t} COMMAND ${t})
    endforeach()
endif()

# GUI smoke test: drives the real window offscreen (QT_QPA_PLATFORM=offscreen)
if(Qt6Test_FOUND)
    qt_add_executable(tst_ui tests/tst_ui.cpp
        src/ui/MainWindow.h src/ui/MainWindow.cpp
        src/ui/CheckoutPage.h src/ui/CheckoutPage.cpp src/ui/CheckoutPage.ui
        src/ui/ReceiptDialog.h src/ui/ReceiptDialog.cpp
        src/ui/InventoryPage.h src/ui/InventoryPage.cpp
        src/ui/ProductDialog.h src/ui/ProductDialog.cpp
        src/ui/ReportsPage.h src/ui/ReportsPage.cpp src/ui/ReportsPage.ui
        resources.qrc)
    target_link_libraries(tst_ui PRIVATE kmy_core Qt6::Widgets Qt6::Test)
    add_test(NAME tst_ui COMMAND tst_ui)
    set_tests_properties(tst_ui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

# ---- Install / deploy --------------------------------------------------------
include(GNUInstallDirs)
install(TARGETS KMYMarket
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
# Deployment helper (needs Qt 6.5+; skipped on older versions)
if(Qt6_VERSION VERSION_GREATER_EQUAL 6.5)
    qt_generate_deploy_app_script(
        TARGET KMYMarket
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
    install(SCRIPT ${deploy_script})
endif()
