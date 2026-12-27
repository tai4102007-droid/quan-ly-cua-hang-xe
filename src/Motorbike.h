#ifndef MOTORBIKE_H
#define MOTORBIKE_H

#include "Vehicle.h"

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
              const std::string& loaiXeMay);

    int getPhanKhoi() const;
    std::string getLoaiXeMay() const;

    void hienThiThongTin() const override;
    double tinhPhiBaoTri() const override;
    std::string getLoaiXe() const override;
    std::unique_ptr<Vehicle> clone() const override;
    std::vector<std::string> layTruong() const override;
};

#endif 
