# Chủ đề 17: Hệ thống Mô phỏng Bảo hiểm (Tính phí & Bồi thường) — C++17

> **Lưu ý:** Đây là chương trình **mô phỏng phục vụ học tập OOP**, không phải tư vấn bảo hiểm thực tế. Mọi hệ số, hạn mức và công thức dưới đây đều do nhóm tự đặt để minh họa tính đóng gói, kế thừa, đa hình và các mẫu thiết kế (Strategy & Factory).

---

## 1. Môi trường & Tổ chức mã nguồn (C++17, tách tệp `.h`/`.cpp`)

- **Chuẩn ngôn ngữ & trình biên dịch**: C++17 (`-std=c++17`), biên dịch sạch với `-Wall -Wextra -pedantic` trên **g++ (MinGW-W64)** hoặc **Dev-C++** (bật `-std=c++17` trong *Compiler Options*).
- **Nguyên tắc tách tệp `.h`/`.cpp`**:
  - Mỗi lớp/nhóm tiện ích được tách thành tệp khai báo giao diện trong `include/*.h` (có `#ifndef ... #define ... #endif`) và tệp cài đặt trong `src/*.cpp`.
  - Tệp `.h` chỉ giữ khai báo lớp, thuộc tính, chữ ký phương thức và các `#include` tối thiểu cần thiết; phần cài đặt chi tiết nằm trong `.cpp` để giảm phụ thuộc biên dịch chéo và dễ bảo trì.

### Cây thư mục dự án
```text
A3_OOP/
├── include/
│   ├── Common.h                 # Enum, struct dữ liệu, hàm làm tròn & định dạng tiền, xử lý chuỗi
│   ├── NgayThang.h              # Lớp NgayThang (đóng gói ngày/tháng/năm, operator-, operator<...)
│   ├── InputHelper.h            # Nhóm hàm nhập liệu an toàn (tránh treo khi nhập chữ/rỗng/ngoài phạm vi)
│   ├── CongThucPhi.h            # Strategy Pattern: lớp trừu tượng CongThucPhi & 3 chiến lược tính phí
│   ├── KhachHang.h              # Lớp KhachHang (hồ sơ khách hàng & mức độ rủi ro)
│   ├── HopDongBaoHiem.h         # Lớp cơ sở trừu tượng HopDongBaoHiem
│   ├── BaoHiemNhanTho.h         # Lớp dẫn xuất mức 1: Bảo hiểm Nhân thọ
│   ├── BaoHiemSucKhoe.h         # Lớp dẫn xuất mức 2: Bảo hiểm Sức khỏe (kế thừa Nhân thọ)
│   ├── BaoHiemSucKhoeCaoCap.h   # Lớp dẫn xuất mức 3: Bảo hiểm Sức khỏe Cao cấp (kế thừa Sức khỏe)
│   ├── BaoHiemXeCoGioi.h        # Lớp dẫn xuất mức 1: Bảo hiểm Xe cơ giới
│   ├── YeuCauBoiThuong.h        # Lớp YeuCauBoiThuong & trạng thái xét duyệt
│   ├── HopDongFactory.h         # Factory Pattern: HopDongFactory & ThongTinTaoHopDong
│   ├── CongTyBaoHiem.h          # Lớp quản lý dùng vector<unique_ptr<...>>
│   └── Menu.h                   # Giao diện menu lặp & các hàm xử lý từng chức năng
├── src/
│   ├── Common.cpp
│   ├── NgayThang.cpp
│   ├── InputHelper.cpp
│   ├── CongThucPhi.cpp
│   ├── KhachHang.cpp
│   ├── HopDongBaoHiem.cpp
│   ├── BaoHiemNhanTho.cpp
│   ├── BaoHiemSucKhoe.cpp
│   ├── BaoHiemSucKhoeCaoCap.cpp
│   ├── BaoHiemXeCoGioi.cpp
│   ├── YeuCauBoiThuong.cpp
│   ├── HopDongFactory.cpp
│   ├── CongTyBaoHiem.cpp
│   ├── Menu.cpp
│   └── main.cpp
├── Makefile
└── README.md
```

---

## 2. Kiến trúc OOP & Mẫu thiết kế

### Phân cấp kế thừa hợp đồng (`HopDongBaoHiem`)
```text
HopDongBaoHiem (Lớp trừu tượng - phương thức thuần ảo & hàm hủy ảo)
├── BaoHiemNhanTho
│   └── BaoHiemSucKhoe
│       └── BaoHiemSucKhoeCaoCap
└── BaoHiemXeCoGioi
```

