# Cấu trúc Cây Kế Thừa Đa Cấp (`HopDongBaoHiem`)

Tài liệu này mô tả chi tiết thiết kế phân cấp kế thừa cho nhóm lớp hợp đồng bảo hiểm trong dự án **Chủ đề 17: Hệ thống Mô phỏng Bảo hiểm (`A3_OOP` — C++17)**.

- **Phạm vi mã nguồn tham chiếu:**
  - [include/HopDongBaoHiem.h](../include/HopDongBaoHiem.h), [src/HopDongBaoHiem.cpp](../src/HopDongBaoHiem.cpp)
  - [include/BaoHiemNhanTho.h](../include/BaoHiemNhanTho.h), [src/BaoHiemNhanTho.cpp](../src/BaoHiemNhanTho.cpp)
  - [include/BaoHiemSucKhoe.h](../include/BaoHiemSucKhoe.h), [src/BaoHiemSucKhoe.cpp](../src/BaoHiemSucKhoe.cpp)
  - [include/BaoHiemSucKhoeCaoCap.h](../include/BaoHiemSucKhoeCaoCap.h), [src/BaoHiemSucKhoeCaoCap.cpp](../src/BaoHiemSucKhoeCaoCap.cpp)
  - [include/BaoHiemXeCoGioi.h](../include/BaoHiemXeCoGioi.h), [src/BaoHiemXeCoGioi.cpp](../src/BaoHiemXeCoGioi.cpp)

---

## 1. Tổng quan phân cấp kế thừa

Hệ thống tổ chức các loại hợp đồng theo **hai nhánh chính** xuất phát từ lớp cơ sở trừu tượng `HopDongBaoHiem`:

1. **Nhánh kế thừa đa cấp (3 mức) — Bảo hiểm Con người / Nhân thân:**
   `HopDongBaoHiem` (trừu tượng) → `BaoHiemNhanTho` (mức 1) → `BaoHiemSucKhoe` (mức 2) → `BaoHiemSucKhoeCaoCap` (mức 3)
2. **Nhánh độc lập (1 mức) — Bảo hiểm Tài sản:**
   `HopDongBaoHiem` (trừu tượng) → `BaoHiemXeCoGioi` (mức 1)

```text
HopDongBaoHiem  (Lớp cơ sở trừu tượng)
├── BaoHiemNhanTho               (Mức 1 — bổ sung nguoiThuHuong_)
│   └── BaoHiemSucKhoe           (Mức 2 — bổ sung tyLeChiTra_)
│       └── BaoHiemSucKhoeCaoCap (Mức 3 — cố định tyLeChiTra_ = 1.0, bổ sung baoLanhQuocTe_, hanMucBoSungNgoaiTru_)
└── BaoHiemXeCoGioi              (Mức 1 — nhánh riêng, bổ sung bienSoXe_, loaiXe_, giaTriXe_, mucKhauTru_)
```

### Lý do tổ chức cây kế thừa này
- **Tái sử dụng thuộc tính và logic theo tầng:** Nhóm bảo hiểm con người đều gắn với người thụ hưởng (`nguoiThuHuong_`) và mở rộng dần danh sách sự kiện bảo hiểm từ tầng cha sang tầng con (Tử vong / Thương tật vĩnh viễn → thêm Nằm viện / Phẫu thuật → thêm Điều trị ngoại trú).
- **Tách biệt rõ ràng nhánh tài sản:** `BaoHiemXeCoGioi` không có khái niệm người thụ hưởng hay tỷ lệ chi trả y tế mà gắn với thông tin phương tiện, giá trị xe và mức khấu trừ, nên kế thừa trực tiếp từ `HopDongBaoHiem` thay vì nhánh `BaoHiemNhanTho`.
- **Quản lý đa hình thống nhất:** `CongTyBaoHiem` lưu trữ mọi hợp đồng trong một `std::vector<std::unique_ptr<HopDongBaoHiem>>` duy nhất và hủy tài nguyên an toàn nhờ `virtual ~HopDongBaoHiem() = default;`.

---

## 2. Sơ đồ lớp Mermaid (`classDiagram`)

