#include "Customer.h"
#include "LoiCuaHang.h"
#include "Shop.h"
#include "VehicleFactory.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct ThoatEOF {};

std::string dinhDangTien(double giaTri) {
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

std::string nhapChuoi(const std::string& nhac) {
    std::cout << nhac;
    std::string dong;
    if (!std::getline(std::cin, dong)) {
        throw ThoatEOF{};
    }
    if (!dong.empty() && dong.back() == '\r') {
        dong.pop_back();
    }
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
    if (loai == "Car" || loai == "car" || loai == "CAR") {
        truong1 = std::to_string(nhapSoNguyen("So cho ngoi: "));
        truong2 = nhapChuoi("Kieu hop so: ");
    } else if (loai == "Motorbike" || loai == "motorbike" || loai == "MOTORBIKE") {
        truong1 = std::to_string(nhapSoNguyen("Phan khoi (cc): "));
        truong2 = nhapChuoi("Loai xe may: ");
    } else if (loai == "Truck" || loai == "truck" || loai == "TRUCK") {
        truong1 = dinhDangTien(nhapSoThuc("Tai trong (tan): "));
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
        dinhDangTien(giaBan),
        std::to_string(soLuongTon),
        loaiNhienLieu,
        dinhDangTien(congSuat),
        dinhDangTien(trongLuong),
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

} // namespace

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
                                std::cout << thang << ": " << dinhDangTien(doanhThu) << " VND\n";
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
