#include "VehicleFactory.h"
#include "Car.h"
#include "LoiCuaHang.h"
#include "Motorbike.h"
#include "Truck.h"

#include <cctype>
#include <cmath>
#include <stdexcept>

namespace {

std::string chuyenChuThuong(const std::string& s) {
    std::string ketQua;
    ketQua.reserve(s.size());
    for (char c : s) {
        ketQua.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }
    return ketQua;
}

bool chiChuaKhoangTrang(const std::string& s) {
    for (char c : s) {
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

int docSoNguyen(const std::string& s, const std::string& tenTruong) {
    if (s.empty() || std::isspace(static_cast<unsigned char>(s[0]))) {
        throw LoiCuaHang("Gia tri so nguyen khong hop le cho " + tenTruong + ".");
    }
    try {
        std::size_t viTri = 0;
        int giaTri = std::stoi(s, &viTri);
        if (viTri != s.size()) {
            throw LoiCuaHang("Gia tri so nguyen chua ky tu thua cho " + tenTruong + ".");
        }
        return giaTri;
    } catch (const std::invalid_argument&) {
        throw LoiCuaHang("Khong the chuyen sang so nguyen cho " + tenTruong + ".");
    } catch (const std::out_of_range&) {
        throw LoiCuaHang("Gia tri so nguyen vuot pham vi cho " + tenTruong + ".");
    }
}

double docSoThuc(const std::string& s, const std::string& tenTruong) {
    if (s.empty() || std::isspace(static_cast<unsigned char>(s[0]))) {
        throw LoiCuaHang("Gia tri so thuc khong hop le cho " + tenTruong + ".");
    }
    try {
        std::size_t viTri = 0;
        double giaTri = std::stod(s, &viTri);
        if (viTri != s.size() || !std::isfinite(giaTri)) {
            throw LoiCuaHang("Gia tri so thuc khong hop le cho " + tenTruong + ".");
        }
        return giaTri;
    } catch (const std::invalid_argument&) {
        throw LoiCuaHang("Khong the chuyen sang so thuc cho " + tenTruong + ".");
    } catch (const std::out_of_range&) {
        throw LoiCuaHang("Gia tri so thuc vuot pham vi cho " + tenTruong + ".");
    }
}

} // namespace

std::unique_ptr<Vehicle> VehicleFactory::tao(const std::string& loai,
                                             const std::vector<std::string>& truong) {
    std::string loaiThuong = chuyenChuThuong(loai);
    if (loaiThuong != "car" && loaiThuong != "motorbike" && loaiThuong != "truck") {
        throw LoiCuaHang("Loai xe khong hop le: " + loai);
    }

    if (truong.size() != 12) {
        throw LoiCuaHang("So luong truong du lieu xe phai bang 12.");
    }

    const std::string& maXe = truong[0];
    const std::string& tenXe = truong[1];
    const std::string& hangSanXuat = truong[2];
    const std::string& mauSac = truong[4];
    const std::string& loaiNhienLieu = truong[7];

    kiemTraTruongVanBan(maXe, "Ma xe");
    kiemTraTruongVanBan(tenXe, "Ten xe");
    kiemTraTruongVanBan(hangSanXuat, "Hang san xuat");
    kiemTraTruongVanBan(mauSac, "Mau sac");
    kiemTraTruongVanBan(loaiNhienLieu, "Loai nhien lieu");

    int namSanXuat = docSoNguyen(truong[3], "nam san xuat");
    double giaBan = docSoThuc(truong[5], "gia ban");
    int soLuongTon = docSoNguyen(truong[6], "so luong ton");
    double congSuat = docSoThuc(truong[8], "cong suat");
    double trongLuong = docSoThuc(truong[9], "trong luong");

    if (namSanXuat < 1900 || namSanXuat > 2100) {
        throw LoiCuaHang("Nam san xuat phai nam trong khoang 1900..2100.");
    }
    if (giaBan <= 0.0) {
        throw LoiCuaHang("Gia ban phai lon hon 0.");
    }
    if (soLuongTon < 0) {
        throw LoiCuaHang("So luong ton khong duoc am.");
    }
    if (congSuat <= 0.0) {
        throw LoiCuaHang("Cong suat phai lon hon 0.");
    }
    if (trongLuong <= 0.0) {
        throw LoiCuaHang("Trong luong phai lon hon 0.");
    }

    if (loaiThuong == "car") {
        int soChoNgoi = docSoNguyen(truong[10], "so cho ngoi");
        const std::string& kieuHopSo = truong[11];
        if (soChoNgoi <= 0) {
            throw LoiCuaHang("So cho ngoi phai lon hon 0.");
        }
        kiemTraTruongVanBan(kieuHopSo, "Kieu hop so");
        return std::make_unique<Car>(maXe, tenXe, hangSanXuat, namSanXuat, mauSac,
                                     giaBan, soLuongTon, loaiNhienLieu, congSuat,
                                     trongLuong, soChoNgoi, kieuHopSo);
    }

    if (loaiThuong == "motorbike") {
        int phanKhoi = docSoNguyen(truong[10], "phan khoi");
        const std::string& loaiXeMay = truong[11];
        if (phanKhoi <= 0) {
            throw LoiCuaHang("Phan khoi phai lon hon 0.");
        }
        kiemTraTruongVanBan(loaiXeMay, "Loai xe may");
        return std::make_unique<Motorbike>(maXe, tenXe, hangSanXuat, namSanXuat, mauSac,
                                           giaBan, soLuongTon, loaiNhienLieu, congSuat,
                                           trongLuong, phanKhoi, loaiXeMay);
    }

    // truck
    double taiTrong = docSoThuc(truong[10], "tai trong");
    int soBanhXe = docSoNguyen(truong[11], "so banh xe");
    if (taiTrong <= 0.0) {
        throw LoiCuaHang("Tai trong phai lon hon 0.");
    }
    if (soBanhXe <= 0) {
        throw LoiCuaHang("So banh xe phai lon hon 0.");
    }
    return std::make_unique<Truck>(maXe, tenXe, hangSanXuat, namSanXuat, mauSac,
                                   giaBan, soLuongTon, loaiNhienLieu, congSuat,
                                   trongLuong, taiTrong, soBanhXe);
}
