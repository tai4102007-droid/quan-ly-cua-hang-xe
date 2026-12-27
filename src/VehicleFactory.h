#ifndef VEHICLE_FACTORY_H
#define VEHICLE_FACTORY_H

#include "Vehicle.h"

#include <memory>
#include <string>
#include <vector>

class VehicleFactory {
public:
    static std::unique_ptr<Vehicle> tao(const std::string& loai,
                                        const std::vector<std::string>& truong);
};

#endif 
