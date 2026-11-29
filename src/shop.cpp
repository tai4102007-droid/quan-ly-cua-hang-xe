#include "shop.h"
#include "filemanager.h"
#include<iostream>
#include<ctime>
#include<fstream>
#include<iomanip>
#include<sstream>
using namespace std;
string doichuthuong(string s){
    int n=s.size();
    for( int i=0;i<n;i++){
        if(s[i]>='A' && s[i]<='Z'){
            s[i]=s[i]+32;
        }
    }
    return s;
}
bool chuachuoi(const string &s,const string &tk){
    int n=s.size();
    int m=tk.size();
    for(int i=0;i+m<=n;i++){
        int j=0;
        while(j<m && s[i+j]==tk[j]){
            j++;
        }
        if(j==m){
            return true;
        }
    }return false;
}
bool ladongtrong(const string &dong){
    int n=dong.size();
    for(int i=0;i<n;i++){
        if(dong[i]!=' ' && dong[i]!='\t'){
            return false;
        }
    }
    return true;
}
int timvitrixe(const vector<vehicle*>&ds,const string &maxe ){
    int n=ds.size();
    for(int i=0;i<n;i++){
        if(ds[i]->getmaxe()==maxe){
            return i;
        }
    }
    return -1;
}
void sapxepgia(vector<vehicle*>&ds,bool tangdan){
    int n=ds.size();
    for (int i=0;i<n-1;i++){
        for(int j=0;j<n-i-1;j++){
            bool saithutu=tangdan ? (*ds[j]>*ds[j+1]) : (*ds[j]<*ds[j+1]);
            if(saithutu){
                vehicle*tam=ds[i];
                ds[j]=ds[j+1];
                ds[j+1]=tam;
            }
        }
    }
}
void congdonloai(vector<thongkeloai>&ds,const string &loai,int them){
    int n=ds.size();
    for(int i=0;i<n;i++){
        if(ds[i].loai==loai){
            ds[i].soluong+=them;
            return;
        }
    }
    thongkethang moi;
    moi.thang=thang;
    moi.doanhthu=them;
    ds.push_back(moi);
}
void sapxepthongkethang(vector<thongkethag>&ds){
    int n=ds.size();
    for(int i=0;i<n-1;++i){
        for(int j=0;j<n-1-i;++j){
            thongkethang tam=ds[j];
            ds[j]=ds[j+1];
            ds[j+1]=tam;
        }
    }
}
bill taohoadonrong(){
    return bill("", "");
}
string taomahoadon(int sothutu){
    ostringstream oss;
    oss << "HD" <<setfill('0') << setw(4) << sothutu;
    return oss.str();
}
string layngayhientai(){
    time_t baygio=time(nullptr);
    tm* tg=localtime(&baygio);
    if(tg==nullptr){
        return "1970-01-01";
    }
    char buf[16];
    strftime(buf,sizeof(buf),"%y-%m-%d",tg);
    return buf;
}
vector<string>tachchuoishop(const string& dong,char dau){
    vector<string>ketqua;
    istringstream iss(dong);
    string truong;
    while(getline(iss,truong,dau)){
        ketqua.push_back(truong);
    }
    if(!dong.empty()&& dong[dong.size()-1]==dau){
        ketqua.pushback("");
    }
    return ketqua;
}
bool tontaifile(const string& duongdan){
    ifstream in(duongdan);
    return in.good();
}
//ghi thong tin khachhang
void ghikhachhang(const string& duongdan,const vector<customer>& ds){
    ofstream out (duongdan);
    if(!out){
        cerr<<"khong mo duoc file de ghi:"<<duongdan<<"\n";
        return;
    }
    int n=ds.size();
    for (int i=0;i<n;++i){
        out<<ds[i].getmakh()<<'|'<<ds[i].gethoten()<<'|' << ds[i].getsodienthoai()<<'|'<< ds[i].getdiachi()<<'\n';
    }
}
vector<customer>dockhachhang(const string& duongdan){
    vector<customer>ketqua;
    ifstream in(duongdan);
    string dong;
    int sodong=0;
    while(getline(in,dong)){
        ++sodong;
        if(ladongtrong(dong))||dong[0]=='#'){
            continue;
        }
        vector<string>cot=tachchuoishop(dong,'|');
        if(cot.size()!=4){
            cerr << "canh bao:"<<duongdan<<"dong"<<sodong<<"sai dinh dang,bo qua.\n";
            continue;
        }
        ketqua.push_back(customer(cot[0],cot[1],cot[2],cot[3]));
    }
    return ketqua;
}
shop::shop(const string& ten):tencuahang(ten){}
shop::~shop(){
    int n =danhsachxe.size();
    for(int i=0;i<n;++i){
        delete danhsachxe[i];
    }
}
const string& shop::gettencuahang()const {return tencuahang;}
const vector<vehicle*>& shop::getdanhsachxe() const {return danhsachxe;}
const vector<customer>& shop::getdanhsachkh()const {return danhsachkh;}
const vector<bill>& shop::getdanhsachhoadon()const {return danhsachhoadon;}
bool shopp::themxe(vehicle* xe){
    if(xe=nullptr){
        return false;
    }
    if(timvitrixe(danhsachxe,xe->getmaxe())!=-1){
        return false;
    }
    danhsachxe.push_back(xe);
    return true;
}
bool shop::suaxe(const string& maxe,vehicle* xemoi){
    if(xemoi==nullptr){
        return false;
    }
    int vitri=timvitrixe(danhsachxe,maxe);
    if(vitri==-1){
        return false;
    }
    if(danhsachxe[vitri]==xemoi){
        return true;
    }
    int vitritrung=timvitrixe(danhsachxe,xemoi->getmaxe());
    if(vitritrung!=-1&&vitritrung!=vitri){
        return false;
    }
    delete dachsachxe[vitri]=xemoi;
    return true;
}
bool shop::xoaxe(const string& maxe){
    int vitri=timvitrixe(danhsachxe,maxe);
    if(vitri==-1){
        return false;
    }
    delete danhsachxe[vitri];
    int n=danhsachxe.size();
    for(int i=vitri;i<n-1;++i){
        danhsachxe[i]=danhsachxe[i+1];
        danhsachxe.pop_back();
        return true;
    }
}
vector<vehicle*>shop::timkiemtheoloai(const string& loai)const{
    vector<vehicle*>ketqua;
    int n=danhsachxe.size();
    for(int i=0;i<n++i){
        if(danhsachxe[i]->getloaixe()==loai){
            ketqua.pushback(danhsachxe[i]);
        }
    }
    return ketqua;
}
void shopp::sapxeptheogia(bool tangdan){
    sapxepgia(danhsachxe,tangdan);
}
void shop::sapxeptheoloai(){
    int n=danhsachxe.size();
    for(int i=0;i<n-1;++i){
        for(int j=0;j<n-1-i;++j){
            vehicle* a=danhsachxe[j];
            vehicle* b=danhsachxe[j+1];
            bool saithutu;
            if(a->getloaixe()!=b->getloaixe()){
                saithutu=a->getloaixe() > b->getloaixe();
            }else{
                saithutu=(*a>*b);
            }
            if(saithutu){
                danhsachxe[j]=b;
                danhsachxe[j+1]=a;
            }
        }
    }
}
bill shop::banxe(const string& maxe,const customer& kh ,int soluong){
    int vitri=timvitrixe(danhsachxe,maxe);
    if(vitri==-1){
        return taohoadonrong();
    }
    vehicle* xe=danhsachxe[vitri];
    if (soLuong <= 0 || soLuong > xe->getSoLuongTon()) {
        return taoHoaDonRong();
    }

    // Buoc 2: khach moi thi them vao danh sach (so bang Customer::operator==, tuc cung maKH).
    bool daCoKhach = false;
    int soKhach = danhSachKH.size();
    for (int i = 0; i < soKhach; ++i) {
        if (danhSachKH[i] == kh) {
            daCoKhach = true;
            break;
        }
    }
    if (!daCoKhach) {
        danhSachKH.push_back(kh);
    }

    // Buoc 3: lap hoa don. Moi lan themXe, Bill tu tao BAN SAO xe (hoa don khong dung chung con tro voi kho).
    Bill hoaDon(taoMaHoaDon(danhSachHoaDon.size() + 1), layNgayHienTai());
    for (int i = 0; i < soLuong; ++i) {
        hoaDon.themXe(xe);
    }
    hoaDon.tinhTongTien();

    // Buoc 4: tru ton kho, luu hoa don, tra ve ban sao cho Main in.
    xe->setSoLuongTon(xe->getSoLuongTon() - soLuong);
    danhSachHoaDon.push_back(hoaDon);
    return hoaDon;
}

