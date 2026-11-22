cmake_minimum_required(VERSION 3.16)
project(FlightReservationSystem C CXX)
set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
include_directories(business_logic_layer data_layer)

set(BACKEND business_logic_layer/business_logic_layer.cpp data_layer/data_layer.cpp data_layer/sqlite3.c)

add_executable(FlightReservationSystem presentation_layer/gui/gui_main.cpp presentation_layer/gui/main_window.cpp presentation_layer/gui/login_view.cpp presentation_layer/gui/flight_search_view.cpp presentation_layer/gui/booking_view.cpp presentation_layer/gui/payment_view.cpp presentation_layer/gui/customer_view.cpp presentation_layer/gui/admin_view.cpp presentation_layer/gui/promotion_dialog.cpp ${BACKEND})
target_link_libraries(FlightReservationSystem Qt6::Widgets)

add_executable(console_tests main.cpp presentation_layer/presentation_layer.cpp ${BACKEND})