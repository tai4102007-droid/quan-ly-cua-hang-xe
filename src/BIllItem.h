#ifndef BILL_ITEM_H
#define BILL_ITEM_H

#include "Vehicle.h"

#include <memory>

class BillItem {
private:
    std::unique_ptr<Vehicle> xe; 
    int soLuong;

public:
    BillItem(const Vehicle& xe, int soLuong);
    BillItem(const BillItem& other);
    BillItem& operator=(const BillItem& other);
    BillItem(BillItem&& other) noexcept = default;
    BillItem& operator=(BillItem&& other) noexcept = default;
    ~BillItem() = default;

    const Vehicle& getXe() const;
    int getSoLuong() const;
    void tangSoLuong(int them);
    double tinhThanhTien() const;
};

#endif 
