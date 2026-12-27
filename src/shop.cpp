#include "Shop.h"
#include "FileManager.h"
#include "LoiCuaHang.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>
#include <utility>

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

} 
Shop::Shop(const std::string& tenCuaHang)
    : tenCuaHang(tenCuaHang) {
    if (tenCuaHang.empty() || chiChuaKhoangTrang(tenCuaHang)) {
        throw LoiCuaHang("Ten cua hang khong duoc de trong.");
    }
}

std::string Shop::getTenCuaHang() const {
    return tenCuaHang;
}

const std::vector<std::unique_ptr<Vehicle>>& Shop::getDanhSachXe() const {
    return danhSachXe;
}

const std::vector<Customer>& Shop::getDanhSachKH() const {
    return danhSachKH;
}

const std::vector<Bill>& Shop::getDanhSachHoaDon() const {
    return danhSachHoaDon;
}

Vehicle* Shop::timTheoMa(const std::string& maXe) {
    for (auto& xe : danhSachXe) {
        if (xe && xe->getMaXe() == maXe) {
            return xe.get();
        }
    }
    return nullptr;
}

const Vehicle* Shop::timTheoMa(const std::string& maXe) const {
    for (const auto& xe : danhSachXe) {
        if (xe && xe->getMaXe() == maXe) {
            return xe.get();
        }
    }
    return nullptr;
}

void Shop::kiemTraDu(const std::string& maXe, int soLuong) const {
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

void Shop::themXe(std::unique_ptr<Vehicle> xe) {
    if (!xe) {
        throw LoiCuaHang("Khong the them xe rong (nullptr).");
    }
    kiemTraHopLeXe(*xe);
    if (timTheoMa(xe->getMaXe()) != nullptr) {
        throw LoiCuaHang("Ma xe da ton tai trong kho: " + xe->getMaXe());
    }
    danhSachXe.push_back(std::move(xe));
}

void Shop::suaXe(const std::string& maXeCu, std::unique_ptr<Vehicle> xeMoi) {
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

void Shop::xoaXe(const std::string& maXe) {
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

std::vector<Vehicle*> Shop::timKiemXe(const std::string& tuKhoa) const {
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

std::vector<Vehicle*> Shop::timKiemTheoLoai(const std::string& loai) const {
    std::vector<Vehicle*> ketQua;
    std::string loaiThuong = chuyenChuThuong(loai);
    for (const auto& xe : danhSachXe) {
        if (xe && chuyenChuThuong(xe->getLoaiXe()) == loaiThuong) {
            ketQua.push_back(xe.get());
        }
    }
    return ketQua;
}

void Shop::sapXepTheoGia(bool tangDan) {
    std::stable_sort(danhSachXe.begin(), danhSachXe.end(),
                     [tangDan](const std::unique_ptr<Vehicle>& a,
                               const std::unique_ptr<Vehicle>& b) {
                         if (tangDan) {
                             return a->getGiaBan() < b->getGiaBan();
                         }
                         return a->getGiaBan() > b->getGiaBan();
                     });
}

void Shop::sapXepTheoLoai() {
    std::stable_sort(danhSachXe.begin(), danhSachXe.end(),
                     [](const std::unique_ptr<Vehicle>& a,
                        const std::unique_ptr<Vehicle>& b) {
                         if (a->getLoaiXe() != b->getLoaiXe()) {
                             return a->getLoaiXe() < b->getLoaiXe();
                         }
                         return a->getMaXe() < b->getMaXe();
                     });
}

Bill Shop::banXe(const std::string& maKH,
                 const std::map<std::string, int>& gioHang,
                 double phanTramGiam) {
    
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

std::map<std::string, int> Shop::thongKeSoLuongBanTheoLoai() const {
    std::map<std::string, int> ketQua;
    for (const Bill& hd : danhSachHoaDon) {
        for (const BillItem& dong : hd.getDanhSachDong()) {
            ketQua[dong.getXe().getLoaiXe()] += dong.getSoLuong();
        }
    }
    return ketQua;
}

std::map<std::string, double> Shop::thongKeDoanhThuTheoThang() const {
    std::map<std::string, double> ketQua;
    for (const Bill& hd : danhSachHoaDon) {
        ketQua[trichThang(hd.getNgayLap())] += hd.tinhTongTien();
    }
    return ketQua;
}

std::vector<Vehicle*> Shop::top10XeGiaCaoNhat() const {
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

void Shop::docFileDuLieu(const std::string& tenFile) {
    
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

void Shop::ghiFileDuLieu(const std::string& tenFile) const {
    FileManager::ghiDanhSachXe(tenFile + "_xe.txt", danhSachXe);
    FileManager::ghiKhachHang(tenFile + "_khachhang.txt", danhSachKH);
    FileManager::ghiHoaDon(tenFile + "_hoadon.txt", danhSachHoaDon);
}

void Shop::hienThiTonKho() const {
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

int Shop::kiemTraTonKho(const std::string& maXe) const {
    const Vehicle* xe = timTheoMa(maXe);
    if (!xe) {
        return -1;
    }
    return xe->getSoLuongTon();
}

bool Shop::nhapThemSoLuong(const std::string& maXe, int soLuong) {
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

bool Shop::capNhatSoLuongTon(const std::string& maXe, int soLuongMoi) {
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

bool Shop::themKhachHang(const Customer& kh) {
    for (const Customer& hienCo : danhSachKH) {
        if (hienCo.getMaKH() == kh.getMaKH() ||
            hienCo.getSoDienThoai() == kh.getSoDienThoai()) {
            return false;
        }
    }
    danhSachKH.push_back(kh);
    return true;
}

bool Shop::suaKhachHang(const std::string& maKH, const Customer& khMoi) {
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

bool Shop::xoaKhachHang(const std::string& maKH) {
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

Customer* Shop::timKhachHang(const std::string& maKH) {
    for (Customer& kh : danhSachKH) {
        if (kh.getMaKH() == maKH) {
            return &kh;
        }
    }
    return nullptr;
}

const Customer* Shop::timKhachHang(const std::string& maKH) const {
    for (const Customer& kh : danhSachKH) {
        if (kh.getMaKH() == maKH) {
            return &kh;
        }
    }
    return nullptr;
}

void Shop::hienThiDanhSachKhachHang() const {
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

void Shop::xemLichSuMuaHang(const std::string& maKH) const {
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

std::vector<Bill*> Shop::timHoaDonTheoKhach(const std::string& maKH) {
    std::vector<Bill*> ketQua;
    for (Bill& hd : danhSachHoaDon) {
        if (hd.getMaKH() == maKH) {
            ketQua.push_back(&hd);
        }
    }
    return ketQua;
}

std::vector<const Bill*> Shop::timHoaDonTheoKhach(const std::string& maKH) const {
    std::vector<const Bill*> ketQua;
    for (const Bill& hd : danhSachHoaDon) {
        if (hd.getMaKH() == maKH) {
            ketQua.push_back(&hd);
        }
    }
    return ketQua;
}

bool Shop::huyHoaDon(const std::string& maHD) {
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

void Shop::xemChiTietHoaDon(const std::string& maHD) const {
    for (const Bill& hd : danhSachHoaDon) {
        if (hd.getMaHoaDon() == maHD) {
            hd.inHoaDon();
            return;
        }
    }
    std::cout << "Khong tim thay hoa don co ma: " << maHD << '\n';
}
