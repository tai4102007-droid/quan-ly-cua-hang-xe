#include "Customer.h"
#include "LoiCuaHang.h"

#include <cctype>
#include <iostream>

namespace {

bool chiChuaKhoangTrang(const std::string& chuoi) {
    for (char c : chuoi) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

void kiemTraTruongVanBan(const std::string& giaTri, const std::string& tenTruong) {
    if (giaTri.empty() || chiChuaKhoangTrang(giaTri)) {
        throw LoiCuaHang(tenTruong + " khong duoc de trong.");
    }
    if (giaTri.find('|') != std::string::npos) {
        throw LoiCuaHang(tenTruong + " khong duoc chua ky tu '|'.");
    }
}

void kiemTraSoDienThoai(const std::string& sdt) {
    if (sdt.empty()) {
        throw LoiCuaHang("So dien thoai khong duoc de trong.");
    }
    std::size_t batDau = (sdt[0] == '+') ? 1 : 0;
    std::size_t soChuSo = sdt.size() - batDau;
    if (soChuSo < 9 || soChuSo > 12) {
        throw LoiCuaHang("So dien thoai phai co tu 9 den 12 chu so (co the bat dau bang '+').");
    }
    for (std::size_t i = batDau; i < sdt.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(sdt[i]))) {
            throw LoiCuaHang("So dien thoai chi duoc chua chu so (co the bat dau bang '+').");
        }
    }
}

} 

Customer::Customer(const std::string& maKH,
                   const std::string& hoTen,
                   const std::string& soDienThoai,
                   const std::string& diaChi)
    : maKH(maKH),
      hoTen(hoTen),
      soDienThoai(soDienThoai),
      diaChi(diaChi) {
    kiemTraTruongVanBan(maKH, "Ma khach hang");
    kiemTraTruongVanBan(hoTen, "Ho ten");
    kiemTraSoDienThoai(soDienThoai);
    kiemTraTruongVanBan(diaChi, "Dia chi");
}

std::string Customer::getMaKH() const {
    return maKH;
}

std::string Customer::getHoTen() const {
    return hoTen;
}

std::string Customer::getSoDienThoai() const {
    return soDienThoai;
}

std::string Customer::getDiaChi() const {
    return diaChi;
}

void Customer::hienThiThongTin() const {
    std::cout << "Ma KH: " << maKH << '\n'
              << "Ho ten: " << hoTen << '\n'
              << "So dien thoai: " << soDienThoai << '\n'
              << "Dia chi: " << diaChi << '\n';
}

bool Customer::operator==(const Customer& other) const {
    return maKH == other.maKH;
}