// =====================================================================
// THONG KE
// =====================================================================

vector<ThongKeLoai> Shop::thongKeSoLuongBanTheoLoai() const {
    vector<ThongKeLoai> ketQua;
    int soHoaDon = danhSachHoaDon.size();
    for (int i = 0; i < soHoaDon; ++i) {              // duyet tung hoa don
        const vector<Vehicle*>& dsXe = danhSachHoaDon[i].getDanhSachXe();
        int soXe = dsXe.size();
        for (int j = 0; j < soXe; ++j) {              // duyet tung xe trong hoa don do
            congDonLoai(ketQua, dsXe[j]->getLoaiXe(), 1);  // moi xe ban ra cong them 1 cho loai cua no
        }
    }
    sapXepThongKeLoai(ketQua);
    return ketQua;
}

vector<ThongKeThang> Shop::thongKeDoanhThuTheoThang() const {
    vector<ThongKeThang> ketQua;
    int soHoaDon = danhSachHoaDon.size();
    for (int i = 0; i < soHoaDon; ++i) {
        const Bill& hd = danhSachHoaDon[i];
        const string& ngay = hd.getNgayLap();  // "2026-11-02"
        if (ngay.size() < 7) {                       // ngay hong thi bo qua, khong lam sap chuong trinh
            continue;
        }
        // Lay 7 ky tu dau cua ngay: "2026-11-02" -> "2026-11".
        string thang = "";
        for (int j = 0; j < 7; ++j) {
            thang += ngay[j];
        }
        congDonThang(ketQua, thang, hd.getTongTien());
    }
    sapXepThongKeThang(ketQua);
    return ketQua;
}

