CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror -Iinclude
BUILD_DIR := build

ifeq ($(OS),Windows_NT)
    EXE := .exe
    MKDIR_BUILD = if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
    RM_BUILD    = if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
else
    EXE :=
    MKDIR_BUILD = mkdir -p "$(BUILD_DIR)"
    RM_BUILD    = rm -rf "$(BUILD_DIR)"
endif

CORE_SRCS := \
	src/LoiCuaHang.cpp \
	src/Vehicle.cpp \
	src/Car.cpp \
	src/Motorbike.cpp \
	src/Truck.cpp \
	src/VehicleFactory.cpp \
	src/Customer.cpp \
	src/BillItem.cpp \
	src/Bill.cpp \
	src/FileManager.cpp \
	src/Shop.cpp

APP := $(BUILD_DIR)/quan_ly_cua_hang_xe$(EXE)

TEST_VEHICLES_BIN        := $(BUILD_DIR)/test_vehicles$(EXE)
TEST_CUSTOMER_BIN        := $(BUILD_DIR)/test_customer$(EXE)
TEST_BILL_ITEM_BIN       := $(BUILD_DIR)/test_bill_item$(EXE)
TEST_BILL_BIN            := $(BUILD_DIR)/test_bill$(EXE)
TEST_VEHICLE_FACTORY_BIN := $(BUILD_DIR)/test_vehicle_factory$(EXE)
TEST_FILE_MANAGER_BIN    := $(BUILD_DIR)/test_file_manager$(EXE)
TEST_SHOP_BIN            := $(BUILD_DIR)/test_shop$(EXE)

.PHONY: all run test clean \
	test_vehicles test_customer test_bill_item test_bill \
	test_vehicle_factory test_file_manager test_shop

all: $(APP)

$(BUILD_DIR):
	$(MKDIR_BUILD)

$(APP): $(CORE_SRCS) src/main.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(CORE_SRCS) src/main.cpp -o $(APP)

run: $(APP)
	$(APP)

$(TEST_VEHICLES_BIN): src/Vehicle.cpp src/Car.cpp src/Motorbike.cpp src/Truck.cpp tests/test_vehicles.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/Vehicle.cpp src/Car.cpp src/Motorbike.cpp src/Truck.cpp tests/test_vehicles.cpp -o $(TEST_VEHICLES_BIN)

$(TEST_CUSTOMER_BIN): src/LoiCuaHang.cpp src/Customer.cpp tests/test_customer.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/LoiCuaHang.cpp src/Customer.cpp tests/test_customer.cpp -o $(TEST_CUSTOMER_BIN)

$(TEST_BILL_ITEM_BIN): src/LoiCuaHang.cpp src/Vehicle.cpp src/Car.cpp src/Motorbike.cpp src/Truck.cpp src/BillItem.cpp tests/test_bill_item.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/LoiCuaHang.cpp src/Vehicle.cpp src/Car.cpp src/Motorbike.cpp src/Truck.cpp src/BillItem.cpp tests/test_bill_item.cpp -o $(TEST_BILL_ITEM_BIN)

$(TEST_BILL_BIN): src/LoiCuaHang.cpp src/Vehicle.cpp src/Car.cpp src/Motorbike.cpp src/Truck.cpp src/Customer.cpp src/BillItem.cpp src/Bill.cpp tests/test_bill.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/LoiCuaHang.cpp src/Vehicle.cpp src/Car.cpp src/Motorbike.cpp src/Truck.cpp src/Customer.cpp src/BillItem.cpp src/Bill.cpp tests/test_bill.cpp -o $(TEST_BILL_BIN)

$(TEST_VEHICLE_FACTORY_BIN): src/LoiCuaHang.cpp src/Vehicle.cpp src/Car.cpp src/Motorbike.cpp src/Truck.cpp src/VehicleFactory.cpp tests/test_vehicle_factory.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/LoiCuaHang.cpp src/Vehicle.cpp src/Car.cpp src/Motorbike.cpp src/Truck.cpp src/VehicleFactory.cpp tests/test_vehicle_factory.cpp -o $(TEST_VEHICLE_FACTORY_BIN)

$(TEST_FILE_MANAGER_BIN): src/LoiCuaHang.cpp src/Vehicle.cpp src/Car.cpp src/Motorbike.cpp src/Truck.cpp src/VehicleFactory.cpp src/Customer.cpp src/BillItem.cpp src/Bill.cpp src/FileManager.cpp tests/test_file_manager.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/LoiCuaHang.cpp src/Vehicle.cpp src/Car.cpp src/Motorbike.cpp src/Truck.cpp src/VehicleFactory.cpp src/Customer.cpp src/BillItem.cpp src/Bill.cpp src/FileManager.cpp tests/test_file_manager.cpp -o $(TEST_FILE_MANAGER_BIN)

$(TEST_SHOP_BIN): $(CORE_SRCS) tests/test_shop.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(CORE_SRCS) tests/test_shop.cpp -o $(TEST_SHOP_BIN)

test_vehicles: $(TEST_VEHICLES_BIN)
	$(TEST_VEHICLES_BIN)

test_customer: $(TEST_CUSTOMER_BIN)
	$(TEST_CUSTOMER_BIN)

test_bill_item: $(TEST_BILL_ITEM_BIN)
	$(TEST_BILL_ITEM_BIN)

test_bill: $(TEST_BILL_BIN)
	$(TEST_BILL_BIN)

test_vehicle_factory: $(TEST_VEHICLE_FACTORY_BIN)
	$(TEST_VEHICLE_FACTORY_BIN)

test_file_manager: $(TEST_FILE_MANAGER_BIN)
	$(TEST_FILE_MANAGER_BIN)

test_shop: $(TEST_SHOP_BIN)
	$(TEST_SHOP_BIN)

test: test_vehicles test_customer test_bill_item test_bill test_vehicle_factory test_file_manager test_shop

clean:
	$(RM_BUILD)