```mermaid
classDiagram
    class KhachHang {
        -string maKH_
        -string hoTen_
        -int tuoi_
        -string ngheNghiep_
        -int mucRuiRoNgheNghiep_
        -string soDienThoai_
        -bool tienSuBenh_
        +getTuoi() int
        +getMucRuiRoNgheNghiep() int
        +coTienSuBenh() bool
    }

    class CongThucPhi {
        <<abstract>>
        +~CongThucPhi()
        +tinhPhi(thongTin)* double
        +loaiCongThuc()* LoaiCongThucPhi
        +tenCongThuc()* string
        +moTaCongThuc()* string
        +clone()* unique_ptr~CongThucPhi~
    }

    class HopDongBaoHiem {
        <<abstract>>
        #string maHopDong_
        #const KhachHang* khachHang_
        #unique_ptr~CongThucPhi~ congThucPhi_
        #double phiCoBan_
        #double soTienBaoHiem_
        #NgayThang ngayBatDau_
        #int thoiHanThang_
        #TrangThaiHopDong trangThai_
        #taoThongTinTinhPhi(heSoLoaiHopDong) ThongTinTinhPhi
        +~HopDongBaoHiem()
        +setCongThucPhi(congThucMoi) void
        +coTheChuyenTrangThai(trangThaiMoi) bool
        +chuyenTrangThai(trangThaiMoi) void
        +tinhPhi()* double
        +mucBoiThuongToiDa()* double
        +loaiHopDong()* LoaiHopDong
        +suKienDuocBaoHiem()* vector~LoaiSuKien~
        +kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi) bool
        +thongTinChiTiet() string
    }

    class BaoHiemNhanTho {
        #string nguoiThuHuong_
        +getNguoiThuHuong() string
        +tinhPhi() double
        +mucBoiThuongToiDa() double
        +loaiHopDong() LoaiHopDong
        +suKienDuocBaoHiem() vector~LoaiSuKien~
        +kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi) bool
        +thongTinChiTiet() string
    }

    class BaoHiemSucKhoe {
        #double tyLeChiTra_
        +getTyLeChiTra() double
        +tinhPhi() double
        +mucBoiThuongToiDa() double
        +loaiHopDong() LoaiHopDong
        +suKienDuocBaoHiem() vector~LoaiSuKien~
        +kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi) bool
        +thongTinChiTiet() string
    }

    class BaoHiemSucKhoeCaoCap {
        -bool baoLanhQuocTe_
        -double hanMucBoSungNgoaiTru_
        +coBaoLanhQuocTe() bool
        +getHanMucBoSungNgoaiTru() double
        +tinhPhi() double
        +mucBoiThuongToiDa() double
        +loaiHopDong() LoaiHopDong
        +suKienDuocBaoHiem() vector~LoaiSuKien~
        +kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi) bool
        +thongTinChiTiet() string
    }

    class BaoHiemXeCoGioi {
        -string bienSoXe_
        -string loaiXe_
        -double giaTriXe_
        -double mucKhauTru_
        -heSoLoaiXe() double
        +getBienSoXe() string
        +getLoaiXe() string
        +getGiaTriXe() double
        +getMucKhauTru() double
        +tinhPhi() double
        +mucBoiThuongToiDa() double
        +loaiHopDong() LoaiHopDong
        +suKienDuocBaoHiem() vector~LoaiSuKien~
        +kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi) bool
        +thongTinChiTiet() string
    }

    HopDongBaoHiem o-- KhachHang : lien ket khong so huu
    HopDongBaoHiem *-- CongThucPhi : so huu unique_ptr
    HopDongBaoHiem <|-- BaoHiemNhanTho
    BaoHiemNhanTho <|-- BaoHiemSucKhoe
    BaoHiemSucKhoe <|-- BaoHiemSucKhoeCaoCap
    HopDongBaoHiem <|-- BaoHiemXeCoGioi
```

---

## 3. Chi tiết từng tầng trong cây kế thừa

### Tầng 0 (Gốc trừu tượng): `HopDongBaoHiem`
- **Vai trò:** Định nghĩa hợp đồng giao diện chung (interface) và dữ liệu lõi cho mọi hợp đồng bảo hiểm; không thể khởi tạo trực tiếp (`std::is_abstract_v<HopDongBaoHiem> == true`).
- **Quyền sở hữu & an toàn bộ nhớ:**
  - Chặn sao chép (`HopDongBaoHiem(const HopDongBaoHiem&) = delete;`, `operator= = delete;`) vì sở hữu `std::unique_ptr<CongThucPhi>`.
  - Khai báo hàm hủy ảo `virtual ~HopDongBaoHiem() = default;`.
  - Giữ con trỏ `const KhachHang* khachHang_` không sở hữu (vòng đời do `CongTyBaoHiem` quản lý).
- **Thuộc tính cốt lõi (`protected`):**

