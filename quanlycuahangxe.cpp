

#include <algorithm>
#include <cctype>
#include <cmath>
#include <ctime>
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <ostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class LoiCuaHang;
class Vehicle;


class LoiCuaHang : public std::exception {
private:
    std::string thongBao;

public:
    explicit LoiCuaHang(const std::string& thongBao)
        : thongBao(thongBao) {}

    const char* what() const noexcept override {
        return thongBao.c_str();
    }

    const std::string& getThongBao() const noexcept {
        return thongBao;
    }
};


namespace {

struct ThoatEOF {};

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

void xoaCRCuoi(std::string& dong) {
    if (!dong.empty() && dong.back() == '\r') {
        dong.pop_back();
    }
}

bool docDongCoDuLieu(std::ifstream& file, std::string& dong, std::size_t& soDongFile) {
    while (std::getline(file, dong)) {
        ++soDongFile;
        xoaCRCuoi(dong);
        if (!dong.empty() && !chiChuaKhoangTrang(dong)) {
            return true;
        }
    }
    return false;
}

std::vector<std::string> tachChuoi(const std::string& dong, char kyTuNganCach) {
    std::vector<std::string> ketQua;
    std::size_t batDau = 0;
    while (true) {
        std::size_t viTri = dong.find(kyTuNganCach, batDau);
        if (viTri == std::string::npos) {
            ketQua.push_back(dong.substr(batDau));
            break;
        }
        ketQua.push_back(dong.substr(batDau, viTri - batDau));
        batDau = viTri + 1;
    }
    return ketQua;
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

int docSoNguyen(const std::string& s, const std::string& nguCanh) {
    if (s.empty() || std::isspace(static_cast<unsigned char>(s[0]))) {
        throw LoiCuaHang("Gia tri so nguyen khong hop le (" + nguCanh + ").");
    }
    try {
        std::size_t viTri = 0;
        int giaTri = std::stoi(s, &viTri);
        if (viTri != s.size()) {
            throw LoiCuaHang("Gia tri so nguyen chua ky tu thua (" + nguCanh + ").");
        }
        return giaTri;
    } catch (const std::invalid_argument&) {
        throw LoiCuaHang("Khong the chuyen sang so nguyen (" + nguCanh + ").");
    } catch (const std::out_of_range&) {
        throw LoiCuaHang("Gia tri so nguyen vuot pham vi (" + nguCanh + ").");
    }
}

double docSoThuc(const std::string& s, const std::string& nguCanh) {
    if (s.empty() || std::isspace(static_cast<unsigned char>(s[0]))) {
        throw LoiCuaHang("Gia tri so thuc khong hop le (" + nguCanh + ").");
    }
    try {
        std::size_t viTri = 0;
        double giaTri = std::stod(s, &viTri);
        if (viTri != s.size() || !std::isfinite(giaTri)) {
            throw LoiCuaHang("Gia tri so thuc khong hop le (" + nguCanh + ").");
        }
        return giaTri;
    } catch (const std::invalid_argument&) {
        throw LoiCuaHang("Khong the chuyen sang so thuc (" + nguCanh + ").");
    } catch (const std::out_of_range&) {
        throw LoiCuaHang("Gia tri so thuc vuot pham vi (" + nguCanh + ").");
    }
}

int tachSoHoaDon(const std::string& maHD) {
    if (maHD.size() < 3) {
        return 0;
    }
    if (std::tolower(static_cast<unsigned char>(maHD[0])) != 'h' ||
        std::tolower(static_cast<unsigned char>(maHD[1])) != 'd') {
        return 0;
    }
    std::string phanSo = maHD.substr(2);
    for (char c : phanSo) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return 0;
        }
    }
    try {
        return std::stoi(phanSo);
    } catch (const std::out_of_range&) {
        return 0;
    }
}

std::string taoMaHoaDon(int soThuTu) {
    std::ostringstream oss;
    oss << "HD" << std::setw(2) << std::setfill('0') << soThuTu;
    return oss.str();
}

std::string layNgayHienTai() {
    std::time_t now = std::time(nullptr);
    std::tm tmBuf{};
#ifdef _WIN32
    localtime_s(&tmBuf, &now);
#else
    localtime_r(&now, &tmBuf);
#endif
    std::ostringstream oss;
    oss << (tmBuf.tm_year + 1900) << '-'
        << std::setw(2) << std::setfill('0') << (tmBuf.tm_mon + 1) << '-'
        << std::setw(2) << std::setfill('0') << tmBuf.tm_mday;
    return oss.str();
}

std::string trichThang(const std::string& ngayLap) {
    if (ngayLap.size() >= 7 && ngayLap[4] == '-') {
        return ngayLap.substr(0, 7);
    }
    return ngayLap;
}

std::string nhapChuoi(const std::string& nhac) {
    std::cout << nhac;
    std::string dong;
    if (!std::getline(std::cin, dong)) {
        throw ThoatEOF{};
    }
    xoaCRCuoi(dong);
    return dong;
}

int nhapSoNguyen(const std::string& nhac) {
    while (true) {
        std::string dong = nhapChuoi(nhac);
        try {
            std::size_t viTri = 0;
            int giaTri = std::stoi(dong, &viTri);
            if (viTri == dong.size()) {
                return giaTri;
            }
        } catch (const std::exception&) {
        }
        std::cout << "[Loi] Vui long nhap mot so nguyen hop le.\n";
    }
}

double nhapSoThuc(const std::string& nhac) {
    while (true) {
        std::string dong = nhapChuoi(nhac);
        try {
            std::size_t viTri = 0;
            double giaTri = std::stod(dong, &viTri);
            if (viTri == dong.size() && std::isfinite(giaTri)) {
                return giaTri;
            }
        } catch (const std::exception&) {
        }
        std::cout << "[Loi] Vui long nhap mot so thuc hop le.\n";
    }
}

} 