### Điểm nhấn theo các tiêu chí OOP (3.2 – 3.6)
1. **Đóng gói (`NgayThang`, `KhachHang`, `YeuCauBoiThuong`, `HopDongBaoHiem`)**:
   - Thuộc tính được giấu trong vùng `private`/`protected` (`ngay_`, `thang_`, `nam_` trong `NgayThang`; `congThucPhi_` dạng `std::unique_ptr<CongThucPhi>` trong `HopDongBaoHiem`).
   - Hàm tạo dùng danh sách khởi tạo (*member initializer list*), kiểm tra dữ liệu đầu vào hợp lệ; hàm hủy ảo `virtual ~HopDongBaoHiem() = default;` và chặn sao chép (`= delete`) đối với lớp sở hữu `unique_ptr`.
   - Phương thức `const` (`hopLe() const`, `tinhPhi() const`, `mucBoiThuongToiDa() const`, ...).
   - Nạp chồng toán tử trên `NgayThang`: `operator-` (tính hiệu số ngày chính xác theo Julian Day), `operator<`, `operator<=`, `operator>`, `operator>=`, `operator==`, `operator!=`, `operator<<`.
2. **Kế thừa (`BaoHiemNhanTho` → `BaoHiemSucKhoe` → `BaoHiemSucKhoeCaoCap`)**:
   - Tận dụng `protected` (`maHopDong_`, `khachHang_`, `congThucPhi_`, `nguoiThuHuong_`, `tyLeChiTra_`, `taoThongTinTinhPhi(...)`).
   - Mỗi lớp con gọi hàm tạo lớp cơ sở trực tiếp trong danh sách khởi tạo và định nghĩa lại (`override`) các phương thức ở từng mức (`tinhPhi`, `mucBoiThuongToiDa`, `kiemTraDieuKien`, `suKienDuocBaoHiem`, `thongTinChiTiet`).
3. **Đa hình & Quản lý bộ nhớ thông minh**:
   - Lớp trừu tượng `HopDongBaoHiem` và `CongThucPhi` có các phương thức thuần ảo (`= 0`), hàm hủy ảo, và toàn bộ lớp dẫn xuất dùng `override`.
   - `CongTyBaoHiem` quản lý tài nguyên bằng `std::vector<std::unique_ptr<KhachHang>>`, `std::vector<std::unique_ptr<HopDongBaoHiem>>`, `std::vector<std::unique_ptr<YeuCauBoiThuong>>` và `std::unique_ptr<CongThucPhi>`.
   - Khi xét duyệt bồi thường (`CongTyBaoHiem::xetDuyetYeuCau`), thống kê (`CongTyBaoHiem::thongKeTaiChinh`) hay hiển thị chi tiết (`inChiTietHopDongKemYeuCau`), chương trình gọi trực tiếp hàm ảo `hd->kiemTraDieuKien(...)`, `hd->mucBoiThuongToiDa()`, `hd->tinhPhi()`, `hd->thongTinChiTiet()` thay cho `if`/`switch` dò kiểu.
4. **Menu & Kiểm tra dữ liệu nhập (`InputHelper`, `Menu`)**:
   - Menu lặp vô hạn có lựa chọn `0. Thoát`.
   - Đọc chuỗi bằng `std::getline`, kiểm tra rỗng, kiểm tra ký tự dư/tràn số (`docSoNguyenTuChuoi`, `docSoThucTuChuoi`, `std::isfinite`), kiểm tra miền giá trị `[minVal, maxVal]`, ngày hợp lệ theo lịch & năm nhuận (`nhapNgayThang`), và bắt `EOF` (`LoiKetThucNhap`) để không bị treo hay lặp vô hạn.
   - Mỗi chức năng là một hàm riêng (`xuLyLapHopDong`, `xuLyChonCongThucPhi`, `xuLyNopYeuCauBoiThuong`, `xuLyXetDuyet`, `xuLyTraCuuHopDong`, `xuLyThongKe`); lỗi nghiệp vụ báo rõ `"Loi nghiep vu: ..."` rồi quay lại menu.
