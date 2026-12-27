#include "BillItem.h"
#include "LoiCuaHang.h"

#include <utility>

BillItem::BillItem(const Vehicle& xe, int soLuong)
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

BillItem::BillItem(const BillItem& other)
    : xe(other.xe ? other.xe->clone() : nullptr),
      soLuong(other.soLuong) {}

BillItem& BillItem::operator=(const BillItem& other) {
    if (this != &other) {
        std::unique_ptr<Vehicle> banSao = other.xe ? other.xe->clone() : nullptr;
        xe = std::move(banSao);
        soLuong = other.soLuong;
    }
    return *this;
}

const Vehicle& BillItem::getXe() const {
    if (!xe) {
        throw LoiCuaHang("Dong hoa don khong con du lieu xe.");
    }
    return *xe;
}

int BillItem::getSoLuong() const {
    return soLuong;
}

void BillItem::tangSoLuong(int them) {
    if (them <= 0) {
        throw LoiCuaHang("So luong tang them phai lon hon 0.");
    }
    soLuong += them;
}

double BillItem::tinhThanhTien() const {
    if (!xe) {
        throw LoiCuaHang("Dong hoa don khong con du lieu xe.");
    }
    return xe->getGiaBan() * soLuong;
}
