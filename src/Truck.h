#ifndef TRUCK_H
#define TRUCK_H

#include "Vehicle.h"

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
          int soBanhXe);

    double getTaiTrong() const;
    int getSoBanhXe() const;

    void hienThiThongTin() const override;
    double tinhPhiBaoTri() const override;
    std::string getLoaiXe() const override;
    std::unique_ptr<Vehicle> clone() const override;
    std::vector<std::string> layTruong() const override;
};

#endif 
