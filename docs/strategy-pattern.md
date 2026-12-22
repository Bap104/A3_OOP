# Mẫu thiết kế Strategy (`CongThucPhi`)

Tài liệu mô tả chi tiết cách áp dụng **Strategy Pattern** cho bài toán tính phí bảo hiểm trong dự án `A3_OOP` (C++17), tương ứng với khai báo tại `include/CongThucPhi.h` và cài đặt tại `src/CongThucPhi.cpp`.

---

## 1. Mục đích & Bài toán

Trong hệ thống mô phỏng bảo hiểm, mỗi hợp đồng có thể áp dụng nhiều công thức định phí khác nhau (theo độ tuổi, theo mức độ rủi ro nghề nghiệp, hoặc ưu đãi theo thời hạn hợp đồng) và cần cho phép:

- Đổi công thức tính phí mặc định của công ty mà không sửa mã nguồn của `HopDongBaoHiem`.
- Đổi công thức tính phí cho một hợp đồng đang hiệu lực ngay tại runtime và tính lại phí tức thì.
- Tách biệt hoàn toàn thuật toán tính phí khỏi phân cấp kế thừa các loại hợp đồng (`BaoHiemNhanTho`, `BaoHiemSucKhoe`, `BaoHiemSucKhoeCaoCap`, `BaoHiemXeCoGioi`).

---

## 2. Thành phần trong mẫu Strategy

### A. Strategy Interface (`CongThucPhi`)

`CongThucPhi` (`include/CongThucPhi.h`) là lớp cơ sở trừu tượng định nghĩa giao diện chung cho mọi chiến lược tính phí:

| Phương thức | Vai trò |
|---|---|
| `virtual ~CongThucPhi() = default` | Hàm hủy ảo đảm bảo giải phóng đúng lớp dẫn xuất qua `std::unique_ptr<CongThucPhi>` |
| `virtual double tinhPhi(const ThongTinTinhPhi& thongTin) const = 0` | Tính phí bảo hiểm dựa trên gói dữ liệu `ThongTinTinhPhi` |
| `virtual LoaiCongThucPhi loaiCongThuc() const = 0` | Trả về enum định danh chiến lược (`THEO_TUOI`, `THEO_NGHE_NGHIEP`, `THEO_THOI_HAN`) |
| `virtual std::string tenCongThuc() const = 0` | Trả về tên hiển thị tiếng Việt của công thức |
| `virtual std::string moTaCongThuc() const = 0` | Trả về chuỗi mô tả công thức và bảng hệ số áp dụng |
| `virtual std::unique_ptr<CongThucPhi> clone() const = 0` | Tạo bản sao đa hình (`std::make_unique<...>`) an toàn với `unique_ptr` |

Dữ liệu đầu vào truyền vào chiến lược là `struct ThongTinTinhPhi` (`include/Common.h`):

- `phiCoBan` (`double`): Phí cơ bản hằng năm (VND).
- `tuoiKhachHang` (`int`): Tuổi của khách hàng (mặc định `30`).
- `mucRuiRoNgheNghiep` (`int`): Mức rủi ro nghề nghiệp (`1`: Thấp, `2`: Trung bình, `3`: Cao).
- `thoiHanThang` (`int`): Thời hạn hợp đồng tính theo tháng (mặc định `12`).
- `heSoLoaiHopDong` (`double`): Hệ số đặc thù do từng lớp hợp đồng cung cấp.

---

### B. Concrete Strategies

1. **`CongThucTheoTuoi`** (`THEO_TUOI`):
   - Sử dụng hàm nội bộ `heSoTuoi(int tuoi) const` để ánh xạ nhóm tuổi sang hệ số rủi ro.
2. **`CongThucTheoNgheNghiep`** (`THEO_NGHE_NGHIEP`):
   - Sử dụng hàm nội bộ `heSoNghe(int muc) const` để ánh xạ mức độ rủi ro nghề nghiệp (`1`–`3`; giá trị khác mặc định `1.35`).
3. **`CongThucTheoThoiHan`** (`THEO_THOI_HAN`):
   - Sử dụng hàm nội bộ `heSoThoiHan(int thoiHanThang) const` để áp dụng mức ưu đãi giảm hệ số cho hợp đồng dài hạn.

