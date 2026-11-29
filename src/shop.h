#pragma once
#include<string>
#include<vector>
#include<bill.h>
#include<customer.h>
#include<vehicle.h>
struct thongkeloai{
    std::string loai;
    int soluong;
}
struct thongkethang{
    std::string thang;
    double doanhthu;
}
class shop{
    std::string tencuahang;
    std::vector<bill>danhsachhoadon;
    std::vector<customer>danhsachkh;
    std::vector<vehicle*>danhsachxe;
}
public:
    explicit shop(const std::string& tencuahang = "Cua hang xe");
    ~shop();
    shop(const shop&) = delete;
    shop& operator=(const shop&) = delete;
    const std::string<vehicle*>&getdanhsachxe()const;
    const std::vector<customer>&getdanhsachkh()const;
    const std::vector<bill>&getdanhsachhoadon()const;
    bool themxe(vehicle* xe);
    bool suaxe(const std::string& maxe, vehicle* xemoi);
    bool xoaxe(const std::string& maxe);
    std::vector<vehicle*>timkiemxe(const std::string& tukhoa)const;
    std::vector<vehicle*>timkiemtheoloai(const std::string& loai)const;
    void sapxeptheogia(bool tangdan);
    void sapxeptheoloai();
    bill banxe(const std::string& maxe,const customer& kh,int soluong);
    std::vector<thongkeloai>thongkesoluongbantheoloai()const;
    std::vector<thongkethang>thongkedoanhthutheothang()const;
    std::vector<vehicle*>top10xegiacaonhat()const;
    void docfiledulieu(const std::string& tenfile);
    void ghifiledulieu(const std::string& tenfile)const;
};
