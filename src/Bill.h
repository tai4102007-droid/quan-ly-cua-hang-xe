#ifndef BILL_H
#define BILL_H

#include "BillItem.h"
#include "Customer.h"
#include "Vehicle.h"

#include <string>
#include <vector>

class Bill {
private:
    std::string maHoaDon;
    Customer khachHang; 
    std::string ngayLap;
    double giamGia; 
    std::vector<BillItem> danhSachDong;

public:
    Bill(const std::string& maHD,
         const Customer& kh,
         const std::string& ngay,
         double giamGia = 0.0);

    std::string getMaHoaDon() const;
    std::string getMaKH() const;
    const Customer& getKhachHang() const;
    std::string getNgayLap() const;
    double getGiamGia() const;

    void themDong(const Vehicle& xe, int soLuong);
    void themDong(const BillItem& dong);
    const std::vector<BillItem>& getDanhSachDong() const;

    double tinhTongTien() const;
    void inHoaDon() const;
    Bill operator+(const Bill& other) const;
};

#endif 
