#include "Bill.h"
#include "LoiCuaHang.h"

#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>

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

std::string dinhDangSoThuc(double giaTri) {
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

} 

Bill::Bill(const std::string& maHD,
           const Customer& kh,
           const std::string& ngay,
           double giamGia)
    : maHoaDon(maHD),
      khachHang(kh),
      ngayLap(ngay),
      giamGia(giamGia) {
    kiemTraTruongVanBan(maHD, "Ma hoa don");
    kiemTraTruongVanBan(ngay, "Ngay lap");
    if (!(giamGia >= 0.0 && giamGia <= 100.0)) {
        throw LoiCuaHang("Phan tram giam gia phai nam trong khoang tu 0 den 100.");
    }
}

std::string Bill::getMaHoaDon() const {
    return maHoaDon;
}

std::string Bill::getMaKH() const {
    return khachHang.getMaKH();
}

const Customer& Bill::getKhachHang() const {
    return khachHang;
}

std::string Bill::getNgayLap() const {
    return ngayLap;
}

double Bill::getGiamGia() const {
    return giamGia;
}

void Bill::themDong(const Vehicle& xe, int soLuong) {
    BillItem dong(xe, soLuong);
    themDong(dong);
}

void Bill::themDong(const BillItem& dong) {
    const Vehicle& xeMoi = dong.getXe();
    for (BillItem& hienCo : danhSachDong) {
        if (hienCo.getXe() == xeMoi &&
            std::fabs(hienCo.getXe().getGiaBan() - xeMoi.getGiaBan()) <= 1e-6) {
            hienCo.tangSoLuong(dong.getSoLuong());
            return;
        }
    }
    danhSachDong.push_back(dong);
}

const std::vector<BillItem>& Bill::getDanhSachDong() const {
    return danhSachDong;
}

double Bill::tinhTongTien() const {
    double tamTinh = 0.0;
    for (const BillItem& dong : danhSachDong) {
        tamTinh += dong.tinhThanhTien();
    }
    return tamTinh * (1.0 - giamGia / 100.0);
}

void Bill::inHoaDon() const {
    double tamTinh = 0.0;
    std::cout << "================ HOA DON ================\n"
              << "Ma hoa don: " << maHoaDon << '\n'
              << "Ngay lap: " << ngayLap << '\n'
              << "--- Khach hang ---\n";
    khachHang.hienThiThongTin();
    std::cout << "--- Danh sach xe mua ---\n";
    for (std::size_t i = 0; i < danhSachDong.size(); ++i) {
        const BillItem& dong = danhSachDong[i];
        const Vehicle& xe = dong.getXe();
        double thanhTien = dong.tinhThanhTien();
        tamTinh += thanhTien;
        std::cout << (i + 1) << ". [" << xe.getLoaiXe() << "] "
                  << xe.getMaXe() << " - " << xe.getTenXe()
                  << " (" << xe.getMauSac() << ")"
                  << " | Don gia: " << dinhDangSoThuc(xe.getGiaBan()) << " VND"
                  << " | SL: " << dong.getSoLuong()
                  << " | Thanh tien: " << dinhDangSoThuc(thanhTien) << " VND\n";
    }
    double tienGiam = tamTinh * (giamGia / 100.0);
    double tongTien = tamTinh - tienGiam;
    std::cout << "-----------------------------------------\n"
              << "Tam tinh: " << dinhDangSoThuc(tamTinh) << " VND\n"
              << "Giam gia (" << dinhDangSoThuc(giamGia) << "%): -"
              << dinhDangSoThuc(tienGiam) << " VND\n"
              << "Tong tien: " << dinhDangSoThuc(tongTien) << " VND\n"
              << "=========================================\n";
}

Bill Bill::operator+(const Bill& other) const {
    if (!(khachHang == other.khachHang)) {
        throw LoiCuaHang("Khong the gop hoa don khac khach hang.");
    }
    if (std::fabs(giamGia - other.giamGia) > 1e-6) {
        throw LoiCuaHang("Khong the gop hoa don khac muc giam gia.");
    }
    Bill ketQua(maHoaDon + "+" + other.maHoaDon, khachHang, ngayLap, giamGia);
    for (const BillItem& dong : danhSachDong) {
        ketQua.themDong(dong);
    }
    for (const BillItem& dong : other.danhSachDong) {
        ketQua.themDong(dong);
    }
    return ketQua;
}
