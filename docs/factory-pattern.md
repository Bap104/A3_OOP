# Mẫu thiết kế Factory (`HopDongFactory`)

Tài liệu mô tả chi tiết mẫu **Factory** trong dự án `A3_OOP` (C++17), tương ứng với khai báo tại `include/HopDongFactory.h` và cài đặt tại `src/HopDongFactory.cpp`.

---

## 1. Mục đích & Vai trò trong kiến trúc

Trong `A3_OOP`, hệ thống có 4 loại hợp đồng bảo hiểm (`BaoHiemNhanTho`, `BaoHiemSucKhoe`, `BaoHiemSucKhoeCaoCap`, `BaoHiemXeCoGioi`) và 3 chiến lược tính phí (`CongThucTheoTuoi`, `CongThucTheoNgheNghiep`, `CongThucTheoThoiHan`), tất cả đều được quản lý qua con trỏ thông minh `std::unique_ptr`.

`HopDongFactory` đóng vai trò **Simple Factory / Static Factory**, giúp:

- Tập trung toàn bộ logic rẽ nhánh `switch` khởi tạo đối tượng cụ thể vào một nơi duy nhất (`HopDongFactory`), tránh lặp lại ở `CongTyBaoHiem` hay `Menu`.
- Che giấu lớp dẫn xuất cụ thể khỏi lớp gọi (`CongTyBaoHiem` chỉ làm việc qua `std::unique_ptr<HopDongBaoHiem>` và `std::unique_ptr<CongThucPhi>`).
- Chuẩn hóa dữ liệu khởi tạo hợp đồng bằng cấu trúc tham số `ThongTinTaoHopDong`, giúp chữ ký `taoHopDong(...)` đồng nhất cho cả 4 loại bảo hiểm.

---

## 2. Cấu trúc dữ liệu `ThongTinTaoHopDong`

`ThongTinTaoHopDong` (`include/HopDongFactory.h`) gom toàn bộ tham số cần thiết để tạo bất kỳ loại hợp đồng nào:

| Nhóm thuộc tính | Trường dữ liệu | Kiểu | Giá trị mặc định | Mục đích sử dụng |
|---|---|---|---|---|
| Dùng chung | `maHopDong` | `std::string` | `""` | Mã hợp đồng (nếu rỗng, `CongTyBaoHiem` tự sinh `HD001`, `HD002`, ...) |
| Dùng chung | `loai` | `LoaiHopDong` | `NHAN_THO` | Quyết định lớp hợp đồng được `HopDongFactory::taoHopDong` tạo ra |
| Dùng chung | `phiCoBan` | `double` | `0.0` | Phí cơ bản hằng năm (> 0) |
| Dùng chung | `soTienBaoHiem` | `double` | `0.0` | Số tiền bảo hiểm / hạn mức gốc (> 0) |
| Dùng chung | `ngayBatDau` | `NgayThang` | `01/01/2026` | Ngày bắt đầu hiệu lực hợp đồng |
| Dùng chung | `thoiHanThang` | `int` | `12` | Thời hạn hợp đồng tính theo tháng (> 0) |
| Nhân thọ / Sức khỏe | `nguoiThuHuong` | `std::string` | `""` | Bắt buộc khác rỗng với `NHAN_THO`, `SUC_KHOE`, `SUC_KHOE_CAO_CAP` |
| Sức khỏe | `tyLeChiTra` | `double` | `0.80` | Tỷ lệ chi trả y tế trong `(0, 1]` cho `SUC_KHOE` (`SUC_KHOE_CAO_CAP` cố định `1.0`) |
| Sức khỏe cao cấp | `baoLanhQuocTe` | `bool` | `false` | Đăng ký bảo lãnh viện phí quốc tế cho `SUC_KHOE_CAO_CAP` |
| Sức khỏe cao cấp | `hanMucBoSungNgoaiTru` | `double` | `0.0` | Hạn mức bổ sung ngoại trú (`>= 0`) cho `SUC_KHOE_CAO_CAP` |
| Xe cơ giới | `bienSoXe` | `std::string` | `""` | Biển số xe (khác rỗng) cho `XE_CO_GIOI` |
| Xe cơ giới | `loaiXe` | `std::string` | `""` | Loại xe (`Xe may`, `O to con`, `Xe tai`, ...) cho `XE_CO_GIOI` |
| Xe cơ giới | `giaTriXe` | `double` | `0.0` | Giá trị xe (> 0) cho `XE_CO_GIOI` |
| Xe cơ giới | `mucKhauTru` | `double` | `0.0` | Mức khấu trừ mỗi vụ (`>= 0`) cho `XE_CO_GIOI` |

---

## 3. Hai phương thức Factory chính

### A. `HopDongFactory::taoCongThucPhi(LoaiCongThucPhi loai)`

Trả về `std::unique_ptr<CongThucPhi>` bằng `std::make_unique`:

- `THEO_TUOI` → `std::make_unique<CongThucTheoTuoi>()`
- `THEO_NGHE_NGHIEP` → `std::make_unique<CongThucTheoNgheNghiep>()`
- `THEO_THOI_HAN` → `std::make_unique<CongThucTheoThoiHan>()`
- Giá trị enum không hợp lệ → ném `std::invalid_argument("Loai cong thuc tinh phi khong hop le.")`

### B. `HopDongFactory::taoHopDong(const ThongTinTaoHopDong& info, const KhachHang* khachHang, std::unique_ptr<CongThucPhi> congThucPhi)`

Nhận gói `info`, con trỏ khách hàng không sở hữu `khachHang` và quyền sở hữu chiến lược `congThucPhi` (chuyển giao bằng `std::move(congThucPhi)`):

