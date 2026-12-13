# Chủ đề 17: Hệ thống Mô phỏng Bảo hiểm (Tính phí & Bồi thường) — C++98

> **Lưu ý:** Đây là chương trình **mô phỏng phục vụ học tập OOP**, không phải tư vấn bảo hiểm thực tế. Mọi hệ số, hạn mức và công thức dưới đây đều do nhóm tự đặt để minh họa đa hình và các mẫu thiết kế.

---

## 1. Kiến trúc lớp & Mẫu thiết kế

Toàn bộ chương trình được tổ chức gọn trong một file duy nhất `main.cpp` (chuẩn **C++98**, tương thích cả C++11 trở lên), không phụ thuộc thư viện ngoài để bất kỳ thành viên nào clone về cũng có thể biên dịch và chạy trực tiếp (kể cả cấu hình mặc định của Dev-C++).

### Phân cấp kế thừa hợp đồng (`HopDongBaoHiem`)
```
HopDongBaoHiem (Lớp trừu tượng - TT)
├── BaoHiemNhanTho
│   └── BaoHiemSucKhoe
│       └── BaoHiemSucKhoeCaoCap
└── BaoHiemXeCoGioi
```

- **Phương thức ảo / đa hình chính trên `HopDongBaoHiem`**:
  - `tinhPhi()`: tính phí hợp đồng thông qua đối tượng `CongThucPhi` gắn với hợp đồng và hệ số đặc thù của loại bảo hiểm.
  - `mucBoiThuongToiDa()`: tính hạn mức chi trả tối đa theo từng loại hợp đồng.
  - `kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi)`: kiểm tra hiệu lực hợp đồng, khoảng thời gian hiệu lực và phạm vi sự kiện được bảo hiểm.

### Mẫu thiết kế (Design Patterns)
- **Strategy (`CongThucPhi`)**:
  - `CongThucPhi` (trừu tượng) → `CongThucTheoTuoi`, `CongThucTheoNgheNghiep`, `CongThucTheoThoiHan`.
  - Cho phép thay đổi công thức tính phí mặc định của công ty hoặc đổi công thức cho từng hợp đồng và tính lại phí ngay tại runtime.
- **Factory (`HopDongFactory`)**:
  - Đóng gói việc khởi tạo `BaoHiemNhanTho`, `BaoHiemSucKhoe`, `BaoHiemSucKhoeCaoCap`, `BaoHiemXeCoGioi` và các chiến lược `CongThucPhi`.

### Các lớp nghiệp vụ & điều phối khác
- `KhachHang`: lưu hồ sơ khách hàng và hồ sơ rủi ro (tuổi, nghề nghiệp, mức rủi ro nghề nghiệp 1–3, tiền sử bệnh lý).
- `YeuCauBoiThuong`: lưu thông tin sự kiện, ngày xảy ra, số tiền yêu cầu, trạng thái (`Chờ xét duyệt`, `Đã duyệt`, `Từ chối`), số tiền được duyệt và lý do.
- `CongTyBaoHiem`: quản lý danh sách khách hàng, hợp đồng, yêu cầu bồi thường, xét duyệt và thống kê thu chi.
- Nhóm hàm nhập liệu an toàn (`nhapSoNguyen`, `nhapSoThuc`, `nhapNgayThang`, `nhapCoKhong`, `nhapChuoiKhongRong`) & các hàm xử lý từng chức năng menu (`xuLyLapHopDong`, `xuLyChonCongThucPhi`, `xuLyNopYeuCauBoiThuong`, `xuLyXetDuyet`, `xuLyTraCuuHopDong`, `xuLyThongKe`).

---

## 2. Bảng hệ số mô phỏng tự đặt

### A. Công thức tính phí (`CongThucPhi`)
Công thức chung:
$$\text{Phí} = \text{Phí cơ bản} \times \text{Hệ số loại HĐ} \times \text{Hệ số rủi ro/thời hạn} \times \frac{\text{Thời hạn (tháng)}}{12}$$

1. **`CongThucTheoTuoi`** (`Hệ số tuổi`):
   - Dưới 18 tuổi: `0.85`
   - 18 – 35 tuổi: `1.00`
   - 36 – 50 tuổi: `1.25`
   - 51 – 65 tuổi: `1.60`
   - Trên 65 tuổi: `2.10`

