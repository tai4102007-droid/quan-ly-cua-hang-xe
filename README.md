BÁO CÁO BÀI TẬP LỚN: HỆ THỐNG QUẢN LÝ CỬA HÀNG BÁN XE (C++17)
1. Giới thiệu đề tài & mục tiêu

Hệ thống Quản lý Cửa hàng Bán xe (Auto Showroom VN) là ứng dụng console viết bằng C++17 theo mô hình lập trình hướng đối tượng (OOP), cho phép cửa hàng quản lý tập trung danh mục xe (Car, Motorbike, Truck), tồn kho, khách hàng, bán xe nhiều dòng, hủy hóa đơn hoàn kho, thống kê kinh doanh và lưu trữ dữ liệu ra tệp văn bản.

Mục tiêu chính
Thiết kế rõ ràng 12 lớp theo sơ đồ UML bản sửa, tuân thủ tính đóng gói, kế thừa, đa hình và tách biệt trách nhiệm (SRP).
Áp dụng các kỹ thuật C++ hiện đại: std::unique_ptr, quy tắc năm hàm (Rule of Five), mẫu thiết kế Factory và Prototype (clone()), nạp chồng toán tử và xử lý ngoại lệ riêng (LoiCuaHang).
Đảm bảo tính toàn vẹn và nguyên tử (All or Nothing) cho các nghiệp vụ thực tế như bán xe nhiều dòng, hủy hóa đơn hoàn kho và nạp tệp dữ liệu.
Xác minh bằng 7 bộ kiểm thử đơn vị (unit test) và kiểm thử chạy thực tế (smoke test), biên dịch sạch với -std=c++17 -Wall -Wextra -Werror.
2. Cấu trúc thư mục & tổng quan 12 lớp
text
quan-ly-cua-hang-xe/
├── .vscode/
│   └── c_cpp_properties.json     # Cấu hình IntelliSense C++17 (include/)
├── data/
│   ├── cuahang_xe.txt            # Dữ liệu mẫu: 15 xe
│   ├── cuahang_khachhang.txt     # Dữ liệu mẫu: 6 khách hàng
│   └── cuahang_hoadon.txt        # Dữ liệu mẫu: 6 hóa đơn (10 dòng ITEM)
├── docs/
│   └── uml_class_diagram.jpg     # Sơ đồ lớp UML (bản sửa chính thức)
├── include/                      # 11 tệp header (.h)
│   ├── Vehicle.h, Car.h, Motorbike.h, Truck.h
│   ├── VehicleFactory.h, LoiCuaHang.h
│   ├── Customer.h, BillItem.h, Bill.h
│   └── FileManager.h, Shop.h
├── src/                          # 12 tệp cài đặt (.cpp), gồm main.cpp
│   ├── Vehicle.cpp, Car.cpp, Motorbike.cpp, Truck.cpp
│   ├── VehicleFactory.cpp, LoiCuaHang.cpp
│   ├── Customer.cpp, BillItem.cpp, Bill.cpp
│   └── FileManager.cpp, Shop.cpp, main.cpp
├── tests/                        # 7 bộ kiểm thử đơn vị
│   ├── test_vehicles.cpp
│   ├── test_customer.cpp
│   ├── test_bill_item.cpp
│   ├── test_bill.cpp
│   ├── test_vehicle_factory.cpp
│   ├── test_file_manager.cpp
│   └── test_shop.cpp
├── CMakeLists.txt
└── BAO_CAO.md
Bảng tổng hợp 12 lớp
STT	Lớp	Nhóm	Vai trò chính
1	Vehicle	Phương tiện	Lớp cơ sở trừu tượng chứa 10 thuộc tính chung và giao diện đa hình (getLoaiXe, clone, tinhPhiBaoTri, hienThiThongTin, layTruong).
2	Car	Phương tiện	Lớp ô tô, bổ sung soChoNgoi và kieuHopSo.
3	Motorbike	Phương tiện	Lớp xe máy, bổ sung phanKhoi và loaiXeMay.
4	Truck	Phương tiện	Lớp xe tải, bổ sung taiTrong và soBanhXe.
5	VehicleFactory	Khởi tạo	Factory tĩnh tao(loai, truong) kiểm tra dữ liệu nghiêm ngặt và khởi tạo đúng lớp con Car/Motorbike/Truck.
6	LoiCuaHang	Ngoại lệ	Lớp ngoại lệ riêng kế thừa std::exception, mang thông báo lỗi nghiệp vụ thống nhất toàn ứng dụng.
7	Customer	Nghiệp vụ	Lưu và kiểm tra tính hợp lệ của thông tin khách hàng (maKH, hoTen, soDienThoai, diaChi).
8	BillItem	Nghiệp vụ	Một dòng hóa đơn giữ bản sao sâu của Vehicle lúc bán (đặt soLuongTon = 0) cùng soLuong mua.
9	Bill	Nghiệp vụ	Hóa đơn gồm bản sao Customer, ngayLap, giamGia (%) và danh sách BillItem; không lưu tongTien mà luôn tính động.
10	FileManager	Lưu trữ	Cung cấp 6 hàm tĩnh đọc/ghi 3 tệp dữ liệu ngăn cách bằng ký tự `
11	Shop	Trung tâm	Quản lý kho xe, khách hàng, hóa đơn, bán/hủy nguyên tử, thống kê và điều phối đọc/ghi tệp.
12	Main	Giao diện	Điều phối 6 menu console, kiểm tra nhập liệu an toàn và bắt LoiCuaHang tập trung.
3. Sơ đồ lớp UML & phân tích mối liên hệ
Sơ đồ lớp (bản sửa chính thức)

Sơ đồ lớp UML - Quản lý cửa hàng bán xe

Bản Mermaid tương đương (dễ chỉnh sửa dạng văn bản)

Ghi chú: Ràng buộc {xor} áp dụng cho Vehicle: tại một thời điểm, mỗi đối tượng Vehicle chỉ thuộc kho của Shop hoặc là bản sao thuộc một BillItem. Lớp LoiCuaHang được ném từ Shop, Bill, BillItem, Customer, VehicleFactory, FileManager và bắt tập trung tại Main (không vẽ mũi tên từ từng lớp để giữ sơ đồ gọn gàng).

Phân tích 5 nhóm mối liên hệ (sau khi rà soát & giảm độ phụ thuộc chặt)
Kế thừa (Car, Motorbike, Truck ──▷ Vehicle): chuẩn hóa thuộc tính chung, hỗ trợ đa hình thông qua std::unique_ptr<Vehicle>, dễ mở rộng thêm loại xe mới.
Hợp thành — Composition (◆──): chỉ giữ cho 3 quan hệ thật sự gắn chặt vòng đời:
Shop (1) ◆── (0..*) Bill: hóa đơn do cửa hàng phát hành và quản lý trọn vòng đời.
Bill (1) ◆── (1..*) BillItem: dòng hóa đơn không tồn tại độc lập ngoài hóa đơn.
BillItem (0..1) ◆── (1) Vehicle: giữ bản sao độc lập lúc bán qua clone().
Tập hợp — Aggregation (◇──): giảm từ Composition xuống Aggregation cho 2 thực thể độc lập:
Shop (0..1) ◇── (0..*) Vehicle: xe do VehicleFactory tạo từ bên ngoài rồi nhập vào kho.
Shop (1) ◇── (0..*) Customer: khách hàng là thực thể độc lập, đăng ký vào cửa hàng và còn xuất hiện trên Bill.
Liên kết — Association (──▶ / ──):
Main (1) ──▶ (1) Shop: giảm từ Composition xuống liên kết 1 chiều; Main chỉ điều phối giao diện, không phụ thuộc ngược từ Shop sang Main.
Bill (0..*) ── (1) Customer: một khách có nhiều hóa đơn; trong C++ Bill lưu bản sao Customer theo giá trị để tránh con trỏ treo.
Phụ thuộc — Dependency (..▶):
VehicleFactory ..▶ Vehicle: tập trung logic khởi tạo loại xe.
Shop ..▶ FileManager: Shop gọi các hàm tĩnh của FileManager để đọc/ghi tệp.
FileManager ..▶ VehicleFactory, Customer, Bill: tái tạo đúng loại xe khi đọc tệp xe/hóa đơn và tuần tự hóa Customer/Bill.
4. Kỹ thuật OOP & C++17 áp dụng
Đa hình & quản lý bộ nhớ thông minh: Shop lưu std::vector<std::unique_ptr<Vehicle>>, BillItem lưu std::unique_ptr<Vehicle>, tránh rò rỉ bộ nhớ và tự động giải phóng qua hàm hủy ảo virtual ~Vehicle() = default;.
Mẫu Prototype (clone()): BillItem sao chép sâu đối tượng xe lúc bán và đặt soLuongTon = 0 trên bản sao. Khi cửa hàng đổi giá hoặc xóa mẫu xe trong kho, hóa đơn cũ vẫn bảo toàn nguyên vẹn giá bán lịch sử.
Quy tắc năm hàm (Rule of Five) trong BillItem: cài đặt copy constructor, copy assignment (tạo bản sao tạm trước khi gán để an toàn ngoại lệ và an toàn tự gán), move constructor/assignment (noexcept = default) và destructor mặc định.
Mẫu Factory (VehicleFactory::tao): nhận tên loại xe (không phân biệt hoa/thường) và vector<string> gồm 12 trường; kiểm tra chặt số nguyên/số thực (từ chối ký tự thừa, khoảng trắng đầu, nan/inf, tràn số) và miền giá trị thực tế (1900 ≤ namSanXuat ≤ 2100, giá/công suất/trọng lượng > 0, tồn kho ≥ 0).
Định dạng số thực an toàn: dùng std::fixed kèm cắt số 0 thừa ở cuối để giá tiền và thông số không bao giờ bị in thành ký hiệu khoa học (5.92e+08).
Nạp chồng toán tử:
Vehicle::operator==: so sánh hai xe theo maXe (mỗi màu của cùng mẫu xe có một maXe riêng).
Vehicle::operator<<: in dòng tóm tắt ngắn gọn.
Customer::operator==: so sánh theo maKH.
Bill::operator+: gộp hai hóa đơn cùng khách hàng và cùng mức giảm giá (tự gộp dòng trùng mã + cùng giá, giữ nguyên hai hóa đơn gốc; khác khách hoặc khác mức giảm giá sẽ ném LoiCuaHang).
Công thức tinhPhiBaoTri() đề xuất theo từng loại xe
Lớp	Công thức
Vehicle (mặc định)	giaBan * 0.01
Car	giaBan * 0.02 + soChoNgoi * 200000
Motorbike	giaBan * 0.015 + phanKhoi * 3000
Truck	giaBan * 0.025 + taiTrong * 500000 + soBanhXe * 150000
5. Các ràng buộc nghiệp vụ thực tế trong Shop
Bán xe nguyên tử (banXe — All or Nothing):
Chặn giỏ hàng rỗng, phanTramGiam ngoài [0, 100], khách hàng chưa tồn tại, số lượng ≤ 0.
Gọi kiemTraDu() cho mọi dòng trong giỏ trước khi tạo hóa đơn và trừ kho. Nếu 1 dòng thiếu hàng, toàn bộ giao dịch bị hủy và kho không bị trừ nhầm.
Dùng bộ đếm tăng dần soThuTuHoaDon (khởi tạo từ số lớn nhất trong các mã HD<n> khi nạp tệp), tránh trùng lại mã hóa đơn cũ sau khi hủy hóa đơn.
Hủy hóa đơn nguyên tử (huyHoaDon):
Gom tổng số lượng cần hoàn theo từng maXe trong hóa đơn.
Kiểm tra tất cả maXe vẫn còn trong kho và không tràn int trước khi hoàn kho và xóa hóa đơn ngay lập tức (chống hoàn kho 2 lần).
Quản lý xe & kho:
themXe / suaXe: chặn nullptr, thông số phi thực tế, trùng maXe với xe khác.
xoaXe: chặn xóa khi xe vẫn còn tồn kho (soLuongTon > 0); chỉ cho xóa khi đã đưa về 0.
kiemTraTonKho: phân biệt rõ -1 (không có mã xe) với 0 (tạm hết hàng).
nhapThemSoLuong: từ chối số lượng ≤ 0 hoặc gây tràn int.
capNhatSoLuongTon: từ chối số âm, chấp nhận 0.
Quản lý khách hàng:
themKhachHang / suaKhachHang: chặn trùng maKH hoặc trùng soDienThoai với khách hàng khác (tránh phân mảnh lịch sử mua hàng).
xoaKhachHang: chặn xóa khách hàng đã có hóa đơn để bảo toàn đối soát.
Tìm kiếm, sắp xếp & thống kê:
timKiemXe / timKiemTheoLoai: không phân biệt chữ hoa/thường; timKiemXe tìm theo chuỗi con trên mã, tên, hãng, màu, nhiên liệu và loại xe.
top10XeGiaCaoNhat: sắp xếp trên bản sao vector<Vehicle*>, không làm xáo trộn danhSachXe gốc.
thongKeSoLuongBanTheoLoai: cộng theo dong.getSoLuong() (số chiếc thực tế).
thongKeDoanhThuTheoThang: cộng bill.tinhTongTien() (thực thu sau chiết khấu) theo khóa YYYY-MM.
Nạp tệp an toàn (docFileDuLieu):
Đọc cả 3 tệp vào biến tạm, kiểm tra trùng maXe, maKH, soDienThoai, maHoaDon. Nếu có bất kỳ lỗi nào thì ném LoiCuaHang và giữ nguyên dữ liệu hiện có trong Shop.
6. Định dạng tệp dữ liệu & bộ dữ liệu mẫu

Hệ thống sử dụng chung 1 tiền tố (mặc định data/cuahang) cho 3 tệp văn bản ngăn cách bằng |:

Tệp	Cấu trúc dòng	Số cột	Dữ liệu mẫu
data/cuahang_xe.txt	loaiXe|maXe|tenXe|hangSX|namSX|mauSac|giaBan|soLuongTon|loaiNhienLieu|congSuat|trongLuong|truongRieng1|truongRieng2	13	15 xe (6 Car, 5 Motorbike, 4 Truck)
data/cuahang_khachhang.txt	maKH|hoTen|soDienThoai|diaChi	4	6 khách hàng (KH01–KH06)
data/cuahang_hoadon.txt	BILL|maHD|ngayLap|giamGia|maKH|hoTen|sdt|diaChi|soDong kèm ITEM|soLuong|loaiXe|<12 trường>	9 / 15	6 hóa đơn (10 dòng ITEM) từ 2026-10 đến 2026-12
Các tình huống kiểm thử được cài sẵn trong bộ dữ liệu mẫu
CAR01 (Toyota Vios Trắng) & CAR02 (Toyota Vios Đen): cùng mẫu xe khác màu, khác maXe.
CAR06 (VinFast VF 9 Plus): soLuongTon = 0 (test tạm hết hàng & xóa xe).
MB05 (Vespa Sprint S 150): soLuongTon = 1 (test bán vượt tồn kho nguyên tử).
KH03: SĐT định dạng quốc tế +84987654321; KH05, KH06: chưa có hóa đơn (test lịch sử rỗng & xóa khách).
HD03 & HD05: cùng khách KH01 và cùng mức giảm giá 5% (test Bill::operator+).
HD06: chứa CAR01 ở giá lịch sử 580000000 (khác giá kho hiện tại 592000000) và mẫu xe đã ngừng bán MB99 (test từ chối nguyên tử của huyHoaDon()).
7. Hướng dẫn biên dịch, chạy & kết quả kiểm thử
Biên dịch và chạy bằng g++ (MSYS2 MinGW-w64)

Tại thư mục gốc quan-ly-cua-hang-xe:

powershell
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude src/*.cpp -o build/quan_ly_cua_hang_xe.exe
.\build\quan_ly_cua_hang_xe.exe

Hoặc dùng CMake (nếu máy có cài cmake):

powershell
cmake -S . -B build
cmake --build build
Kết quả kiểm thử (đều biên dịch sạch với -std=c++17 -Wall -Wextra -Werror)
Chương trình	Nội dung xác minh chính	Mã thoát
test_vehicles.exe	Đa hình, getter/setter (0 hợp lệ, âm ném lỗi), tinhPhiBaoTri(), clone(), layTruong(), operator==, operator<<.	0
test_customer.exe	Dữ liệu hợp lệ (09..., +84...), operator==, 14 trường hợp ném LoiCuaHang.	0
test_bill_item.exe	Bản sao sâu độc lập (soLuongTon = 0), tangSoLuong(), tinhThanhTien(), Rule of Five, tự gán, move.	0
test_bill.exe	Kiểm tra giamGia [0..100] (cả NaN), gộp dòng trùng mã + cùng giá, tinhTongTien(), operator+ hợp lệ & lỗi.	0
test_vehicle_factory.exe	Tạo 3 loại xe không phân biệt hoa/thường, round-trip layTruong() → tao(), parse số nghiêm ngặt, miền giá trị.	0
test_file_manager.exe	Đọc dữ liệu mẫu data/, round-trip ghi→đọc lại, kiểm tra HD06 giữ giá cũ + MB99, tệp thiếu/sai định dạng.	0
test_shop.exe	Toàn bộ ràng buộc nghiệp vụ Shop: bán/hủy nguyên tử, chống trùng mã HD sau khi hủy, chặn trùng SĐT, chặn xóa xe còn tồn/khách có hóa đơn, nạp tệp an toàn, thống kê, top 10.	0
quan_ly_cua_hang_xe.exe	Smoke test tự nạp data/cuahang (15 xe, 6 khách, 6 hóa đơn), thống kê số lượng (Car: 4, Motorbike: 6, Truck: 2), doanh thu (2026-10, 2026-11, 2026-12), top 10, xem HD01, thoát 0.	0
Kết quả thống kê mẫu ghi nhận từ dữ liệu data/cuahang
Số lượng bán theo loại: Car: 4 chiếc, Motorbike: 6 chiếc, Truck: 2 chiếc.
Doanh thu theo tháng (sau chiết khấu):
2026-10: 1318500000 VND
2026-11: 2783570000 VND
2026-12: 660015000 VND
8. Kết luận & hướng phát triển

Dự án đã đáp ứng trọn vẹn yêu cầu của sơ đồ lớp UML bản sửa với cấu trúc mã nguồn mô-đun rõ ràng, xử lý chặt các tình huống thực tế và kiểm thử đầy đủ. Một số hướng mở rộng có thể triển khai tiếp:

Phân quyền người dùng: tách vai trò Admin (toàn quyền kho, hủy hóa đơn, thống kê), Staff (bán hàng trong hạn mức giảm giá, quản lý khách) và Customer (tra cứu xe, xem lịch sử mua hàng cá nhân).
Quản lý từng chiếc xe theo số khung/VIN: nâng cấp khi cửa hàng cần theo dõi bảo hành, đăng ký biển số cho từng chiếc xe riêng lẻ.
Cơ sở dữ liệu & giao diện: thay FileManager bằng SQLite/MySQL và xây dựng giao diện Qt hoặc Web API mà không cần thay đổi logic nghiệp vụ trong Shop.
