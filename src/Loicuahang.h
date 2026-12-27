#ifndef LOI_CUA_HANG_H
#define LOI_CUA_HANG_H

#include <exception>
#include <string>

class LoiCuaHang : public std::exception {
private:
    std::string thongBao;

public:
    explicit LoiCuaHang(const std::string& thongBao);

    const char* what() const noexcept override;
    const std::string& getThongBao() const noexcept;
};

#endif 