2. **`CongThucTheoNgheNghiep`** (`Hệ số mức rủi ro nghề nghiệp`):
   - Mức 1 — Thấp (Văn phòng / Giáo dục): `1.00`
   - Mức 2 — Trung bình (Kỹ thuật / Dịch vụ): `1.35`
   - Mức 3 — Cao (Xây dựng / Hầm mỏ / Vận tải nặng): `1.85`

3. **`CongThucTheoThoiHan`** (`Hệ số thời hạn`):
   - $\le 12$ tháng: `1.10`
   - $13 - 36$ tháng: `1.00`
   - $37 - 60$ tháng: `0.90`
   - $> 60$ tháng: `0.80`

### B. Hệ số loại hợp đồng, phụ phí & hạn mức bồi thường

| Loại bảo hiểm | Hệ số loại HĐ | Phụ phí bổ sung | Hạn mức bồi thường tối đa | Sự kiện được bảo hiểm |
|---|---|---|---|---|
| `BaoHiemNhanTho` | `1.20` | Không | `100% × SoTienBaoHiem` | Tử vong, Thương tật vĩnh viễn |
| `BaoHiemSucKhoe` | `1.35` | `× 1.15` nếu có tiền sử bệnh | `tyLeChiTra × SoTienBaoHiem` (mặc định 80%) | Kế thừa Nhân thọ + Nằm viện, Phẫu thuật |
| `BaoHiemSucKhoeCaoCap` | `1.70` (`1.90` nếu bảo lãnh quốc tế) | `× 1.10` nếu có tiền sử bệnh | `SoTienBaoHiem + hanMucBoSungNgoaiTru` | Kế thừa Sức khỏe + Điều trị ngoại trú |
| `BaoHiemXeCoGioi` | `1.15 × HeSoLoaiXe` (Xe máy `0.80`, Ô tô con `1.20`, Xe tải `1.50`) | Không | `max(0, min(SoTienBaoHiem, GiaTriXe) - MucKhauTru)` | Tai nạn giao thông, Mất cắp xe, Thiên tai xe |

### C. Quy tắc xét duyệt bồi thường
1. Hợp đồng phải ở trạng thái `Đang hiệu lực`.
2. `ngaySuKien` phải nằm trong `[ngayBatDau, ngayKetThuc]`.
3. `loaiSuKien` phải nằm trong danh sách sự kiện được bảo hiểm của loại hợp đồng tương ứng.
4. Số tiền duyệt = $\min(\text{Số tiền yêu cầu}, \text{mucBoiThuongToiDa}())$.

---

## 3. Hướng dẫn biên dịch và chạy

Tương thích **C++98** (không cần bật thêm cờ `-std=c++11` nếu dùng Dev-C++ mặc định):

### Trên Dev-C++ (Windows)
1. Mở file `main.cpp`.
2. Bấm **F9** (Compile), sau đó bấm **F10** (Run) — hoặc bấm **F11** (Compile & Run).

### Trên Windows bằng dòng lệnh (GCC / MinGW)
```powershell
g++ -std=c++98 main.cpp -o main.exe
.\main.exe
```

### Trên macOS / Linux (Clang hoặc GCC)
```bash
# macOS (Clang)
clang++ -std=c++98 main.cpp -o main
./main

# Linux (GCC)
g++ -std=c++98 main.cpp -o main
./main
```

---

## 4. Menu chức năng

1. **Lập hợp đồng bảo hiểm**: tạo/chọn khách hàng, chọn 1 trong 4 loại bảo hiểm qua `HopDongFactory`.
2. **Chọn công thức tính phí**: đổi công thức mặc định hoặc đổi công thức cho hợp đồng cụ thể và tính lại phí.
3. **Nộp yêu cầu bồi thường**: tạo yêu cầu bồi thường cho hợp đồng tồn tại.
4. **Xét duyệt yêu cầu bồi thường**: xét duyệt từng yêu cầu hoặc tất cả yêu cầu đang chờ.
5. **Tra cứu hợp đồng**: tìm theo mã hợp đồng, mã/tên khách hàng, xem toàn bộ (kèm lịch sử bồi thường) hoặc cập nhật trạng thái hợp đồng.
6. **Thống kê phí thu, tiền chi**: tổng hợp số hợp đồng, tổng phí thu, tổng tiền chi, chênh lệch thu – chi và tỷ lệ bồi thường.
0. **Thoát**.
