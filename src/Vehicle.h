#ifndef VEHICLE_H
#define VEHICLE_H

#include <memory>
#include <ostream>
#include <string>
#include <vector>

class Vehicle {
protected:
    std::string maXe;
    std::string tenXe;
    std::string hangSanXuat;
    int namSanXuat;
    std::string mauSac;
    double giaBan;
    int soLuongTon;
    std::string loaiNhienLieu;
    double congSuat;   
    double trongLuong; 

    static std::string dinhDangSoThuc(double giaTri);

public:
    Vehicle(const std::string& maXe,
            const std::string& tenXe,
            const std::string& hangSanXuat,
            int namSanXuat,
            const std::string& mauSac,
            double giaBan,
            int soLuongTon,
            const std::string& loaiNhienLieu,
            double congSuat,
            double trongLuong);

    virtual ~Vehicle() = default;

    std::string getMaXe() const;
    std::string getTenXe() const;
    std::string getMauSac() const;
    double getGiaBan() const;
    int getSoLuongTon() const;

    
    std::string getHangSanXuat() const;
    int getNamSanXuat() const;
    std::string getLoaiNhienLieu() const;
    double getCongSuat() const;
    double getTrongLuong() const;

    
    void setSoLuongTon(int soLuong);

    
    virtual std::string getLoaiXe() const = 0;
    virtual std::unique_ptr<Vehicle> clone() const = 0;

    
    virtual void hienThiThongTin() const;
    virtual double tinhPhiBaoTri() const;
    virtual std::vector<std::string> layTruong() const;

    
    bool operator==(const Vehicle& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Vehicle& v);
};

#endif 