---

## 3. Bảng hệ số tính phí

### Công thức tổng quát trong các chiến lược

$$\text{Phí chiến lược} = \text{phiCoBan} \times \text{heSoLoaiHopDong} \times \text{heSoChiếnLược} \times \frac{\text{thoiHanThang}}{12}$$

### Bảng hệ số theo từng chiến lược (`src/CongThucPhi.cpp`)

| Chiến lược (`LoaiCongThucPhi`) | Điều kiện áp dụng | Hệ số |
|---|---|---|
| `CongThucTheoTuoi` (`THEO_TUOI`) | `tuoi < 18` | `0.85` |
| `CongThucTheoTuoi` (`THEO_TUOI`) | `18 <= tuoi <= 35` | `1.00` |
| `CongThucTheoTuoi` (`THEO_TUOI`) | `36 <= tuoi <= 50` | `1.25` |
| `CongThucTheoTuoi` (`THEO_TUOI`) | `51 <= tuoi <= 65` | `1.60` |
| `CongThucTheoTuoi` (`THEO_TUOI`) | `tuoi > 65` | `2.10` |
| `CongThucTheoNgheNghiep` (`THEO_NGHE_NGHIEP`) | Mức `1` — Thấp (Văn phòng / Giáo dục) | `1.00` |
| `CongThucTheoNgheNghiep` (`THEO_NGHE_NGHIEP`) | Mức `2` — Trung bình (Kỹ thuật / Dịch vụ) | `1.35` |
| `CongThucTheoNgheNghiep` (`THEO_NGHE_NGHIEP`) | Mức `3` — Cao (Xây dựng / Hầm mỏ / Vận tải nặng) | `1.85` |
| `CongThucTheoThoiHan` (`THEO_THOI_HAN`) | `thoiHanThang <= 12` | `1.10` |
| `CongThucTheoThoiHan` (`THEO_THOI_HAN`) | `13 <= thoiHanThang <= 36` | `1.00` |
| `CongThucTheoThoiHan` (`THEO_THOI_HAN`) | `37 <= thoiHanThang <= 60` | `0.90` |
| `CongThucTheoThoiHan` (`THEO_THOI_HAN`) | `thoiHanThang > 60` | `0.80` |

### Hệ số loại hợp đồng & phụ phí tại lớp Context

Các lớp dẫn xuất từ `HopDongBaoHiem` chuẩn bị `heSoLoaiHopDong`, gọi `congThucPhi_->tinhPhi(...)`, áp dụng phụ phí (nếu có) và làm tròn về đồng (VND) nguyên bằng `lamTronTien(...)`:

| Lớp hợp đồng | `heSoLoaiHopDong` | Phụ phí sau `tinhPhi()` |
|---|---|---|
| `BaoHiemNhanTho` | `1.20` | Không |
| `BaoHiemSucKhoe` | `1.35` | `× 1.15` nếu `khachHang_->coTienSuBenh()` |
| `BaoHiemSucKhoeCaoCap` | `1.90` (bảo lãnh quốc tế) / `1.70` (thường) | `× 1.10` nếu `khachHang_->coTienSuBenh()` |
| `BaoHiemXeCoGioi` | `1.15 × heSoLoaiXe()` (`may`: `0.80`, `o to`/`oto`: `1.20`, `tai`: `1.50`, khác: `1.10`) | Không |

---

## 4. Vai trò Context (`HopDongBaoHiem` & `CongTyBaoHiem`)

### 1. `HopDongBaoHiem` (Context cấp hợp đồng)

- **Sở hữu chiến lược:** Giữ thành viên `std::unique_ptr<CongThucPhi> congThucPhi_` và chặn sao chép (`= delete`) để đảm bảo quyền sở hữu duy nhất.
- **Đóng gói dữ liệu truyền cho Strategy:** Hàm `taoThongTinTinhPhi(double heSoLoaiHopDong) const` trích xuất `phiCoBan_`, tuổi và mức rủi ro nghề từ `khachHang_`, cùng `thoiHanThang_` để tạo `ThongTinTinhPhi`.
- **Ủy quyền thực thi:** Các lớp con cài đặt `tinhPhi() const override` bằng cách gọi `congThucPhi_->tinhPhi(taoThongTinTinhPhi(...))`.
- **Đổi chiến lược tại runtime:** `setCongThucPhi(std::unique_ptr<CongThucPhi> congThucMoi)` kiểm tra:
  - Con trỏ không rỗng (nếu rỗng ném `std::invalid_argument`).
  - Hợp đồng phải đang ở trạng thái `DANG_HIEU_LUC` (nếu đã `HET_HAN` hoặc `DA_HUY` sẽ ném `std::logic_error`).

