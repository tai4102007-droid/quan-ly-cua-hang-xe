#include "FileManager.h"
#include "LoiCuaHang.h"
#include "VehicleFactory.h"

#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace {

void xoaCRCuoi(std::string& dong) {
    if (!dong.empty() && dong.back() == '\r') {
        dong.pop_back();
    }
}

bool chiChuaKhoangTrang(const std::string& s) {
    for (char c : s) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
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

} // namespace

void FileManager::ghiDanhSachXe(const std::string& tenFile,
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

std::vector<std::unique_ptr<Vehicle>> FileManager::docDanhSachXe(const std::string& tenFile) {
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

void FileManager::ghiKhachHang(const std::string& tenFile,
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

std::vector<Customer> FileManager::docKhachHang(const std::string& tenFile) {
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

void FileManager::ghiHoaDon(const std::string& tenFile,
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

std::vector<Bill> FileManager::docHoaDon(const std::string& tenFile) {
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