5. **Các lưu ý nghiệp vụ của chủ đề Bảo hiểm**:
   - **Chuyển trạng thái hợp lệ**: `HopDongBaoHiem::coTheChuyenTrangThai` & `chuyenTrangThai` chỉ cho phép chuyển `DANG_HIEU_LUC` → `HET_HAN` hoặc `DA_HUY`; không cho chuyển lại từ `HET_HAN`/`DA_HUY` hay chuyển sang trạng thái hiện tại. `YeuCauBoiThuong::duyet` / `tuChoi` chỉ cho phép xử lý yêu cầu đang `CHO_XET_DUYET`.
   - **Bồi thường vượt hạn mức & khấu trừ**: `xetDuyetYeuCau` giới hạn số tiền duyệt `std::min(soTienYeuCau, hd->mucBoiThuongToiDa())`. Với `BaoHiemXeCoGioi`, hạn mức bằng `max(0, min(soTienBaoHiem, giaTriXe) - mucKhauTru)` và từ chối nếu hạn mức `<= 0`.
   - **Làm tròn tiền tệ tránh sai số chia dư**: `lamTronTien()` sử dụng `std::round` đưa phí (`tinhPhi()`) và hạn mức (`mucBoiThuongToiDa()`) về đồng (VND) nguyên ngay tại tầng tính toán, đảm bảo tổng phí thu trong thống kê khớp tuyệt đối với tổng từng hợp đồng hiển thị.
   - **Đổi công thức tính phí**: `HopDongBaoHiem::setCongThucPhi` chỉ cho phép đổi công thức khi hợp đồng đang `DANG_HIEU_LUC`.
   - **Kiểm tra ngày hiệu lực & năm nhuận**: `NgayThang::hopLe()`, `congThang()` và `operator-` xử lý chuẩn tháng 2 năm nhuận (29/02) và các tháng 30/31 ngày.

---

## 3. Bảng hệ số mô phỏng tự đặt

### A. Công thức tính phí (`CongThucPhi`)
$$\text{Phí} = \text{Phí cơ bản} \times \text{Hệ số loại HĐ} \times \text{Hệ số rủi ro/thời hạn} \times \frac{\text{Thời hạn (tháng)}}{12}$$

1. **`CongThucTheoTuoi`** (`Hệ số tuổi`): `< 18`: `0.85` | `18–35`: `1.00` | `36–50`: `1.25` | `51–65`: `1.60` | `> 65`: `2.10`
2. **`CongThucTheoNgheNghiep`** (`Hệ số rủi ro nghề nghiệp`): Mức 1 (Thấp): `1.00` | Mức 2 (Trung bình): `1.35` | Mức 3 (Cao): `1.85`
3. **`CongThucTheoThoiHan`** (`Hệ số thời hạn`): `<= 12` tháng: `1.10` | `13–36` tháng: `1.00` | `37–60` tháng: `0.90` | `> 60` tháng: `0.80`

### B. Hệ số loại hợp đồng, phụ phí & hạn mức bồi thường

| Loại bảo hiểm | Hệ số loại HĐ | Phụ phí bổ sung | Hạn mức bồi thường tối đa | Sự kiện được bảo hiểm |
|---|---|---|---|---|
| `BaoHiemNhanTho` | `1.20` | Không | `100% × SoTienBaoHiem` | Tử vong, Thương tật vĩnh viễn |
| `BaoHiemSucKhoe` | `1.35` | `× 1.15` nếu có tiền sử bệnh | `tyLeChiTra × SoTienBaoHiem` (mặc định 80%) | Kế thừa Nhân thọ + Nằm viện, Phẫu thuật |
| `BaoHiemSucKhoeCaoCap` | `1.70` (`1.90` nếu bảo lãnh quốc tế) | `× 1.10` nếu có tiền sử bệnh | `SoTienBaoHiem + hanMucBoSungNgoaiTru` | Kế thừa Sức khỏe + Điều trị ngoại trú |
| `BaoHiemXeCoGioi` | `1.15 × HeSoLoaiXe` (Xe máy `0.80`, Ô tô con `1.20`, Xe tải `1.50`) | Không | `max(0, min(SoTienBaoHiem, GiaTriXe) - MucKhauTru)` | Tai nạn giao thông, Mất cắp xe, Thiên tai xe |

---

## 4. Hướng dẫn cài đặt, biên dịch và chạy

### A. Yêu cầu môi trường & Cài đặt trình biên dịch

Chương trình sử dụng chuẩn **C++17** (`-std=c++17`) và chỉ dùng thư viện chuẩn C++, không cần thư viện ngoài.