| Thuộc tính | Kiểu dữ liệu | Ràng buộc trong hàm tạo |
|---|---|---|
| `maHopDong_` | `std::string` | Không được rỗng |
| `khachHang_` | `const KhachHang*` | Khác `nullptr` |
| `congThucPhi_` | `std::unique_ptr<CongThucPhi>` | Khác `nullptr` |
| `phiCoBan_` | `double` | Làm tròn `lamTronTien(...)`, phải `> 0.0` |
| `soTienBaoHiem_` | `double` | Làm tròn `lamTronTien(...)`, phải `> 0.0` |
| `ngayBatDau_` | `NgayThang` | `ngayBatDau_.hopLe() == true` |
| `thoiHanThang_` | `int` | Phải `> 0` |
| `trangThai_` | `TrangThaiHopDong` | Mặc định `DANG_HIEU_LUC` |

- **Phương thức hỗ trợ cho lớp con (`protected`):** `taoThongTinTinhPhi(double heSoLoaiHopDong) const` đóng gói dữ liệu thành `ThongTinTinhPhi` để truyền cho Strategy `congThucPhi_->tinhPhi(...)`.
- **Quy tắc trạng thái & công thức:**
  - `coTheChuyenTrangThai` / `chuyenTrangThai`: chỉ cho phép chuyển một chiều `DANG_HIEU_LUC` → `HET_HAN` hoặc `DA_HUY`.
  - `setCongThucPhi`: ném `std::invalid_argument` nếu `nullptr`, ném `std::logic_error` nếu hợp đồng không ở trạng thái `DANG_HIEU_LUC`.

---

### Tầng 1 (Nhánh Nhân thân): `BaoHiemNhanTho : public HopDongBaoHiem`
- **Hàm tạo:** Chuyển tiếp 7 tham số lõi lên `HopDongBaoHiem(...)` trong member initializer list, khởi tạo thêm `nguoiThuHuong_`.
- **Thuộc tính bổ sung (`protected` — để lớp con tiếp tục kế thừa):**

| Thuộc tính | Kiểu dữ liệu | Ràng buộc | Getter |
|---|---|---|---|
| `nguoiThuHuong_` | `std::string` | Không được rỗng (ném `std::invalid_argument`) | `getNguoiThuHuong()` |

- **Ghi đè (`override`):** Cung cấp cài đặt cụ thể cho 4 hàm thuần ảo và mở rộng `kiemTraDieuKien(...)` (gọi `HopDongBaoHiem::kiemTraDieuKien(...)` trước rồi kiểm tra phạm vi sự kiện) cùng `thongTinChiTiet()` (gọi `HopDongBaoHiem::thongTinChiTiet()` rồi nối dòng `Nguoi thu huong`).

---

### Tầng 2 (Kế thừa từ Nhân thọ): `BaoHiemSucKhoe : public BaoHiemNhanTho`
- **Hàm tạo:** Gọi trực tiếp `BaoHiemNhanTho(...)` trong member initializer list, khởi tạo thêm `tyLeChiTra_` (mặc định `0.80`).
- **Thuộc tính bổ sung (`protected`):**

| Thuộc tính | Kiểu dữ liệu | Mặc định | Ràng buộc | Getter |
|---|---|---|---|---|
| `tyLeChiTra_` | `double` | `0.80` | Trong khoảng `(0.0, 1.0]` (ném `std::invalid_argument` nếu `<= 0.0` hoặc `> 1.0`) | `getTyLeChiTra()` |

- **Tái sử dụng chuỗi kế thừa:**
  - `suKienDuocBaoHiem()` lấy danh sách từ `BaoHiemNhanTho::suKienDuocBaoHiem()` rồi bổ sung `NAM_VIEN` và `PHAU_THUAT`.
  - `kiemTraDieuKien(...)` gọi `BaoHiemNhanTho::kiemTraDieuKien(...)` (lúc này `suKienDuocBaoHiem()` được gọi đa hình nên kiểm tra đúng bộ 4 sự kiện của Sức khỏe) rồi kiểm tra thêm `mucBoiThuongToiDa() > 0.0`.
  - `thongTinChiTiet()` gọi `BaoHiemNhanTho::thongTinChiTiet()` rồi nối thêm `Ty le chi tra`.

---

### Tầng 3 (Kế thừa từ Sức khỏe): `BaoHiemSucKhoeCaoCap : public BaoHiemSucKhoe`
- **Hàm tạo:** Gọi `BaoHiemSucKhoe(..., /*tyLeChiTra=*/1.0)` — luôn cố định tỷ lệ chi trả gốc ở mức `100%` (`1.0`), sau đó khởi tạo 2 thuộc tính riêng ở vùng `private`.
- **Thuộc tính bổ sung (`private` — tầng lá):**

