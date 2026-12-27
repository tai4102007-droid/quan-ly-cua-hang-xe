#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "Bill.h"
#include "Customer.h"
#include "Vehicle.h"

#include <memory>
#include <string>
#include <vector>

class FileManager {
public:
    static void ghiDanhSachXe(const std::string& tenFile,
                              const std::vector<std::unique_ptr<Vehicle>>& ds);
    static std::vector<std::unique_ptr<Vehicle>> docDanhSachXe(const std::string& tenFile);

    static void ghiKhachHang(const std::string& tenFile,
                             const std::vector<Customer>& ds);
    static std::vector<Customer> docKhachHang(const std::string& tenFile);

    static void ghiHoaDon(const std::string& tenFile,
                          const std::vector<Bill>& ds);
    static std::vector<Bill> docHoaDon(const std::string& tenFile);
};

#endif 