1. **`NHAN_THO` → `BaoHiemNhanTho`**:
   - Truyền các trường chung + `info.nguoiThuHuong`.
2. **`SUC_KHOE` → `BaoHiemSucKhoe`**:
   - Truyền các trường chung + `info.nguoiThuHuong`, `info.tyLeChiTra`.
3. **`SUC_KHOE_CAO_CAP` → `BaoHiemSucKhoeCaoCap`**:
   - Truyền các trường chung + `info.nguoiThuHuong`, `info.baoLanhQuocTe`, `info.hanMucBoSungNgoaiTru` (lớp con tự chuyển `tyLeChiTra = 1.0` lên `BaoHiemSucKhoe`).
4. **`XE_CO_GIOI` → `BaoHiemXeCoGioi`**:
   - Truyền các trường chung + `info.bienSoXe`, `info.loaiXe`, `info.giaTriXe`, `info.mucKhauTru`.
5. **Trường hợp lỗi**:
   - Nếu `info.loai` không khớp 4 giá trị hợp lệ → ném `std::invalid_argument("Loai hop dong khong hop le.")`.
   - Nếu tham số bên trong `info`, `khachHang` hoặc `congThucPhi` vi phạm ràng buộc (ví dụ `maHopDong` rỗng, `khachHang == nullptr`, `congThucPhi == nullptr`, `phiCoBan <= 0`, `nguoiThuHuong` rỗng, `tyLeChiTra <= 0` hoặc `> 1`, `giaTriXe <= 0`, `mucKhauTru < 0`...), hàm tạo của `HopDongBaoHiem` hoặc lớp con sẽ ném `std::invalid_argument` ngay khi `std::make_unique` chạy.

---

## 4. Luồng khởi tạo hợp đồng trong hệ thống

1. `CongTyBaoHiem::lapHopDong(info, khachHang, loaiCongThuc)` kiểm tra `khachHang != nullptr`, tự sinh `info.maHopDong` (`HD001`, ...) nếu rỗng hoặc kiểm tra trùng mã.
2. Gọi `HopDongFactory::taoCongThucPhi(loaiCongThuc)` để tạo `std::unique_ptr<CongThucPhi>`.
3. Gọi `HopDongFactory::taoHopDong(info, khachHang, std::move(congThuc))` để tạo đúng lớp dẫn xuất của `HopDongBaoHiem`.
4. Lưu đối tượng trả về vào `danhSachHopDong_` (`std::vector<std::unique_ptr<HopDongBaoHiem>>`) và trả về con trỏ thô quan sát cho nơi gọi.

---

## 5. Sơ đồ lớp & Sơ đồ trình tự (Mermaid)

### Sơ đồ lớp (`classDiagram`)

```mermaid
classDiagram
    class ThongTinTaoHopDong {
        +string maHopDong
        +LoaiHopDong loai
        +double phiCoBan
        +double soTienBaoHiem
        +NgayThang ngayBatDau
        +int thoiHanThang
        +string nguoiThuHuong
        +double tyLeChiTra
        +bool baoLanhQuocTe
        +double hanMucBoSungNgoaiTru
        +string bienSoXe
        +string loaiXe
        +double giaTriXe
        +double mucKhauTru
    }

    class HopDongFactory {
        +taoHopDong(info: ThongTinTaoHopDong, khachHang: KhachHang*, congThucPhi: unique_ptr~CongThucPhi~)$ unique_ptr~HopDongBaoHiem~
        +taoCongThucPhi(loai: LoaiCongThucPhi)$ unique_ptr~CongThucPhi~
    }

    class HopDongBaoHiem {
        <<abstract>>
    }
    class BaoHiemNhanTho
    class BaoHiemSucKhoe
    class BaoHiemSucKhoeCaoCap
    class BaoHiemXeCoGioi
    class CongThucPhi {
        <<abstract>>
    }

    HopDongBaoHiem <|-- BaoHiemNhanTho
    BaoHiemNhanTho <|-- BaoHiemSucKhoe
    BaoHiemSucKhoe <|-- BaoHiemSucKhoeCaoCap
    HopDongBaoHiem <|-- BaoHiemXeCoGioi

    HopDongFactory ..> ThongTinTaoHopDong : doc tham so
    HopDongFactory ..> BaoHiemNhanTho : khoi tao
    HopDongFactory ..> BaoHiemSucKhoe : khoi tao
    HopDongFactory ..> BaoHiemSucKhoeCaoCap : khoi tao
    HopDongFactory ..> BaoHiemXeCoGioi : khoi tao
    HopDongFactory ..> CongThucPhi : khoi tao
```

### Sơ đồ trình tự (`sequenceDiagram`)

```mermaid
sequenceDiagram
    participant Client as CongTyBaoHiem
    participant Factory as HopDongFactory
    participant Strategy as CongThucPhi
    participant Contract as HopDongBaoHiem

    Client->>Factory: taoCongThucPhi(loaiCongThuc)
    Factory-->>Client: unique_ptr~CongThucPhi~ (Strategy cu the)
    Client->>Factory: taoHopDong(info, khachHang, move(congThuc))
    alt info.loai == NHAN_THO
        Factory->>Contract: make_unique~BaoHiemNhanTho~(...)
    else info.loai == SUC_KHOE
        Factory->>Contract: make_unique~BaoHiemSucKhoe~(...)
    else info.loai == SUC_KHOE_CAO_CAP
        Factory->>Contract: make_unique~BaoHiemSucKhoeCaoCap~(...)
    else info.loai == XE_CO_GIOI
        Factory->>Contract: make_unique~BaoHiemXeCoGioi~(...)
    end
    Contract-->>Factory: unique_ptr~HopDongBaoHiem~
    Factory-->>Client: unique_ptr~HopDongBaoHiem~
```
