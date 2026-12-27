#include "Car.h"

#include <iostream>

Car::Car(const std::string& maXe,
         const std::string& tenXe,
         const std::string& hangSanXuat,
         int namSanXuat,
         const std::string& mauSac,
         double giaBan,
         int soLuongTon,
         const std::string& loaiNhienLieu,
         double congSuat,
         double trongLuong,
         int soChoNgoi,
         const std::string& kieuHopSo)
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
      soChoNgoi(soChoNgoi),
      kieuHopSo(kieuHopSo) {}

int Car::getSoChoNgoi() const {
    return soChoNgoi;
}

std::string Car::getKieuHopSo() const {
    return kieuHopSo;
}

void Car::hienThiThongTin() const {
    Vehicle::hienThiThongTin();
    std::cout << "So cho ngoi: " << soChoNgoi << '\n'
              << "Kieu hop so: " << kieuHopSo << '\n'
              << "Phi bao tri: " << dinhDangSoThuc(tinhPhiBaoTri()) << " VND\n";
}

double Car::tinhPhiBaoTri() const {
    return giaBan * 0.02 + soChoNgoi * 200000.0;
}

std::string Car::getLoaiXe() const {
    return "Car";
}

std::unique_ptr<Vehicle> Car::clone() const {
    return std::make_unique<Car>(*this);
}

std::vector<std::string> Car::layTruong() const {
    std::vector<std::string> truong = Vehicle::layTruong();
    truong.push_back(std::to_string(soChoNgoi));
    truong.push_back(kieuHopSo);
    return truong;
}