class Vehicle {
protected:
    std::string maXe;
    std::string tenXe;
    std::string hangSanXuat;
    int namSanXuat;
    std::string mauSac;
    double giaBan;
    int soLuongTon;
    std::string loaiNhienLieu;
    double congSuat;   // ma luc
    double trongLuong; // kg

public:
    Vehicle(const std::string& maXe,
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

    virtual ~Vehicle() = default;

    std::string getMaXe() const { return maXe; }
    std::string getTenXe() const { return tenXe; }
    std::string getMauSac() const { return mauSac; }
    double getGiaBan() const { return giaBan; }
    int getSoLuongTon() const { return soLuongTon; }

    std::string getHangSanXuat() const { return hangSanXuat; }
    int getNamSanXuat() const { return namSanXuat; }
    std::string getLoaiNhienLieu() const { return loaiNhienLieu; }
    double getCongSuat() const { return congSuat; }
    double getTrongLuong() const { return trongLuong; }

    void setSoLuongTon(int soLuong) {
        if (soLuong < 0) {
            throw std::invalid_argument("So luong ton khong duoc am.");
        }
        soLuongTon = soLuong;
    }

    virtual std::string getLoaiXe() const = 0;
    virtual std::unique_ptr<Vehicle> clone() const = 0;

    virtual void hienThiThongTin() const {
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

    virtual double tinhPhiBaoTri() const {
        return giaBan * 0.01;
    }

    virtual std::vector<std::string> layTruong() const {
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

    bool operator==(const Vehicle& other) const {
        return maXe == other.maXe;
    }

    friend std::ostream& operator<<(std::ostream& os, const Vehicle& v) {
        os << "[" << v.getLoaiXe() << "] "
           << v.maXe << " - " << v.tenXe
           << " (" << v.hangSanXuat << ", " << v.namSanXuat << ", " << v.mauSac << ")"
           << " | Gia: " << dinhDangSoThuc(v.giaBan) << " VND"
           << " | Ton: " << v.soLuongTon;
        return os;
    }
};

namespace {

void kiemTraHopLeXe(const Vehicle& xe) {
    kiemTraTruongVanBan(xe.getMaXe(), "Ma xe");
    kiemTraTruongVanBan(xe.getTenXe(), "Ten xe");
    kiemTraTruongVanBan(xe.getHangSanXuat(), "Hang san xuat");
    kiemTraTruongVanBan(xe.getMauSac(), "Mau sac");
    kiemTraTruongVanBan(xe.getLoaiNhienLieu(), "Loai nhien lieu");

    if (xe.getNamSanXuat() < 1900 || xe.getNamSanXuat() > 2100) {
        throw LoiCuaHang("Nam san xuat phai nam trong khoang 1900..2100.");
    }
    if (!(xe.getGiaBan() > 0.0) || !std::isfinite(xe.getGiaBan())) {
        throw LoiCuaHang("Gia ban phai lon hon 0.");
    }
    if (xe.getSoLuongTon() < 0) {
        throw LoiCuaHang("So luong ton khong duoc am.");
    }
    if (!(xe.getCongSuat() > 0.0) || !std::isfinite(xe.getCongSuat())) {
        throw LoiCuaHang("Cong suat phai lon hon 0.");
    }
    if (!(xe.getTrongLuong() > 0.0) || !std::isfinite(xe.getTrongLuong())) {
        throw LoiCuaHang("Trong luong phai lon hon 0.");
    }
}

} 


class Car : public Vehicle {
private:
    int soChoNgoi;
    std::string kieuHopSo;

public:
    Car(const std::string& maXe,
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
        : Vehicle(maXe, tenXe, hangSanXuat, namSanXuat, mauSac, giaBan,
                  soLuongTon, loaiNhienLieu, congSuat, trongLuong),
          soChoNgoi(soChoNgoi),
          kieuHopSo(kieuHopSo) {}

    int getSoChoNgoi() const { return soChoNgoi; }
    std::string getKieuHopSo() const { return kieuHopSo; }

    void hienThiThongTin() const override {
        Vehicle::hienThiThongTin();
        std::cout << "So cho ngoi: " << soChoNgoi << '\n'
                  << "Kieu hop so: " << kieuHopSo << '\n'
                  << "Phi bao tri: " << dinhDangSoThuc(tinhPhiBaoTri()) << " VND\n";
    }

    double tinhPhiBaoTri() const override {
        return giaBan * 0.02 + soChoNgoi * 200000.0;
    }

    std::string getLoaiXe() const override {
        return "Car";
    }

    std::unique_ptr<Vehicle> clone() const override {
        return std::make_unique<Car>(*this);
    }

    std::vector<std::string> layTruong() const override {
        std::vector<std::string> truong = Vehicle::layTruong();
        truong.push_back(std::to_string(soChoNgoi));
        truong.push_back(kieuHopSo);
        return truong;
    }
};


class Motorbike : public Vehicle {
private:
    int phanKhoi;
    std::string loaiXeMay;

public:
    Motorbike(const std::string& maXe,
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
        : Vehicle(maXe, tenXe, hangSanXuat, namSanXuat, mauSac, giaBan,
                  soLuongTon, loaiNhienLieu, congSuat, trongLuong),
          phanKhoi(phanKhoi),
          loaiXeMay(loaiXeMay) {}

    int getPhanKhoi() const { return phanKhoi; }
    std::string getLoaiXeMay() const { return loaiXeMay; }

    void hienThiThongTin() const override {
        Vehicle::hienThiThongTin();
        std::cout << "Phan khoi: " << phanKhoi << " cc\n"
                  << "Loai xe may: " << loaiXeMay << '\n'
                  << "Phi bao tri: " << dinhDangSoThuc(tinhPhiBaoTri()) << " VND\n";
    }

    double tinhPhiBaoTri() const override {
        return giaBan * 0.015 + phanKhoi * 3000.0;
    }

    std::string getLoaiXe() const override {
        return "Motorbike";
    }

    std::unique_ptr<Vehicle> clone() const override {
        return std::make_unique<Motorbike>(*this);
    }

    std::vector<std::string> layTruong() const override {
        std::vector<std::string> truong = Vehicle::layTruong();
        truong.push_back(std::to_string(phanKhoi));
        truong.push_back(loaiXeMay);
        return truong;
    }
};


class Truck : public Vehicle {
private:
    double taiTrong;
    int soBanhXe;

public:
    Truck(const std::string& maXe,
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
        : Vehicle(maXe, tenXe, hangSanXuat, namSanXuat, mauSac, giaBan,
                  soLuongTon, loaiNhienLieu, congSuat, trongLuong),
          taiTrong(taiTrong),
          soBanhXe(soBanhXe) {}

    double getTaiTrong() const { return taiTrong; }
    int getSoBanhXe() const { return soBanhXe; }

    void hienThiThongTin() const override {
        Vehicle::hienThiThongTin();
        std::cout << "Tai trong: " << dinhDangSoThuc(taiTrong) << " tan\n"
                  << "So banh xe: " << soBanhXe << '\n'
                  << "Phi bao tri: " << dinhDangSoThuc(tinhPhiBaoTri()) << " VND\n";
    }

    double tinhPhiBaoTri() const override {
        return giaBan * 0.025 + taiTrong * 500000.0 + soBanhXe * 150000.0;
    }

    std::string getLoaiXe() const override {
        return "Truck";
    }

    std::unique_ptr<Vehicle> clone() const override {
        return std::make_unique<Truck>(*this);
    }

    std::vector<std::string> layTruong() const override {
        std::vector<std::string> truong = Vehicle::layTruong();
        truong.push_back(dinhDangSoThuc(taiTrong));
        truong.push_back(std::to_string(soBanhXe));
        return truong;
    }
};


class VehicleFactory {
public:
    static std::unique_ptr<Vehicle> tao(const std::string& loai,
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
};


class Customer {
private:
    std::string maKH;
    std::string hoTen;
    std::string soDienThoai;
    std::string diaChi;

public:
    Customer(const std::string& maKH,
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

    std::string getMaKH() const { return maKH; }
    std::string getHoTen() const { return hoTen; }
    std::string getSoDienThoai() const { return soDienThoai; }
    std::string getDiaChi() const { return diaChi; }

    void hienThiThongTin() const {
        std::cout << "Ma KH: " << maKH << '\n'
                  << "Ho ten: " << hoTen << '\n'
                  << "So dien thoai: " << soDienThoai << '\n'
                  << "Dia chi: " << diaChi << '\n';
    }

    bool operator==(const Customer& other) const {
        return maKH == other.maKH;
    }
};


class BillItem {
private:
    std::unique_ptr<Vehicle> xe; 
    int soLuong;

public:
    BillItem(const Vehicle& xe, int soLuong)
        : xe(nullptr),
          soLuong(soLuong) {
        if (soLuong <= 0) {
            throw LoiCuaHang("So luong mua phai lon hon 0.");
        }
        this->xe = xe.clone();
        if (!this->xe) {
            throw LoiCuaHang("Khong the tao ban sao xe cho dong hoa don.");
        }
        this->xe->setSoLuongTon(0);
    }

    BillItem(const BillItem& other)
        : xe(other.xe ? other.xe->clone() : nullptr),
          soLuong(other.soLuong) {}

    BillItem& operator=(const BillItem& other) {
        if (this != &other) {
            std::unique_ptr<Vehicle> banSao = other.xe ? other.xe->clone() : nullptr;
            xe = std::move(banSao);
            soLuong = other.soLuong;
        }
        return *this;
    }

    BillItem(BillItem&& other) noexcept = default;
    BillItem& operator=(BillItem&& other) noexcept = default;
    ~BillItem() = default;

    const Vehicle& getXe() const {
        if (!xe) {
            throw LoiCuaHang("Dong hoa don khong con du lieu xe.");
        }
        return *xe;
    }

    int getSoLuong() const { return soLuong; }

    void tangSoLuong(int them) {
        if (them <= 0) {
            throw LoiCuaHang("So luong tang them phai lon hon 0.");
        }
        soLuong += them;
    }

    double tinhThanhTien() const {
        if (!xe) {
            throw LoiCuaHang("Dong hoa don khong con du lieu xe.");
        }
        return xe->getGiaBan() * soLuong;
    }
};


class Bill {
private:
    std::string maHoaDon;
    Customer khachHang; // ban sao
    std::string ngayLap;
    double giamGia; // phan tram (0..100)
    std::vector<BillItem> danhSachDong;

public:
    Bill(const std::string& maHD,
         const Customer& kh,
         const std::string& ngay,
         double giamGia = 0.0)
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

    std::string getMaHoaDon() const { return maHoaDon; }
    std::string getMaKH() const { return khachHang.getMaKH(); }
    const Customer& getKhachHang() const { return khachHang; }
    std::string getNgayLap() const { return ngayLap; }
    double getGiamGia() const { return giamGia; }

    void themDong(const Vehicle& xe, int soLuong) {
        BillItem dong(xe, soLuong);
        themDong(dong);
    }

    void themDong(const BillItem& dong) {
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

    const std::vector<BillItem>& getDanhSachDong() const {
        return danhSachDong;
    }

    double tinhTongTien() const {
        double tamTinh = 0.0;
        for (const BillItem& dong : danhSachDong) {
            tamTinh += dong.tinhThanhTien();
        }
        return tamTinh * (1.0 - giamGia / 100.0);
    }

    void inHoaDon() const {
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

    Bill operator+(const Bill& other) const {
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
};


class FileManager {
public:
    static void ghiDanhSachXe(const std::string& tenFile,
                              const std::vector<std::unique_ptr<Vehicle>>& ds) {
        std::ofstream file(tenFile);
        if (!file.is_open()) {
            throw LoiCuaHang("Khong the mo tep de ghi danh sach xe: " + tenFile);
        }

        for (const auto& xe : ds) {
            if (!xe) {
                throw LoiCuaHang("Danh sach xe chua con tro rong khi ghi tep.");
            }
            std::vector<std::string> truong = xe->layTruong();
            if (truong.size() != 12) {
                throw LoiCuaHang("Du lieu xe khong du 12 truong khi ghi tep: " + xe->getMaXe());
            }
            file << xe->getLoaiXe();
            for (const std::string& giaTri : truong) {
                file << '|' << giaTri;
            }
            file << '\n';
        }

        file.flush();
        if (!file.good()) {
            throw LoiCuaHang("Loi khi ghi du lieu vao tep xe: " + tenFile);
        }
    }

    static std::vector<std::unique_ptr<Vehicle>> docDanhSachXe(const std::string& tenFile) {
        std::ifstream file(tenFile);
        if (!file.is_open()) {
            throw LoiCuaHang("Khong the mo tep de doc danh sach xe: " + tenFile);
        }

        std::vector<std::unique_ptr<Vehicle>> ketQua;
        std::string dong;
        std::size_t soDongFile = 0;

        while (docDongCoDuLieu(file, dong, soDongFile)) {
            std::vector<std::string> cot = tachChuoi(dong, '|');
            if (cot.size() != 13) {
                throw LoiCuaHang("Tep xe " + tenFile + " dong " + std::to_string(soDongFile) +
                                 " phai co dung 13 cot.");
            }
            std::vector<std::string> truong(cot.begin() + 1, cot.end());
            try {
                ketQua.push_back(VehicleFactory::tao(cot[0], truong));
            } catch (const LoiCuaHang& e) {
                throw LoiCuaHang("Tep xe " + tenFile + " dong " + std::to_string(soDongFile) +
                                 ": " + e.what());
            }
        }

        if (file.bad()) {
            throw LoiCuaHang("Loi khi doc tep danh sach xe: " + tenFile);
        }
        return ketQua;
    }

    static void ghiKhachHang(const std::string& tenFile,
                             const std::vector<Customer>& ds) {
        std::ofstream file(tenFile);
        if (!file.is_open()) {
            throw LoiCuaHang("Khong the mo tep de ghi danh sach khach hang: " + tenFile);
        }

        for (const Customer& kh : ds) {
            file << kh.getMaKH() << '|'
                 << kh.getHoTen() << '|'
                 << kh.getSoDienThoai() << '|'
                 << kh.getDiaChi() << '\n';
        }

        file.flush();
        if (!file.good()) {
            throw LoiCuaHang("Loi khi ghi du lieu vao tep khach hang: " + tenFile);
        }
    }

    static std::vector<Customer> docKhachHang(const std::string& tenFile) {
        std::ifstream file(tenFile);
        if (!file.is_open()) {
            throw LoiCuaHang("Khong the mo tep de doc danh sach khach hang: " + tenFile);
        }

        std::vector<Customer> ketQua;
        std::string dong;
        std::size_t soDongFile = 0;

        while (docDongCoDuLieu(file, dong, soDongFile)) {
            std::vector<std::string> cot = tachChuoi(dong, '|');
            if (cot.size() != 4) {
                throw LoiCuaHang("Tep khach hang " + tenFile + " dong " + std::to_string(soDongFile) +
                                 " phai co dung 4 cot.");
            }
            try {
                ketQua.emplace_back(cot[0], cot[1], cot[2], cot[3]);
            } catch (const LoiCuaHang& e) {
                throw LoiCuaHang("Tep khach hang " + tenFile + " dong " + std::to_string(soDongFile) +
                                 ": " + e.what());
            }
        }

        if (file.bad()) {
            throw LoiCuaHang("Loi khi doc tep danh sach khach hang: " + tenFile);
        }
        return ketQua;
    }

    static void ghiHoaDon(const std::string& tenFile,
                          const std::vector<Bill>& ds) {
        std::ofstream file(tenFile);
        if (!file.is_open()) {
            throw LoiCuaHang("Khong the mo tep de ghi danh sach hoa don: " + tenFile);
        }

        for (const Bill& hd : ds) {
            const Customer& kh = hd.getKhachHang();
            const std::vector<BillItem>& dsDong = hd.getDanhSachDong();

            file << "BILL|"
                 << hd.getMaHoaDon() << '|'
                 << hd.getNgayLap() << '|'
                 << dinhDangSoThuc(hd.getGiamGia()) << '|'
                 << kh.getMaKH() << '|'
                 << kh.getHoTen() << '|'
                 << kh.getSoDienThoai() << '|'
                 << kh.getDiaChi() << '|'
                 << dsDong.size() << '\n';

            for (const BillItem& dong : dsDong) {
                const Vehicle& xe = dong.getXe();
                std::vector<std::string> truong = xe.layTruong();
                if (truong.size() != 12) {
                    throw LoiCuaHang("Du lieu xe trong hoa don " + hd.getMaHoaDon() +
                                     " khong du 12 truong.");
                }
                file << "ITEM|" << dong.getSoLuong() << '|' << xe.getLoaiXe();
                for (const std::string& giaTri : truong) {
                    file << '|' << giaTri;
                }
                file << '\n';
            }
        }

        file.flush();
        if (!file.good()) {
            throw LoiCuaHang("Loi khi ghi du lieu vao tep hoa don: " + tenFile);
        }
    }

    static std::vector<Bill> docHoaDon(const std::string& tenFile) {
        std::ifstream file(tenFile);
        if (!file.is_open()) {
            throw LoiCuaHang("Khong the mo tep de doc danh sach hoa don: " + tenFile);
        }

        std::vector<Bill> ketQua;
        std::string dong;
        std::size_t soDongFile = 0;

        while (docDongCoDuLieu(file, dong, soDongFile)) {
            std::vector<std::string> cot = tachChuoi(dong, '|');
            if (cot.size() != 9 || cot[0] != "BILL") {
                throw LoiCuaHang("Tep hoa don " + tenFile + " dong " + std::to_string(soDongFile) +
                                 " khong dung dinh dang BILL (9 cot).");
            }

            std::string nguCanhHD = tenFile + " dong " + std::to_string(soDongFile);
            double giamGia = docSoThuc(cot[3], nguCanhHD + " giamGia");
            int soDong = docSoNguyen(cot[8], nguCanhHD + " soDong");
            if (soDong < 0) {
                throw LoiCuaHang("Tep hoa don " + nguCanhHD + ": so dong hoa don khong duoc am.");
            }

            Customer kh(cot[4], cot[5], cot[6], cot[7]);
            Bill hd(cot[1], kh, cot[2], giamGia);

            for (int i = 0; i < soDong; ++i) {
                if (!docDongCoDuLieu(file, dong, soDongFile)) {
                    throw LoiCuaHang("Tep hoa don " + tenFile + ": thieu dong ITEM cho hoa don " +
                                     hd.getMaHoaDon() + ".");
                }
                std::string nguCanhItem = tenFile + " dong " + std::to_string(soDongFile);
                std::vector<std::string> cotItem = tachChuoi(dong, '|');
                if (cotItem.size() != 15 || cotItem[0] != "ITEM") {
                    throw LoiCuaHang("Tep hoa don " + nguCanhItem +
                                     " khong dung dinh dang ITEM (15 cot).");
                }
                int soLuong = docSoNguyen(cotItem[1], nguCanhItem + " soLuong");
                std::vector<std::string> truongXe(cotItem.begin() + 3, cotItem.end());
                try {
                    std::unique_ptr<Vehicle> xe = VehicleFactory::tao(cotItem[2], truongXe);
                    hd.themDong(*xe, soLuong);
                } catch (const LoiCuaHang& e) {
                    throw LoiCuaHang("Tep hoa don " + nguCanhItem + ": " + e.what());
                }
            }

            ketQua.push_back(std::move(hd));
        }

        if (file.bad()) {
            throw LoiCuaHang("Loi khi doc tep danh sach hoa don: " + tenFile);
        }
        return ketQua;
    }
};


class Shop {
private:
    std::string tenCuaHang;
    std::vector<std::unique_ptr<Vehicle>> danhSachXe;
    std::vector<Customer> danhSachKH;
    std::vector<Bill> danhSachHoaDon;
    int soThuTuHoaDon = 0;

    Vehicle* timTheoMa(const std::string& maXe) {
        for (auto& xe : danhSachXe) {
            if (xe && xe->getMaXe() == maXe) {
                return xe.get();
            }
        }
        return nullptr;
    }

    const Vehicle* timTheoMa(const std::string& maXe) const {
        for (const auto& xe : danhSachXe) {
            if (xe && xe->getMaXe() == maXe) {
                return xe.get();
            }
        }
        return nullptr;
    }

    void kiemTraDu(const std::string& maXe, int soLuong) const {
        if (soLuong <= 0) {
            throw LoiCuaHang("So luong mua phai lon hon 0 cho ma xe: " + maXe);
        }
        const Vehicle* xe = timTheoMa(maXe);
        if (!xe) {
            throw LoiCuaHang("Khong tim thay xe trong kho: " + maXe);
        }
        if (xe->getSoLuongTon() < soLuong) {
            throw LoiCuaHang("Khong du so luong ton cho xe " + maXe +
                             " (con " + std::to_string(xe->getSoLuongTon()) +
                             ", yeu cau " + std::to_string(soLuong) + ").");
        }
    }

public:
    explicit Shop(const std::string& tenCuaHang = "Cua Hang Ban Xe")
        : tenCuaHang(tenCuaHang) {
        if (tenCuaHang.empty() || chiChuaKhoangTrang(tenCuaHang)) {
            throw LoiCuaHang("Ten cua hang khong duoc de trong.");
        }
    }

    std::string getTenCuaHang() const { return tenCuaHang; }
    const std::vector<std::unique_ptr<Vehicle>>& getDanhSachXe() const { return danhSachXe; }
    const std::vector<Customer>& getDanhSachKH() const { return danhSachKH; }
    const std::vector<Bill>& getDanhSachHoaDon() const { return danhSachHoaDon; }

    void themXe(std::unique_ptr<Vehicle> xe) {
        if (!xe) {
            throw LoiCuaHang("Khong the them xe rong (nullptr).");
        }
        kiemTraHopLeXe(*xe);
        if (timTheoMa(xe->getMaXe()) != nullptr) {
            throw LoiCuaHang("Ma xe da ton tai trong kho: " + xe->getMaXe());
        }
        danhSachXe.push_back(std::move(xe));
    }

    void suaXe(const std::string& maXeCu, std::unique_ptr<Vehicle> xeMoi) {
        if (!xeMoi) {
            throw LoiCuaHang("Thong tin xe moi khong duoc rong (nullptr).");
        }
        kiemTraHopLeXe(*xeMoi);

        std::size_t viTri = danhSachXe.size();
        for (std::size_t i = 0; i < danhSachXe.size(); ++i) {
            if (danhSachXe[i] && danhSachXe[i]->getMaXe() == maXeCu) {
                viTri = i;
                break;
            }
        }
        if (viTri == danhSachXe.size()) {
            throw LoiCuaHang("Khong tim thay xe can sua: " + maXeCu);
        }

        if (xeMoi->getMaXe() != maXeCu && timTheoMa(xeMoi->getMaXe()) != nullptr) {
            throw LoiCuaHang("Ma xe moi da trung voi xe khac trong kho: " + xeMoi->getMaXe());
        }

        danhSachXe[viTri] = std::move(xeMoi);
    }

    void xoaXe(const std::string& maXe) {
        for (auto it = danhSachXe.begin(); it != danhSachXe.end(); ++it) {
            if (*it && (*it)->getMaXe() == maXe) {
                if ((*it)->getSoLuongTon() > 0) {
                    throw LoiCuaHang("Khong the xoa xe " + maXe +
                                     " vi van con ton kho (" +
                                     std::to_string((*it)->getSoLuongTon()) + ").");
                }
                danhSachXe.erase(it);
                return;
            }
        }
        throw LoiCuaHang("Khong tim thay xe can xoa: " + maXe);
    }

    std::vector<Vehicle*> timKiemXe(const std::string& tuKhoa) const {
        std::vector<Vehicle*> ketQua;
        if (tuKhoa.empty() || chiChuaKhoangTrang(tuKhoa)) {
            return ketQua;
        }
        std::string tuKhoaThuong = chuyenChuThuong(tuKhoa);
        for (const auto& xe : danhSachXe) {
            if (!xe) {
                continue;
            }
            bool khop =
                chuyenChuThuong(xe->getMaXe()).find(tuKhoaThuong) != std::string::npos ||
                chuyenChuThuong(xe->getTenXe()).find(tuKhoaThuong) != std::string::npos ||
                chuyenChuThuong(xe->getHangSanXuat()).find(tuKhoaThuong) != std::string::npos ||
                chuyenChuThuong(xe->getMauSac()).find(tuKhoaThuong) != std::string::npos ||
                chuyenChuThuong(xe->getLoaiNhienLieu()).find(tuKhoaThuong) != std::string::npos ||
                chuyenChuThuong(xe->getLoaiXe()).find(tuKhoaThuong) != std::string::npos;
            if (khop) {
                ketQua.push_back(xe.get());
            }
        }
        return ketQua;
    }

    std::vector<Vehicle*> timKiemTheoLoai(const std::string& loai) const {
        std::vector<Vehicle*> ketQua;
        std::string loaiThuong = chuyenChuThuong(loai);
        for (const auto& xe : danhSachXe) {
            if (xe && chuyenChuThuong(xe->getLoaiXe()) == loaiThuong) {
                ketQua.push_back(xe.get());
            }
        }
        return ketQua;
    }

    void sapXepTheoGia(bool tangDan = true) {
        std::stable_sort(danhSachXe.begin(), danhSachXe.end(),
                         [tangDan](const std::unique_ptr<Vehicle>& a,
                                   const std::unique_ptr<Vehicle>& b) {
                             if (tangDan) {
                                 return a->getGiaBan() < b->getGiaBan();
                             }
                             return a->getGiaBan() > b->getGiaBan();
                         });
    }

    void sapXepTheoLoai() {
        std::stable_sort(danhSachXe.begin(), danhSachXe.end(),
                         [](const std::unique_ptr<Vehicle>& a,
                            const std::unique_ptr<Vehicle>& b) {
                             if (a->getLoaiXe() != b->getLoaiXe()) {
                                 return a->getLoaiXe() < b->getLoaiXe();
                             }
                             return a->getMaXe() < b->getMaXe();
                         });
    }

    Bill banXe(const std::string& maKH,
               const std::map<std::string, int>& gioHang,
               double phanTramGiam = 0.0) {
        if (gioHang.empty()) {
            throw LoiCuaHang("Gio hang rong, khong the lap hoa don.");
        }
        if (!(phanTramGiam >= 0.0 && phanTramGiam <= 100.0)) {
            throw LoiCuaHang("Phan tram giam gia phai nam trong khoang 0..100.");
        }
        const Customer* kh = timKhachHang(maKH);
        if (!kh) {
            throw LoiCuaHang("Khong tim thay khach hang co ma: " + maKH);
        }

        for (const auto& [maXe, soLuong] : gioHang) {
            kiemTraDu(maXe, soLuong);
        }

        int soMoi = soThuTuHoaDon + 1;
        std::string maHD = taoMaHoaDon(soMoi);
        while (std::any_of(danhSachHoaDon.begin(), danhSachHoaDon.end(),
                           [&maHD](const Bill& b) { return b.getMaHoaDon() == maHD; })) {
            ++soMoi;
            maHD = taoMaHoaDon(soMoi);
        }

        Bill hd(maHD, *kh, layNgayHienTai(), phanTramGiam);
        for (const auto& [maXe, soLuong] : gioHang) {
            hd.themDong(*timTheoMa(maXe), soLuong);
        }
        danhSachHoaDon.push_back(std::move(hd));
        soThuTuHoaDon = soMoi;

        for (const auto& [maXe, soLuong] : gioHang) {
            Vehicle* xe = timTheoMa(maXe);
            xe->setSoLuongTon(xe->getSoLuongTon() - soLuong);
        }

        return danhSachHoaDon.back();
    }

    std::map<std::string, int> thongKeSoLuongBanTheoLoai() const {
        std::map<std::string, int> ketQua;
        for (const Bill& hd : danhSachHoaDon) {
            for (const BillItem& dong : hd.getDanhSachDong()) {
                ketQua[dong.getXe().getLoaiXe()] += dong.getSoLuong();
            }
        }
        return ketQua;
    }

    std::map<std::string, double> thongKeDoanhThuTheoThang() const {
        std::map<std::string, double> ketQua;
        for (const Bill& hd : danhSachHoaDon) {
            ketQua[trichThang(hd.getNgayLap())] += hd.tinhTongTien();
        }
        return ketQua;
    }

    std::vector<Vehicle*> top10XeGiaCaoNhat() const {
        std::vector<Vehicle*> banSao;
        banSao.reserve(danhSachXe.size());
        for (const auto& xe : danhSachXe) {
            if (xe) {
                banSao.push_back(xe.get());
            }
        }
        std::stable_sort(banSao.begin(), banSao.end(),
                         [](const Vehicle* a, const Vehicle* b) {
                             return a->getGiaBan() > b->getGiaBan();
                         });
        if (banSao.size() > 10) {
            banSao.resize(10);
        }
        return banSao;
    }

    void docFileDuLieu(const std::string& tenFile) {
        std::vector<std::unique_ptr<Vehicle>> xeTam =
            FileManager::docDanhSachXe(tenFile + "_xe.txt");
        std::vector<Customer> khTam =
            FileManager::docKhachHang(tenFile + "_khachhang.txt");
        std::vector<Bill> hdTam =
            FileManager::docHoaDon(tenFile + "_hoadon.txt");

        std::set<std::string> tapMaXe;
        for (const auto& xe : xeTam) {
            if (!xe) {
                throw LoiCuaHang("Tep xe chua doi tuong rong.");
            }
            kiemTraHopLeXe(*xe);
            if (!tapMaXe.insert(xe->getMaXe()).second) {
                throw LoiCuaHang("Du lieu tep xe bi trung ma xe: " + xe->getMaXe());
            }
        }

        std::set<std::string> tapMaKH;
        std::set<std::string> tapSDT;
        for (const Customer& kh : khTam) {
            if (!tapMaKH.insert(kh.getMaKH()).second) {
                throw LoiCuaHang("Du lieu tep khach hang bi trung ma KH: " + kh.getMaKH());
            }
            if (!tapSDT.insert(kh.getSoDienThoai()).second) {
                throw LoiCuaHang("Du lieu tep khach hang bi trung so dien thoai: " +
                                 kh.getSoDienThoai());
            }
        }

        std::set<std::string> tapMaHD;
        int maxSoThuTu = 0;
        for (const Bill& hd : hdTam) {
            if (!tapMaHD.insert(hd.getMaHoaDon()).second) {
                throw LoiCuaHang("Du lieu tep hoa don bi trung ma HD: " + hd.getMaHoaDon());
            }
            int so = tachSoHoaDon(hd.getMaHoaDon());
            if (so > maxSoThuTu) {
                maxSoThuTu = so;
            }
        }

        danhSachXe = std::move(xeTam);
        danhSachKH = std::move(khTam);
        danhSachHoaDon = std::move(hdTam);
        soThuTuHoaDon = maxSoThuTu;
    }

    void ghiFileDuLieu(const std::string& tenFile) const {
        FileManager::ghiDanhSachXe(tenFile + "_xe.txt", danhSachXe);
        FileManager::ghiKhachHang(tenFile + "_khachhang.txt", danhSachKH);
        FileManager::ghiHoaDon(tenFile + "_hoadon.txt", danhSachHoaDon);
    }

    void hienThiTonKho() const {
        std::cout << "=== TON KHO CUA HANG: " << tenCuaHang << " ===\n";
        if (danhSachXe.empty()) {
            std::cout << "(Kho hien dang trong)\n";
            return;
        }
        for (const auto& xe : danhSachXe) {
            if (xe) {
                std::cout << *xe << '\n';
            }
        }
    }

    int kiemTraTonKho(const std::string& maXe) const {
        const Vehicle* xe = timTheoMa(maXe);
        if (!xe) {
            return -1;
        }
        return xe->getSoLuongTon();
    }

    bool nhapThemSoLuong(const std::string& maXe, int soLuong) {
        if (soLuong <= 0) {
            return false;
        }
        Vehicle* xe = timTheoMa(maXe);
        if (!xe) {
            return false;
        }
        if (xe->getSoLuongTon() > std::numeric_limits<int>::max() - soLuong) {
            return false;
        }
        xe->setSoLuongTon(xe->getSoLuongTon() + soLuong);
        return true;
    }

    bool capNhatSoLuongTon(const std::string& maXe, int soLuongMoi) {
        if (soLuongMoi < 0) {
            return false;
        }
        Vehicle* xe = timTheoMa(maXe);
        if (!xe) {
            return false;
        }
        xe->setSoLuongTon(soLuongMoi);
        return true;
    }

    bool themKhachHang(const Customer& kh) {
        for (const Customer& hienCo : danhSachKH) {
            if (hienCo.getMaKH() == kh.getMaKH() ||
                hienCo.getSoDienThoai() == kh.getSoDienThoai()) {
                return false;
            }
        }
        danhSachKH.push_back(kh);
        return true;
    }

    bool suaKhachHang(const std::string& maKH, const Customer& khMoi) {
        std::size_t viTri = danhSachKH.size();
        for (std::size_t i = 0; i < danhSachKH.size(); ++i) {
            if (danhSachKH[i].getMaKH() == maKH) {
                viTri = i;
                break;
            }
        }
        if (viTri == danhSachKH.size()) {
            return false;
        }
        for (std::size_t i = 0; i < danhSachKH.size(); ++i) {
            if (i == viTri) {
                continue;
            }
            if (danhSachKH[i].getMaKH() == khMoi.getMaKH() ||
                danhSachKH[i].getSoDienThoai() == khMoi.getSoDienThoai()) {
                return false;
            }
        }
        danhSachKH[viTri] = khMoi;
        return true;
    }

    bool xoaKhachHang(const std::string& maKH) {
        auto it = std::find_if(danhSachKH.begin(), danhSachKH.end(),
                               [&maKH](const Customer& kh) { return kh.getMaKH() == maKH; });
        if (it == danhSachKH.end()) {
            return false;
        }
        for (const Bill& hd : danhSachHoaDon) {
            if (hd.getMaKH() == maKH) {
                return false;
            }
        }
        danhSachKH.erase(it);
        return true;
    }

    Customer* timKhachHang(const std::string& maKH) {
        for (Customer& kh : danhSachKH) {
            if (kh.getMaKH() == maKH) {
                return &kh;
            }
        }
        return nullptr;
    }

    const Customer* timKhachHang(const std::string& maKH) const {
        for (const Customer& kh : danhSachKH) {
            if (kh.getMaKH() == maKH) {
                return &kh;
            }
        }
        return nullptr;
    }

    void hienThiDanhSachKhachHang() const {
        std::cout << "=== DANH SACH KHACH HANG ===\n";
        if (danhSachKH.empty()) {
            std::cout << "(Chua co khach hang nao)\n";
            return;
        }
        for (const Customer& kh : danhSachKH) {
            kh.hienThiThongTin();
            std::cout << "----------------------------\n";
        }
    }

    void xemLichSuMuaHang(const std::string& maKH) const {
        std::vector<const Bill*> ds = timHoaDonTheoKhach(maKH);
        std::cout << "=== LICH SU MUA HANG CUA " << maKH << " ===\n";
        if (ds.empty()) {
            std::cout << "(Khong co hoa don nao)\n";
            return;
        }
        for (const Bill* hd : ds) {
            hd->inHoaDon();
        }
    }

    std::vector<Bill*> timHoaDonTheoKhach(const std::string& maKH) {
        std::vector<Bill*> ketQua;
        for (Bill& hd : danhSachHoaDon) {
            if (hd.getMaKH() == maKH) {
                ketQua.push_back(&hd);
            }
        }
        return ketQua;
    }

    std::vector<const Bill*> timHoaDonTheoKhach(const std::string& maKH) const {
        std::vector<const Bill*> ketQua;
        for (const Bill& hd : danhSachHoaDon) {
            if (hd.getMaKH() == maKH) {
                ketQua.push_back(&hd);
            }
        }
        return ketQua;
    }

    bool huyHoaDon(const std::string& maHD) {
        auto it = std::find_if(danhSachHoaDon.begin(), danhSachHoaDon.end(),
                               [&maHD](const Bill& hd) { return hd.getMaHoaDon() == maHD; });
        if (it == danhSachHoaDon.end()) {
            return false;
        }

        std::map<std::string, int> canHoan;
        for (const BillItem& dong : it->getDanhSachDong()) {
            const std::string maXe = dong.getXe().getMaXe();
            int sl = dong.getSoLuong();
            if (sl <= 0) {
                return false;
            }
            int& tong = canHoan[maXe];
            if (tong > std::numeric_limits<int>::max() - sl) {
                return false;
            }
            tong += sl;
        }

        for (const auto& [maXe, slHoan] : canHoan) {
            const Vehicle* xe = timTheoMa(maXe);
            if (!xe) {
                return false;
            }
            if (xe->getSoLuongTon() > std::numeric_limits<int>::max() - slHoan) {
                return false;
            }
        }

        for (const auto& [maXe, slHoan] : canHoan) {
            Vehicle* xe = timTheoMa(maXe);
            xe->setSoLuongTon(xe->getSoLuongTon() + slHoan);
        }
        danhSachHoaDon.erase(it);
        return true;
    }

    void xemChiTietHoaDon(const std::string& maHD) const {
        for (const Bill& hd : danhSachHoaDon) {
            if (hd.getMaHoaDon() == maHD) {
                hd.inHoaDon();
                return;
            }
        }
        std::cout << "Khong tim thay hoa don co ma: " << maHD << '\n';
    }
};


namespace {

std::unique_ptr<Vehicle> nhapThongTinXe(const std::string& maXeMacDinh = "") {
    std::string loai = nhapChuoi("Loai xe (Car / Motorbike / Truck): ");
    std::string maXe = maXeMacDinh.empty()
                           ? nhapChuoi("Ma xe: ")
                           : nhapChuoi("Ma xe moi (Enter de giu '" + maXeMacDinh + "'): ");
    if (maXe.empty() && !maXeMacDinh.empty()) {
        maXe = maXeMacDinh;
    }

    std::string tenXe = nhapChuoi("Ten xe: ");
    std::string hangSX = nhapChuoi("Hang san xuat: ");
    int namSX = nhapSoNguyen("Nam san xuat: ");
    std::string mauSac = nhapChuoi("Mau sac: ");
    double giaBan = nhapSoThuc("Gia ban (VND): ");
    int soLuongTon = nhapSoNguyen("So luong ton: ");
    std::string loaiNhienLieu = nhapChuoi("Loai nhien lieu: ");
    double congSuat = nhapSoThuc("Cong suat (ma luc): ");
    double trongLuong = nhapSoThuc("Trong luong (kg): ");

    std::string truong1, truong2;
    std::string loaiThuong = chuyenChuThuong(loai);
    if (loaiThuong == "car") {
        truong1 = std::to_string(nhapSoNguyen("So cho ngoi: "));
        truong2 = nhapChuoi("Kieu hop so: ");
    } else if (loaiThuong == "motorbike") {
        truong1 = std::to_string(nhapSoNguyen("Phan khoi (cc): "));
        truong2 = nhapChuoi("Loai xe may: ");
    } else if (loaiThuong == "truck") {
        truong1 = dinhDangSoThuc(nhapSoThuc("Tai trong (tan): "));
        truong2 = std::to_string(nhapSoNguyen("So banh xe: "));
    } else {
        throw LoiCuaHang("Loai xe khong hop le (chi nhan Car, Motorbike, Truck).");
    }

    std::vector<std::string> truong = {
        maXe,
        tenXe,
        hangSX,
        std::to_string(namSX),
        mauSac,
        dinhDangSoThuc(giaBan),
        std::to_string(soLuongTon),
        loaiNhienLieu,
        dinhDangSoThuc(congSuat),
        dinhDangSoThuc(trongLuong),
        truong1,
        truong2
    };
    return VehicleFactory::tao(loai, truong);
}

Customer nhapThongTinKhachHang(const std::string& maKHMacDinh = "") {
    std::string maKH = maKHMacDinh.empty()
                           ? nhapChuoi("Ma khach hang: ")
                           : maKHMacDinh;
    std::string hoTen = nhapChuoi("Ho ten: ");
    std::string sdt = nhapChuoi("So dien thoai: ");
    std::string diaChi = nhapChuoi("Dia chi: ");
    return Customer(maKH, hoTen, sdt, diaChi);
}

} 

class Main {
private:
    Shop shop;
    const std::string duongDanMacDinh = "data/cuahang";

    void menuQuanLyXe() {
        while (true) {
            std::cout << "\n--- QUAN LY XE ---\n"
                      << "1. Hien thi tat ca xe\n"
                      << "2. Them xe moi\n"
                      << "3. Sua thong tin xe\n"
                      << "4. Xoa xe (chi khi ton kho = 0)\n"
                      << "5. Tim kiem xe theo tu khoa\n"
                      << "6. Tim kiem xe theo loai\n"
                      << "7. Sap xep theo gia\n"
                      << "8. Sap xep theo loai\n"
                      << "0. Quay lai\n";
            int chon = nhapSoNguyen("Chon: ");
            if (chon == 0) {
                return;
            }
            try {
                switch (chon) {
                    case 1:
                        shop.hienThiTonKho();
                        break;
                    case 2: {
                        auto xe = nhapThongTinXe();
                        shop.themXe(std::move(xe));
                        std::cout << "Da them xe thanh cong.\n";
                        break;
                    }
                    case 3: {
                        std::string maCu = nhapChuoi("Nhap ma xe can sua: ");
                        auto xeMoi = nhapThongTinXe(maCu);
                        shop.suaXe(maCu, std::move(xeMoi));
                        std::cout << "Da cap nhat thong tin xe.\n";
                        break;
                    }
                    case 4: {
                        std::string maXe = nhapChuoi("Nhap ma xe can xoa: ");
                        shop.xoaXe(maXe);
                        std::cout << "Da xoa xe thanh cong.\n";
                        break;
                    }
                    case 5: {
                        std::string tuKhoa = nhapChuoi("Nhap tu khoa tim kiem: ");
                        auto kq = shop.timKiemXe(tuKhoa);
                        if (kq.empty()) {
                            std::cout << "Khong tim thay xe phu hop.\n";
                        } else {
                            for (const Vehicle* xe : kq) {
                                std::cout << *xe << '\n';
                            }
                        }
                        break;
                    }
                    case 6: {
                        std::string loai = nhapChuoi("Nhap loai xe (Car/Motorbike/Truck): ");
                        auto kq = shop.timKiemTheoLoai(loai);
                        if (kq.empty()) {
                            std::cout << "Khong tim thay xe thuoc loai: " << loai << '\n';
                        } else {
                            for (const Vehicle* xe : kq) {
                                std::cout << *xe << '\n';
                            }
                        }
                        break;
                    }
                    case 7: {
                        int kieu = nhapSoNguyen("1. Tang dan | 2. Giam dan: ");
                        shop.sapXepTheoGia(kieu != 2);
                        std::cout << "Da sap xep theo gia.\n";
                        shop.hienThiTonKho();
                        break;
                    }
                    case 8:
                        shop.sapXepTheoLoai();
                        std::cout << "Da sap xep theo loai.\n";
                        shop.hienThiTonKho();
                        break;
                    default:
                        std::cout << "Lua chon khong hop le.\n";
                }
            } catch (const LoiCuaHang& e) {
                std::cout << "[Loi nghiep vu] " << e.what() << '\n';
            } catch (const std::exception& e) {
                std::cout << "[Loi] " << e.what() << '\n';
            }
        }
    }

    void menuQuanLyKho() {
        while (true) {
            std::cout << "\n--- QUAN LY KHO ---\n"
                      << "1. Hien thi ton kho\n"
                      << "2. Kiem tra ton kho theo ma xe\n"
                      << "3. Nhap them so luong\n"
                      << "4. Cap nhat so luong ton\n"
                      << "0. Quay lai\n";
            int chon = nhapSoNguyen("Chon: ");
            if (chon == 0) {
                return;
            }
            try {
                switch (chon) {
                    case 1:
                        shop.hienThiTonKho();
                        break;
                    case 2: {
                        std::string maXe = nhapChuoi("Nhap ma xe: ");
                        int ton = shop.kiemTraTonKho(maXe);
                        if (ton == -1) {
                            std::cout << "Khong tim thay xe co ma: " << maXe << '\n';
                        } else if (ton == 0) {
                            std::cout << "Xe " << maXe << " hien dang TAM HET HANG (0).\n";
                        } else {
                            std::cout << "So luong ton cua " << maXe << ": " << ton << '\n';
                        }
                        break;
                    }
                    case 3: {
                        std::string maXe = nhapChuoi("Nhap ma xe: ");
                        int them = nhapSoNguyen("So luong nhap them: ");
                        if (shop.nhapThemSoLuong(maXe, them)) {
                            std::cout << "Da nhap them thanh cong. Ton moi: "
                                      << shop.kiemTraTonKho(maXe) << '\n';
                        } else {
                            std::cout << "[Loi] Khong the nhap them (ma xe khong ton tai, so luong <= 0 hoac tran so).\n";
                        }
                        break;
                    }
                    case 4: {
                        std::string maXe = nhapChuoi("Nhap ma xe: ");
                        int slMoi = nhapSoNguyen("So luong ton moi: ");
                        if (shop.capNhatSoLuongTon(maXe, slMoi)) {
                            std::cout << "Da cap nhat so luong ton thanh cong.\n";
                        } else {
                            std::cout << "[Loi] Khong the cap nhat (ma xe khong ton tai hoac so luong am).\n";
                        }
                        break;
                    }
                    default:
                        std::cout << "Lua chon khong hop le.\n";
                }
            } catch (const LoiCuaHang& e) {
                std::cout << "[Loi nghiep vu] " << e.what() << '\n';
            } catch (const std::exception& e) {
                std::cout << "[Loi] " << e.what() << '\n';
            }
        }
    }

    void menuQuanLyKhachHang() {
        while (true) {
            std::cout << "\n--- QUAN LY KHACH HANG ---\n"
                      << "1. Hien thi danh sach khach hang\n"
                      << "2. Them khach hang\n"
                      << "3. Sua thong tin khach hang\n"
                      << "4. Xoa khach hang\n"
                      << "5. Tim khach hang theo ma\n"
                      << "6. Xem lich su mua hang\n"
                      << "0. Quay lai\n";
            int chon = nhapSoNguyen("Chon: ");
            if (chon == 0) {
                return;
            }
            try {
                switch (chon) {
                    case 1:
                        shop.hienThiDanhSachKhachHang();
                        break;
                    case 2: {
                        Customer kh = nhapThongTinKhachHang();
                        if (shop.themKhachHang(kh)) {
                            std::cout << "Da them khach hang thanh cong.\n";
                        } else {
                            std::cout << "[Loi] Trung ma khach hang hoac so dien thoai.\n";
                        }
                        break;
                    }
                    case 3: {
                        std::string maKH = nhapChuoi("Nhap ma khach hang can sua: ");
                        Customer khMoi = nhapThongTinKhachHang(maKH);
                        if (shop.suaKhachHang(maKH, khMoi)) {
                            std::cout << "Da cap nhat khach hang thanh cong.\n";
                        } else {
                            std::cout << "[Loi] Khong tim thay khach hang hoac trung SDT voi khach khac.\n";
                        }
                        break;
                    }
                    case 4: {
                        std::string maKH = nhapChuoi("Nhap ma khach hang can xoa: ");
                        if (shop.xoaKhachHang(maKH)) {
                            std::cout << "Da xoa khach hang thanh cong.\n";
                        } else {
                            std::cout << "[Loi] Khong tim thay khach hang hoac khach da co hoa don.\n";
                        }
                        break;
                    }
                    case 5: {
                        std::string maKH = nhapChuoi("Nhap ma khach hang: ");
                        Customer* kh = shop.timKhachHang(maKH);
                        if (!kh) {
                            std::cout << "Khong tim thay khach hang: " << maKH << '\n';
                        } else {
                            kh->hienThiThongTin();
                        }
                        break;
                    }
                    case 6: {
                        std::string maKH = nhapChuoi("Nhap ma khach hang: ");
                        shop.xemLichSuMuaHang(maKH);
                        break;
                    }
                    default:
                        std::cout << "Lua chon khong hop le.\n";
                }
            } catch (const LoiCuaHang& e) {
                std::cout << "[Loi nghiep vu] " << e.what() << '\n';
            } catch (const std::exception& e) {
                std::cout << "[Loi] " << e.what() << '\n';
            }
        }
    }

    void menuBanXeVaHoaDon() {
        while (true) {
            std::cout << "\n--- BAN XE & HOA DON ---\n"
                      << "1. Ban xe (lap hoa don nhieu dong)\n"
                      << "2. Xem chi tiet hoa don\n"
                      << "3. Tim hoa don theo khach hang\n"
                      << "4. Huy hoa don (hoan kho nguyen tu)\n"
                      << "0. Quay lai\n";
            int chon = nhapSoNguyen("Chon: ");
            if (chon == 0) {
                return;
            }
            try {
                switch (chon) {
                    case 1: {
                        std::string maKH = nhapChuoi("Nhap ma khach hang: ");
                        int soDong = nhapSoNguyen("So loai xe muon mua: ");
                        std::map<std::string, int> gioHang;
                        for (int i = 0; i < soDong; ++i) {
                            std::cout << "  Dong " << (i + 1) << ":\n";
                            std::string maXe = nhapChuoi("  Ma xe: ");
                            int sl = nhapSoNguyen("  So luong: ");
                            if (sl <= 0) {
                                throw LoiCuaHang("So luong mua phai lon hon 0.");
                            }
                            gioHang[maXe] += sl;
                        }
                        double giamGia = nhapSoThuc("Phan tram giam gia (0..100): ");
                        Bill hd = shop.banXe(maKH, gioHang, giamGia);
                        std::cout << "Ban xe thanh cong!\n";
                        hd.inHoaDon();
                        break;
                    }
                    case 2: {
                        std::string maHD = nhapChuoi("Nhap ma hoa don: ");
                        shop.xemChiTietHoaDon(maHD);
                        break;
                    }
                    case 3: {
                        std::string maKH = nhapChuoi("Nhap ma khach hang: ");
                        auto ds = shop.timHoaDonTheoKhach(maKH);
                        if (ds.empty()) {
                            std::cout << "Khach hang chua co hoa don nao.\n";
                        } else {
                            for (const Bill* hd : ds) {
                                hd->inHoaDon();
                            }
                        }
                        break;
                    }
                    case 4: {
                        std::string maHD = nhapChuoi("Nhap ma hoa don can huy: ");
                        if (shop.huyHoaDon(maHD)) {
                            std::cout << "Da huy hoa don va hoan kho thanh cong.\n";
                        } else {
                            std::cout << "[Loi] Khong the huy hoa don (khong ton tai hoac co xe da bi xoa khoi kho).\n";
                        }
                        break;
                    }
                    default:
                        std::cout << "Lua chon khong hop le.\n";
                }
            } catch (const LoiCuaHang& e) {
                std::cout << "[Loi nghiep vu] " << e.what() << '\n';
            } catch (const std::exception& e) {
                std::cout << "[Loi] " << e.what() << '\n';
            }
        }
    }

    void menuThongKe() {
        while (true) {
            std::cout << "\n--- THONG KE & BAO CAO ---\n"
                      << "1. So luong xe da ban theo loai\n"
                      << "2. Doanh thu theo thang\n"
                      << "3. Top 10 xe gia cao nhat\n"
                      << "0. Quay lai\n";
            int chon = nhapSoNguyen("Chon: ");
            if (chon == 0) {
                return;
            }
            try {
                switch (chon) {
                    case 1: {
                        auto tk = shop.thongKeSoLuongBanTheoLoai();
                        std::cout << "=== SO LUONG BAN THEO LOAI ===\n";
                        if (tk.empty()) {
                            std::cout << "(Chua co du lieu ban hang)\n";
                        } else {
                            for (const auto& [loai, sl] : tk) {
                                std::cout << loai << ": " << sl << " chiec\n";
                            }
                        }
                        break;
                    }
                    case 2: {
                        auto tk = shop.thongKeDoanhThuTheoThang();
                        std::cout << "=== DOANH THU THEO THANG ===\n";
                        if (tk.empty()) {
                            std::cout << "(Chua co du lieu doanh thu)\n";
                        } else {
                            for (const auto& [thang, doanhThu] : tk) {
                                std::cout << thang << ": " << dinhDangSoThuc(doanhThu) << " VND\n";
                            }
                        }
                        break;
                    }
                    case 3: {
                        auto top = shop.top10XeGiaCaoNhat();
                        std::cout << "=== TOP 10 XE GIA CAO NHAT ===\n";
                        if (top.empty()) {
                            std::cout << "(Kho trong)\n";
                        } else {
                            for (std::size_t i = 0; i < top.size(); ++i) {
                                std::cout << (i + 1) << ". " << *top[i] << '\n';
                            }
                        }
                        break;
                    }
                    default:
                        std::cout << "Lua chon khong hop le.\n";
                }
            } catch (const LoiCuaHang& e) {
                std::cout << "[Loi nghiep vu] " << e.what() << '\n';
            } catch (const std::exception& e) {
                std::cout << "[Loi] " << e.what() << '\n';
            }
        }
    }

    void menuTepDuLieu() {
        while (true) {
            std::cout << "\n--- DOC / GHI TEP DU LIEU ---\n"
                      << "1. Doc du lieu tu tep\n"
                      << "2. Ghi du lieu ra tep\n"
                      << "0. Quay lai\n";
            int chon = nhapSoNguyen("Chon: ");
            if (chon == 0) {
                return;
            }
            try {
                if (chon == 1) {
                    std::string tienTo = nhapChuoi("Tien to tep (Enter de dung '" + duongDanMacDinh + "'): ");
                    if (tienTo.empty()) {
                        tienTo = duongDanMacDinh;
                    }
                    shop.docFileDuLieu(tienTo);
                    std::cout << "Da doc thanh cong: "
                              << shop.getDanhSachXe().size() << " xe, "
                              << shop.getDanhSachKH().size() << " khach hang, "
                              << shop.getDanhSachHoaDon().size() << " hoa don.\n";
                } else if (chon == 2) {
                    std::string tienTo = nhapChuoi("Tien to tep (Enter de dung '" + duongDanMacDinh + "'): ");
                    if (tienTo.empty()) {
                        tienTo = duongDanMacDinh;
                    }
                    shop.ghiFileDuLieu(tienTo);
                    std::cout << "Da ghi thanh cong vao 3 tep voi tien to: " << tienTo << '\n';
                } else {
                    std::cout << "Lua chon khong hop le.\n";
                }
            } catch (const LoiCuaHang& e) {
                std::cout << "[Loi tep] " << e.what() << '\n';
            } catch (const std::exception& e) {
                std::cout << "[Loi] " << e.what() << '\n';
            }
        }
    }

public:
    explicit Main(const std::string& tenCuaHang = " f4 bai anh ton")
        : shop(tenCuaHang) {}

    void hienThiMenu() const {
        std::cout << "\n========================================\n"
                  << "  HE THONG QUAN LY: " << shop.getTenCuaHang() << "\n"
                  << "========================================\n"
                  << "1. Quan ly xe\n"
                  << "2. Quan ly kho\n"
                  << "3. Quan ly khach hang\n"
                  << "4. Ban xe & Hoa don\n"
                  << "5. Thong ke & Bao cao\n"
                  << "6. Doc / Ghi tep du lieu\n"
                  << "0. Thoat\n";
    }

    void chay() {
        try {
            shop.docFileDuLieu(duongDanMacDinh);
            std::cout << "Da tu dong nap du lieu tu '" << duongDanMacDinh << "': "
                      << shop.getDanhSachXe().size() << " xe, "
                      << shop.getDanhSachKH().size() << " khach hang, "
                      << shop.getDanhSachHoaDon().size() << " hoa don.\n";
        } catch (const LoiCuaHang& e) {
            std::cout << "[Thong bao] Chua nap duoc du lieu mau (" << e.what() << ").\n";
        }

        try {
            while (true) {
                hienThiMenu();
                int chon = nhapSoNguyen("Nhap lua chon: ");
                switch (chon) {
                    case 1: menuQuanLyXe(); break;
                    case 2: menuQuanLyKho(); break;
                    case 3: menuQuanLyKhachHang(); break;
                    case 4: menuBanXeVaHoaDon(); break;
                    case 5: menuThongKe(); break;
                    case 6: menuTepDuLieu(); break;
                    case 0:
                        std::cout << "Tam biet!\n";
                        return;
                    default:
                        std::cout << "Lua chon khong hop le.\n";
                }
            }
        } catch (const ThoatEOF&) {
            std::cout << "\nDa ket thuc phien lam viec.\n";
        }
    }
};

int main() {
    Main app(" f4 bai anh ton");
    app.chay();
    return 0;
}
