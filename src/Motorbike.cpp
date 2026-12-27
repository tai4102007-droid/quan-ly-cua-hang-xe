#include "Motorbike.h"

#include <iostream>

Motorbike::Motorbike(const std::string& maXe,
                     const std::string& tenXe,
                     const std::string& hangSanXuat,
                     int namSanXuat,
                     const std::string& mauSac,
                     double giaBan,
                     int soLuongTon,
                     const std::string& loaiNhienLieu,
                     double congSuat,
                     double trongLuong,
                     int phanKhoi,
                     const std::string& loaiXeMay)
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
      phanKhoi(phanKhoi),
      loaiXeMay(loaiXeMay) {}

int Motorbike::getPhanKhoi() const {
    return phanKhoi;
}

std::string Motorbike::getLoaiXeMay() const {
    return loaiXeMay;
}

void Motorbike::hienThiThongTin() const {
    Vehicle::hienThiThongTin();
    std::cout << "Phan khoi: " << phanKhoi << " cc\n"
              << "Loai xe may: " << loaiXeMay << '\n'
              << "Phi bao tri: " << dinhDangSoThuc(tinhPhiBaoTri()) << " VND\n";
}

double Motorbike::tinhPhiBaoTri() const {
    return giaBan * 0.015 + phanKhoi * 3000.0;
}

std::string Motorbike::getLoaiXe() const {
    return "Motorbike";
}

std::unique_ptr<Vehicle> Motorbike::clone() const {
    return std::make_unique<Motorbike>(*this);
}

std::vector<std::string> Motorbike::layTruong() const {
    std::vector<std::string> truong = Vehicle::layTruong();
    truong.push_back(std::to_string(phanKhoi));
    truong.push_back(loaiXeMay);
    return truong;
}