#### 1. Trên Windows
- **Cách 1 — Dùng `g++` (MinGW-W64 / WinLibs) qua dòng lệnh (Khuyên dùng):**
  1. Kiểm tra đã có `g++` chưa bằng PowerShell hoặc CMD:
     ```powershell
     g++ --version
     ```
  2. Nếu chưa có, cài nhanh bằng `winget` (PowerShell):
     ```powershell
     winget install BrechtSanders.WinLibs.POSIX.UCRT
     ```
     Sau khi cài xong, đóng và mở lại cửa sổ terminal rồi chạy lại `g++ --version` để kiểm tra.
- **Cách 2 — Dùng Dev-C++:**
  - Cài **Embarcadero Dev-C++** (đi kèm TDM-GCC hỗ trợ `-std=c++17`).

#### 2. Trên macOS / Linux
- **macOS**: cài Command Line Tools (`xcode-select --install`).
- **Ubuntu / Debian**: cài bộ biên dịch C++ (`sudo apt update && sudo apt install build-essential`).

---

### B. Cách biên dịch và chạy chương trình

Mở terminal tại thư mục gốc `A3_OOP` (nơi chứa `include/`, `src/` và `Makefile`) và chọn 1 trong các cách sau:

#### Cách 1: Windows PowerShell / CMD với `g++`
```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o main.exe
.\main.exe
```
*(Nếu dùng Command Prompt `cmd.exe`, gõ `main.exe` để chạy.)*

#### Cách 2: Windows dùng `Makefile` (`mingw32-make`)
```powershell
mingw32-make
.\main.exe
```
Khi cần dọn tệp biên dịch cũ để build lại từ đầu:
```powershell
mingw32-make clean
mingw32-make
```

#### Cách 3: Trên Dev-C++ (Windows)
1. Mở Dev-C++ → **File → New → Project → Console Application** (chọn **C++ Project**), lưu `.dev` vào thư mục `A3_OOP`.
2. Nếu Dev-C++ tự tạo sẵn một `main.cpp` mẫu ở thư mục gốc, hãy **gỡ/xóa file mẫu đó khỏi Project** (tránh trùng hàm `main()` với `src/main.cpp`).
3. Chọn **Project → Add to Project** (hoặc chuột phải tên Project → **Add to Project**), thêm toàn bộ các tệp trong `src/*.cpp` và `include/*.h`.
4. Vào **Project → Project Options → Parameters → C++ Compiler**, thêm:
   ```text
   -std=c++17 -Iinclude
   ```
   *(Hoặc thêm thư mục `include` tại tab **Directories → Include Directories** và giữ `-std=c++17` ở **C++ Compiler**.)*
5. Nhấn **F9** để biên dịch, **F10** để chạy — hoặc **F11** (**Compile & Run**).

#### Cách 4: Trên macOS / Linux
Biên dịch trực tiếp bằng `g++` (hoặc `make`):
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o main
./main
```
Hoặc dùng `Makefile`:
```bash
make
./main
```

---

### C. Luồng thao tác nhanh khi chạy chương trình

1. Chọn **`1. Lap hop dong bao hiem`** → nhập thông tin khách hàng (hoặc chọn khách hàng đã có), chọn loại bảo hiểm (`1`–`4`), nhập phí cơ bản, số tiền bảo hiểm, ngày bắt đầu (`dd/mm/yyyy`), thời hạn (tháng).
2. Chọn **`2. Chon cong thuc tinh phi`** → đổi công thức mặc định hoặc đổi công thức cho một hợp đồng cụ thể để xem phí tính lại theo Strategy Pattern.
3. Chọn **`3. Nop yeu cau boi thuong`** → nhập mã hợp đồng (ví dụ `HD001`), loại sự kiện, ngày xảy ra, số tiền yêu cầu.
4. Chọn **`4. Xet duyet yeu cau boi thuong`** → duyệt theo mã (`YC001`) hoặc duyệt toàn bộ; hệ thống tự kiểm tra trạng thái hợp đồng, thời hạn hiệu lực, phạm vi sự kiện và hạn mức tối đa.
5. Chọn **`5. Tra cuu hop dong`** → tìm theo mã hợp đồng, mã/tên khách hàng, xem toàn bộ hợp đồng kèm lịch sử bồi thường, hoặc cập nhật trạng thái (`Dang hieu luc` → `Het han` / `Da huy`).
6. Chọn **`6. Thong ke phi thu, tien chi`** → xem tổng hợp đồng, tổng phí thu, tổng tiền chi, chênh lệch và tỷ lệ bồi thường.
7. Chọn **`0. Thoat`** để kết thúc chương trình.
