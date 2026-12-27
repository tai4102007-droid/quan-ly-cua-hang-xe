#ifndef SHOP_H
#define SHOP_H

#include "Bill.h"
#include "Customer.h"
#include "Vehicle.h"

#include <map>
#include <memory>
#include <string>
#include <vector>

class Shop {
private:
    std::string tenCuaHang;
    std::vector<std::unique_ptr<Vehicle>> danhSachXe;
    std::vector<Customer> danhSachKH;
    std::vector<Bill> danhSachHoaDon;
    int soThuTuHoaDon = 0;

    Vehicle* timTheoMa(const std::string& maXe);
    const Vehicle* timTheoMa(const std::string& maXe) const;
    void kiemTraDu(const std::string& maXe, int soLuong) const;

public:
    explicit Shop(const std::string& tenCuaHang = "Cua Hang Ban Xe");

    std::string getTenCuaHang() const;
    const std::vector<std::unique_ptr<Vehicle>>& getDanhSachXe() const;
    const std::vector<Customer>& getDanhSachKH() const;
    const std::vector<Bill>& getDanhSachHoaDon() const;

   
    void themXe(std::unique_ptr<Vehicle> xe);
    void suaXe(const std::string& maXeCu, std::unique_ptr<Vehicle> xeMoi);
    void xoaXe(const std::string& maXe);
    std::vector<Vehicle*> timKiemXe(const std::string& tuKhoa) const;
    std::vector<Vehicle*> timKiemTheoLoai(const std::string& loai) const;
    void sapXepTheoGia(bool tangDan = true);
    void sapXepTheoLoai();
    Bill banXe(const std::string& maKH,
               const std::map<std::string, int>& gioHang,
               double phanTramGiam = 0.0);
    std::map<std::string, int> thongKeSoLuongBanTheoLoai() const;
    std::map<std::string, double> thongKeDoanhThuTheoThang() const;
    std::vector<Vehicle*> top10XeGiaCaoNhat() const;
    void docFileDuLieu(const std::string& tenFile);
    void ghiFileDuLieu(const std::string& tenFile) const;

    
    void hienThiTonKho() const;
    int kiemTraTonKho(const std::string& maXe) const;
    bool nhapThemSoLuong(const std::string& maXe, int soLuong);
    bool capNhatSoLuongTon(const std::string& maXe, int soLuongMoi);

    
    bool themKhachHang(const Customer& kh);
    bool suaKhachHang(const std::string& maKH, const Customer& khMoi);
    bool xoaKhachHang(const std::string& maKH);
    Customer* timKhachHang(const std::string& maKH);
    const Customer* timKhachHang(const std::string& maKH) const;
    void hienThiDanhSachKhachHang() const;
    void xemLichSuMuaHang(const std::string& maKH) const;

    
    std::vector<Bill*> timHoaDonTheoKhach(const std::string& maKH);
    std::vector<const Bill*> timHoaDonTheoKhach(const std::string& maKH) const;
    bool huyHoaDon(const std::string& maHD);
    void xemChiTietHoaDon(const std::string& maHD) const;
};

#endif 