| Thuộc tính | Kiểu dữ liệu | Ràng buộc | Getter |
|---|---|---|---|
| `baoLanhQuocTe_` | `bool` | Giá trị `true`/`false` (ảnh hưởng hệ số phí `1.90` vs `1.70`) | `coBaoLanhQuocTe()` |
| `hanMucBoSungNgoaiTru_` | `double` | Làm tròn `lamTronTien(...)`, phải `>= 0.0` (ném `std::invalid_argument` nếu âm) | `getHanMucBoSungNgoaiTru()` |

- **Tái sử dụng chuỗi kế thừa:**
  - `mucBoiThuongToiDa()` gọi `BaoHiemSucKhoe::mucBoiThuongToiDa()` (với `tyLeChiTra_ == 1.0`, tức `soTienBaoHiem_`) rồi cộng thêm `hanMucBoSungNgoaiTru_`.
  - `suKienDuocBaoHiem()` mở rộng từ `BaoHiemSucKhoe::suKienDuocBaoHiem()` bằng cách thêm `DIEU_TRI_NGOAI_TRU`.
  - `thongTinChiTiet()` gọi `BaoHiemSucKhoe::thongTinChiTiet()` rồi nối thêm `Bao lanh QT` và `Bo sung ngoai tru`.

---

### Tầng 1 (Nhánh Tài sản độc lập): `BaoHiemXeCoGioi : public HopDongBaoHiem`
- **Hàm tạo:** Gọi trực tiếp `HopDongBaoHiem(...)` trong member initializer list, khởi tạo 4 thuộc tính phương tiện ở vùng `private`.
- **Thuộc tính bổ sung (`private`):**

| Thuộc tính | Kiểu dữ liệu | Ràng buộc | Getter |
|---|---|---|---|
| `bienSoXe_` | `std::string` | Không được rỗng | `getBienSoXe()` |
| `loaiXe_` | `std::string` | Không được rỗng | `getLoaiXe()` |
| `giaTriXe_` | `double` | Làm tròn `lamTronTien(...)`, phải `> 0.0` | `getGiaTriXe()` |
| `mucKhauTru_` | `double` | Làm tròn `lamTronTien(...)`, phải `>= 0.0` | `getMucKhauTru()` |

- **Phương thức nội bộ (`private`):** `heSoLoaiXe() const` quy đổi tên loại xe không phân biệt hoa thường thành hệ số tính phí (`"may"` → `0.80`, `"tai"` → `1.50`, `"o to"`/`"oto"` → `1.20`, mặc định khác → `1.10`).
- **Tách biệt hoàn toàn với nhánh Nhân thọ:** `std::is_base_of_v<BaoHiemNhanTho, BaoHiemXeCoGioi>` là `false`, trong khi `std::is_base_of_v<HopDongBaoHiem, BaoHiemXeCoGioi>` là `true`.

---

## 4. Bảng tổng hợp thuộc tính tích lũy theo từng tầng

| Lớp | Kế thừa trực tiếp | Thuộc tính bổ sung tại tầng này | Tổng thuộc tính sở hữu/kế thừa | Có thể khởi tạo? |
|---|---|---|---|---|
| `HopDongBaoHiem` | *(Gốc)* | `maHopDong_`, `khachHang_`, `congThucPhi_`, `phiCoBan_`, `soTienBaoHiem_`, `ngayBatDau_`, `thoiHanThang_`, `trangThai_` | 8 | Không (trừu tượng) |
| `BaoHiemNhanTho` | `HopDongBaoHiem` | `nguoiThuHuong_` | 9 | Có |
| `BaoHiemSucKhoe` | `BaoHiemNhanTho` | `tyLeChiTra_` | 10 | Có |
| `BaoHiemSucKhoeCaoCap` | `BaoHiemSucKhoe` | `baoLanhQuocTe_`, `hanMucBoSungNgoaiTru_` | 12 | Có |
| `BaoHiemXeCoGioi` | `HopDongBaoHiem` | `bienSoXe_`, `loaiXe_`, `giaTriXe_`, `mucKhauTru_` | 12 | Có |

> Xem tiếp tài liệu về hành vi đa hình và công thức nghiệp vụ của 4 lớp con tại [docs/polymorphism-rules.md](polymorphism-rules.md).
