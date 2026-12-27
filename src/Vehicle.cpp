#include "Vehicle.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

std::string Vehicle::dinhDangSoThuc(double giaTri) {
    if (giaTri == 0.0) {
        return "0";
    }
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << giaTri;
    std::string ketQua = oss.str();
    std::size_t viTriCham = ketQua.find('.');
    if (viTriCham != std::string::npos) {
        while (!ketQua.empty() && ketQua.back() == '0') {
            ketQua.pop_back();
        }
        if (!ketQua.empty() && ketQua.back() == '.') {
            ketQua.pop_back();
        }
    }
    return ketQua;
}

Vehicle::Vehicle(const std::string& maXe,
                 const std::string& tenXe,
                 const std::string& hangSanXuat,
                 int namSanXuat,
                 const std::string& mauSac,
                 double giaBan,
                 int soLuongTon,
                 const std::string& loaiNhienLieu,
                 double congSuat,
                 double trongLuong)
    : maXe(maXe),
      tenXe(tenXe),
      hangSanXuat(hangSanXuat),
      namSanXuat(namSanXuat),
      mauSac(mauSac),
      giaBan(giaBan),
      soLuongTon(soLuongTon),
      loaiNhienLieu(loaiNhienLieu),
      congSuat(congSuat),
      trongLuong(trongLuong) {
    if (soLuongTon < 0) {
        throw std::invalid_argument("So luong ton khong duoc am.");
    }
}

std::string Vehicle::getMaXe() const {
    return maXe;
}

std::string Vehicle::getTenXe() const {
    return tenXe;
}

std::string Vehicle::getMauSac() const {
    return mauSac;
}

double Vehicle::getGiaBan() const {
    return giaBan;
}

int Vehicle::getSoLuongTon() const {
    return soLuongTon;
}

std::string Vehicle::getHangSanXuat() const {
    return hangSanXuat;
}

int Vehicle::getNamSanXuat() const {
    return namSanXuat;
}

std::string Vehicle::getLoaiNhienLieu() const {
    return loaiNhienLieu;
}

double Vehicle::getCongSuat() const {
    return congSuat;
}

double Vehicle::getTrongLuong() const {
    return trongLuong;
}

void Vehicle::setSoLuongTon(int soLuong) {
    if (soLuong < 0) {
        throw std::invalid_argument("So luong ton khong duoc am.");
    }
    soLuongTon = soLuong;
}

void Vehicle::hienThiThongTin() const {
    std::cout << "Loai xe: " << getLoaiXe() << '\n'
              << "Ma xe: " << maXe << '\n'
              << "Ten xe: " << tenXe << '\n'
              << "Hang san xuat: " << hangSanXuat << '\n'
              << "Nam san xuat: " << namSanXuat << '\n'
              << "Mau sac: " << mauSac << '\n'
              << "Gia ban: " << dinhDangSoThuc(giaBan) << " VND\n"
              << "So luong ton: " << soLuongTon << '\n'
              << "Loai nhien lieu: " << loaiNhienLieu << '\n'
              << "Cong suat: " << dinhDangSoThuc(congSuat) << " ma luc\n"
              << "Trong luong: " << dinhDangSoThuc(trongLuong) << " kg\n";
}

double Vehicle::tinhPhiBaoTri() const {
    return giaBan * 0.01;
}

std::vector<std::string> Vehicle::layTruong() const {
    return {
        maXe,
        tenXe,
        hangSanXuat,
        std::to_string(namSanXuat),
        mauSac,
        dinhDangSoThuc(giaBan),
        std::to_string(soLuongTon),
        loaiNhienLieu,
        dinhDangSoThuc(congSuat),
        dinhDangSoThuc(trongLuong)
    };
}

bool Vehicle::operator==(const Vehicle& other) const {
    return maXe == other.maXe;
}

std::ostream& operator<<(std::ostream& os, const Vehicle& v) {
    os << "[" << v.getLoaiXe() << "] "
       << v.maXe << " - " << v.tenXe
       << " (" << v.hangSanXuat << ", " << v.namSanXuat << ", " << v.mauSac << ")"
       << " | Gia: " << Vehicle::dinhDangSoThuc(v.giaBan) << " VND"
       << " | Ton: " << v.soLuongTon;
    return os;
}
