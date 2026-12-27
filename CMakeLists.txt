cmake_minimum_required(VERSION 3.16)
project(QuanLyCuaHangXe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(test_vehicles
    src/Vehicle.cpp
    src/Car.cpp
    src/Motorbike.cpp
    src/Truck.cpp
    tests/test_vehicles.cpp
)

target_include_directories(test_vehicles PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if (MSVC)
    target_compile_options(test_vehicles PRIVATE /W4 /WX)
else()
    target_compile_options(test_vehicles PRIVATE -Wall -Wextra -Werror)
endif()

add_executable(test_customer
    src/LoiCuaHang.cpp
    src/Customer.cpp
    tests/test_customer.cpp
)

target_include_directories(test_customer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if (MSVC)
    target_compile_options(test_customer PRIVATE /W4 /WX)
else()
    target_compile_options(test_customer PRIVATE -Wall -Wextra -Werror)
endif()

add_executable(test_bill_item
    src/LoiCuaHang.cpp
    src/Vehicle.cpp
    src/Car.cpp
    src/Motorbike.cpp
    src/Truck.cpp
    src/BillItem.cpp
    tests/test_bill_item.cpp
)

target_include_directories(test_bill_item PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if (MSVC)
    target_compile_options(test_bill_item PRIVATE /W4 /WX)
else()
    target_compile_options(test_bill_item PRIVATE -Wall -Wextra -Werror)
endif()

add_executable(test_bill
    src/LoiCuaHang.cpp
    src/Vehicle.cpp
    src/Car.cpp
    src/Motorbike.cpp
    src/Truck.cpp
    src/Customer.cpp
    src/BillItem.cpp
    src/Bill.cpp
    tests/test_bill.cpp
)

target_include_directories(test_bill PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if (MSVC)
    target_compile_options(test_bill PRIVATE /W4 /WX)
else()
    target_compile_options(test_bill PRIVATE -Wall -Wextra -Werror)
endif()

add_executable(test_vehicle_factory
    src/LoiCuaHang.cpp
    src/Vehicle.cpp
    src/Car.cpp
    src/Motorbike.cpp
    src/Truck.cpp
    src/VehicleFactory.cpp
    tests/test_vehicle_factory.cpp
)

target_include_directories(test_vehicle_factory PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if (MSVC)
    target_compile_options(test_vehicle_factory PRIVATE /W4 /WX)
else()
    target_compile_options(test_vehicle_factory PRIVATE -Wall -Wextra -Werror)
endif()

add_executable(test_file_manager
    src/LoiCuaHang.cpp
    src/Vehicle.cpp
    src/Car.cpp
    src/Motorbike.cpp
    src/Truck.cpp
    src/VehicleFactory.cpp
    src/Customer.cpp
    src/BillItem.cpp
    src/Bill.cpp
    src/FileManager.cpp
    tests/test_file_manager.cpp
)

target_include_directories(test_file_manager PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if (MSVC)
    target_compile_options(test_file_manager PRIVATE /W4 /WX)
else()
    target_compile_options(test_file_manager PRIVATE -Wall -Wextra -Werror)
endif()

add_executable(test_shop
    src/LoiCuaHang.cpp
    src/Vehicle.cpp
    src/Car.cpp
    src/Motorbike.cpp
    src/Truck.cpp
    src/VehicleFactory.cpp
    src/Customer.cpp
    src/BillItem.cpp
    src/Bill.cpp
    src/FileManager.cpp
    src/Shop.cpp
    tests/test_shop.cpp
)

target_include_directories(test_shop PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if (MSVC)
    target_compile_options(test_shop PRIVATE /W4 /WX)
else()
    target_compile_options(test_shop PRIVATE -Wall -Wextra -Werror)
endif()

add_executable(quan_ly_cua_hang_xe
    src/LoiCuaHang.cpp
    src/Vehicle.cpp
    src/Car.cpp
    src/Motorbike.cpp
    src/Truck.cpp
    src/VehicleFactory.cpp
    src/Customer.cpp
    src/BillItem.cpp
    src/Bill.cpp
    src/FileManager.cpp
    src/Shop.cpp
    src/main.cpp
)

target_include_directories(quan_ly_cua_hang_xe PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if (MSVC)
    target_compile_options(quan_ly_cua_hang_xe PRIVATE /W4 /WX)
else()
    target_compile_options(quan_ly_cua_hang_xe PRIVATE -Wall -Wextra -Werror)
endif()