### 2. `CongTyBaoHiem` (Context điều phối cấp hệ thống)

- **Quản lý chiến lược mặc định:** Thuộc tính `std::unique_ptr<CongThucPhi> congThucMacDinh_` được khởi tạo mặc định là `THEO_TUOI` thông qua `HopDongFactory::taoCongThucPhi(THEO_TUOI)`.
- **Đổi chiến lược mặc định:** `doiCongThucMacDinh(LoaiCongThucPhi loai)` tạo chiến lược mới từ `HopDongFactory` cho các hợp đồng lập sau đó.
- **Đổi chiến lược cho hợp đồng cụ thể:** `doiCongThucChoHopDong(const std::string& maHD, LoaiCongThucPhi loai)` tìm hợp đồng theo mã, gọi `hd->setCongThucPhi(HopDongFactory::taoCongThucPhi(loai))` và trả về kết quả `hd->tinhPhi()` mới.

---

## 5. Sơ đồ lớp (Mermaid)

```mermaid
classDiagram
    class ThongTinTinhPhi {
        +double phiCoBan
        +int tuoiKhachHang
        +int mucRuiRoNgheNghiep
        +int thoiHanThang
        +double heSoLoaiHopDong
    }

    class CongThucPhi {
        <<abstract>>
        +~CongThucPhi()
        +tinhPhi(thongTin: ThongTinTinhPhi) double*
        +loaiCongThuc() LoaiCongThucPhi*
        +tenCongThuc() string*
        +moTaCongThuc() string*
        +clone() unique_ptr~CongThucPhi~*
    }

    class CongThucTheoTuoi {
        -heSoTuoi(tuoi: int) double
        +tinhPhi(thongTin: ThongTinTinhPhi) double
        +loaiCongThuc() LoaiCongThucPhi
        +tenCongThuc() string
        +moTaCongThuc() string
        +clone() unique_ptr~CongThucPhi~
    }

    class CongThucTheoNgheNghiep {
        -heSoNghe(muc: int) double
        +tinhPhi(thongTin: ThongTinTinhPhi) double
        +loaiCongThuc() LoaiCongThucPhi
        +tenCongThuc() string
        +moTaCongThuc() string
        +clone() unique_ptr~CongThucPhi~
    }

    class CongThucTheoThoiHan {
        -heSoThoiHan(thoiHanThang: int) double
        +tinhPhi(thongTin: ThongTinTinhPhi) double
        +loaiCongThuc() LoaiCongThucPhi
        +tenCongThuc() string
        +moTaCongThuc() string
        +clone() unique_ptr~CongThucPhi~
    }

    class HopDongBaoHiem {
        <<abstract>>
        #unique_ptr~CongThucPhi~ congThucPhi_
        #taoThongTinTinhPhi(heSoLoaiHopDong: double) ThongTinTinhPhi
        +setCongThucPhi(congThucMoi: unique_ptr~CongThucPhi~) void
        +tinhPhi() double*
    }

    class CongTyBaoHiem {
        -unique_ptr~CongThucPhi~ congThucMacDinh_
        +doiCongThucMacDinh(loai: LoaiCongThucPhi) void
        +doiCongThucChoHopDong(maHD: string, loai: LoaiCongThucPhi) double
    }

    CongThucPhi <|-- CongThucTheoTuoi
    CongThucPhi <|-- CongThucTheoNgheNghiep
    CongThucPhi <|-- CongThucTheoThoiHan
    CongThucPhi ..> ThongTinTinhPhi : su dung
    HopDongBaoHiem o--> CongThucPhi : congThucPhi_
    CongTyBaoHiem o--> CongThucPhi : congThucMacDinh_
    CongTyBaoHiem o--> HopDongBaoHiem : quan ly
```
