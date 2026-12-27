#include "Truck.h"

#include <iostream>

Truck::Truck(const std::string& maXe,
             const std::string& tenXe,
             const std::string& hangSanXuat,
             int namSanXuat,
             const std::string& mauSac,
             double giaBan,
             int soLuongTon,
             const std::string& loaiNhienLieu,
             double congSuat,
             double trongLuong,
             double taiTrong,
             int soBanhXe)
    : Vehicle(maXe,
              tenXe,
              hangSanXuat,
              namSanXuat,
              mauSac,
              giaBan,
              soLuongTon,
              loaiNhienLieu,
              congSuat,
              trongLuong),
      taiTrong(taiTrong),
      soBanhXe(soBanhXe) {}

double Truck::getTaiTrong() const {
    return taiTrong;
}

int Truck::getSoBanhXe() const {
    return soBanhXe;
}

void Truck::hienThiThongTin() const {
    Vehicle::hienThiThongTin();
    std::cout << "Tai trong: " << dinhDangSoThuc(taiTrong) << " tan\n"
              << "So banh xe: " << soBanhXe << '\n'
              << "Phi bao tri: " << dinhDangSoThuc(tinhPhiBaoTri()) << " VND\n";
}

double Truck::tinhPhiBaoTri() const {
    return giaBan * 0.025 + taiTrong * 500000.0 + soBanhXe * 150000.0;
}

std::string Truck::getLoaiXe() const {
    return "Truck";
}

std::unique_ptr<Vehicle> Truck::clone() const {
    return std::make_unique<Truck>(*this);
}

std::vector<std::string> Truck::layTruong() const {
    std::vector<std::string> truong = Vehicle::layTruong();
    truong.push_back(dinhDangSoThuc(taiTrong));
    truong.push_back(std::to_string(soBanhXe));
    return truong;
}
