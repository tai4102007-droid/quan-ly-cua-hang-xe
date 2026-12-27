#ifndef CAR_H
#define CAR_H

#include "Vehicle.h"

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
        const std::string& kieuHopSo);

    int getSoChoNgoi() const;
    std::string getKieuHopSo() const;

    void hienThiThongTin() const override;
    double tinhPhiBaoTri() const override;
    std::string getLoaiXe() const override;
    std::unique_ptr<Vehicle> clone() const override;
    std::vector<std::string> layTruong() const override;
};

#endif 
