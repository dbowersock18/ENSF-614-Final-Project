cmake_minimum_required(VERSION 3.16)

project(FlightReservationSystem C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# -----------------------------------------------------------------------------
# Qt
# -----------------------------------------------------------------------------

find_package(Qt6 REQUIRED COMPONENTS Widgets)


# -----------------------------------------------------------------------------
# Include directories
# -----------------------------------------------------------------------------

include_directories(
    business_logic_layer
    data_layer
)


# -----------------------------------------------------------------------------
# Shared backend source files
# -----------------------------------------------------------------------------

set(BACKEND
    business_logic_layer/business_logic_layer.cpp
    data_layer/data_layer.cpp
    data_layer/sqlite3.c
)


# =============================================================================
# MAIN GUI APPLICATION
# =============================================================================

add_executable(
    FlightReservationSystem

    presentation_layer/gui/gui_main.cpp
    presentation_layer/gui/main_window.cpp
    presentation_layer/gui/login_view.cpp
    presentation_layer/gui/flight_search_view.cpp
    presentation_layer/gui/booking_view.cpp
    presentation_layer/gui/payment_view.cpp
    presentation_layer/gui/customer_view.cpp
    presentation_layer/gui/admin_view.cpp
    presentation_layer/gui/promotion_dialog.cpp

    ${BACKEND}
)


target_link_libraries(
    FlightReservationSystem
    Qt6::Widgets
)


# =============================================================================
# DATABASE SEEDING UTILITY
# =============================================================================

add_executable(
    seed_database

    main.cpp

    ${BACKEND}
)