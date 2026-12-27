#include "LoiCuaHang.h"

LoiCuaHang::LoiCuaHang(const std::string& thongBao)
    : thongBao(thongBao) {}

const char* LoiCuaHang::what() const noexcept {
    return thongBao.c_str();
}

const std::string& LoiCuaHang::getThongBao() const noexcept {
    return thongBao;
}