vector<Vehicle*> Shop::top10XeGiaCaoNhat() const {
    vector<Vehicle*> banSao = danhSachXe;  // sao chep CON TRO, khong dong vao thu tu trong Shop
    sapXepGia(banSao, false);                   // dat -> re

    vector<Vehicle*> ketQua;
    int n = banSao.size();
    for (int i = 0; i < n && i < 10; ++i) {
        ketQua.push_back(banSao[i]);
    }
    return ketQua;
}

// =====================================================================
// DOC / GHI FILE
// =====================================================================

void Shop::ghiFileDuLieu(const string& tenFile) const {
    FileManager::ghiDanhSachXe(tenFile + "_xe.txt", danhSachXe);
    ghiKhachHang(tenFile + "_khachhang.txt", danhSachKH);
    FileManager::ghiHoaDon(tenFile + "_hoadon.txt", danhSachHoaDon);
}

void Shop::docFileDuLieu(const string& tenFile) {
    // Buoc 1: don sach du lieu cu (nho delete xe truoc khi clear, neu khong se ro bo nho).
    int soXeCu = danhSachXe.size();
    for (int i = 0; i < soXeCu; ++i) {
        delete danhSachXe[i];
    }
    danhSachXe.clear();
    danhSachKH.clear();
    danhSachHoaDon.clear();

    const string fileXe = tenFile + "_xe.txt";
    const string fileKhach = tenFile + "_khachhang.txt";
    const string fileHoaDon = tenFile + "_hoadon.txt";

    // Buoc 2: xe. FileManager tra ve vector<Vehicle*> do no new -> ta phai nhan hoac delete tung con.
    if (tonTaiFile(fileXe)) {
        vector<Vehicle*> xeDoc = FileManager::docDanhSachXe(fileXe);
        int soXeDoc = xeDoc.size();
        for (int i = 0; i < soXeDoc; ++i) {
            Vehicle* xe = xeDoc[i];
            if (!themXe(xe)) {  // trung ma trong file: bo xe nay va giai phong no
                cerr << "Canh bao: bo qua xe trung ma trong " << fileXe << "\n";
                delete xe;
            }
        }
    } else {
        cout << "Chua co file " << fileXe << ", bo qua.\n";
    }

    // Buoc 3: khach hang.
    if (tonTaiFile(fileKhach)) {
        danhSachKH = docKhachHang(fileKhach);
    } else {
        cout << "Chua co file " << fileKhach << ", bo qua.\n";
    }

    // Buoc 4: hoa don.
    if (tonTaiFile(fileHoaDon)) {
        danhSachHoaDon = FileManager::docHoaDon(fileHoaDon);
    } else {
        cout << "Chua co file " << fileHoaDon << ", bo qua.\n";
    }
}
