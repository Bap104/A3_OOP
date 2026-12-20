# Quy Tắc & Hành Vi Đa Hình của 4 Loại Hợp Đồng Bảo Hiểm

Tài liệu này tổng hợp toàn bộ quy tắc ghi đè (`override`) và hành vi đa hình động (*runtime polymorphism*) thông qua con trỏ/tham chiếu lớp cơ sở `HopDongBaoHiem*` hoặc `std::unique_ptr<HopDongBaoHiem>` cho 4 lớp dẫn xuất trong dự án **`A3_OOP`**.

- **Phạm vi mã nguồn tham chiếu:**
  - [include/HopDongBaoHiem.h](../include/HopDongBaoHiem.h), [src/HopDongBaoHiem.cpp](../src/HopDongBaoHiem.cpp)
  - [src/BaoHiemNhanTho.cpp](../src/BaoHiemNhanTho.cpp)
  - [src/BaoHiemSucKhoe.cpp](../src/BaoHiemSucKhoe.cpp)
  - [src/BaoHiemSucKhoeCaoCap.cpp](../src/BaoHiemSucKhoeCaoCap.cpp)
  - [src/BaoHiemXeCoGioi.cpp](../src/BaoHiemXeCoGioi.cpp)
  - [src/CongTyBaoHiem.cpp](../src/CongTyBaoHiem.cpp) (điểm gọi đa hình tại `xetDuyetYeuCau` và `thongKeTaiChinh`)

---

## 1. Bảng so sánh tổng quan 5 phương thức ảo chính

| Phương thức ảo | `BaoHiemNhanTho` | `BaoHiemSucKhoe` | `BaoHiemSucKhoeCaoCap` | `BaoHiemXeCoGioi` |
|---|---|---|---|---|
| **`loaiHopDong()`** | `NHAN_THO` | `SUC_KHOE` | `SUC_KHOE_CAO_CAP` | `XE_CO_GIOI` |
| **`tinhPhi()`** | `lamTron(Strategy(1.20))` | `lamTron(Strategy(1.35) × phuPhiBenh)` (`× 1.15` nếu có tiền sử bệnh) | `lamTron(Strategy(1.70 hoặc 1.90) × phuPhiBenh)` (`× 1.10` nếu có tiền sử bệnh) | `lamTron(Strategy(1.15 × heSoLoaiXe))` |
| **`mucBoiThuongToiDa()`** | `lamTron(soTienBaoHiem)` | `lamTron(soTienBaoHiem × tyLeChiTra)` | `lamTron(soTienBaoHiem + hanMucBoSungNgoaiTru)` *(vì `tyLeChiTra = 1.0`)* | `max(0, lamTron(min(soTienBaoHiem, giaTriXe) - mucKhauTru))` |
| **`suKienDuocBaoHiem()`** | 2 sự kiện: Tử vong, Thương tật vĩnh viễn | 4 sự kiện: Kế thừa Nhân thọ + Nằm viện, Phẫu thuật | 5 sự kiện: Kế thừa Sức khỏe + Điều trị ngoại trú | 3 sự kiện: Tai nạn giao thông, Mất cắp xe, Thiên tai xe |
| **`kiemTraDieuKien(...)`** | Điều kiện gốc (`DANG_HIEU_LUC` + ngày trong hạn) + sự kiện thuộc phạm vi | Gọi `BaoHiemNhanTho::kiemTraDieuKien(...)` + kiểm tra `mucBoiThuongToiDa() > 0` | Ủy quyền `BaoHiemSucKhoe::kiemTraDieuKien(...)` *(tự động dùng danh sách 5 sự kiện qua dispatch động)* | Điều kiện gốc + sự kiện xe + kiểm tra `mucBoiThuongToiDa() > 0` (khấu trừ không nuốt hết hạn mức) |
| **`thongTinChiTiet()`** | Thông tin gốc + `Nguoi thu huong` | Kế thừa Nhân thọ + `Ty le chi tra (%)` | Kế thừa Sức khỏe + `Bao lanh QT`, `Bo sung ngoai tru` | Thông tin gốc + `Bien so xe`, `Loai xe`, `Gia tri xe`, `Muc khau tru` |

---

## 2. Chi tiết quy tắc tính phí (`tinhPhi()`) và hệ số phụ phí

Mỗi lớp con chuẩn bị gói `ThongTinTinhPhi` thông qua hàm `HopDongBaoHiem::taoThongTinTinhPhi(heSoLoaiHopDong)`, ủy quyền cho đối tượng Strategy `congThucPhi_->tinhPhi(...)`, áp dụng phụ phí (nếu có) và cuối cùng làm tròn về đồng VND nguyên bằng `lamTronTien(...)` (`std::round`).

$$\text{Phí cơ sở từ Strategy} = \text{Phí cơ bản} \times \text{Hệ số loại HĐ} \times \text{Hệ số Strategy} \times \frac{\text{Thời hạn (tháng)}}{12}$$

### Bảng hệ số loại hợp đồng và phụ phí

| Loại hợp đồng | Hệ số loại HĐ truyền vào Strategy | Phụ phí bổ sung | Ghi chú |
|---|---|---|---|
| `BaoHiemNhanTho` | `1.20` | Không (`× 1.00`) | Không phụ thuộc `tienSuBenh_` |
| `BaoHiemSucKhoe` | `1.35` | `× 1.15` nếu `khachHang_->coTienSuBenh() == true` | Phụ phí +15% với tiền sử bệnh |
| `BaoHiemSucKhoeCaoCap` | `1.70` (không bảo lãnh QT) / `1.90` (có bảo lãnh QT) | `× 1.10` nếu `khachHang_->coTienSuBenh() == true` | Phụ phí +10% với tiền sử bệnh; tỷ lệ chi trả cố định `100%` |
| `BaoHiemXeCoGioi` | `1.15 × heSoLoaiXe()` | Không (`× 1.00`) | Phụ thuộc chuỗi `loaiXe_` (không phân biệt hoa thường) |

### Quy tắc quy đổi `heSoLoaiXe()` trong `BaoHiemXeCoGioi`

Hàm `BaoHiemXeCoGioi::heSoLoaiXe()` chuyển `loaiXe_` về chữ thường và kiểm tra theo đúng thứ tự ưu tiên sau:

| Điều kiện khớp chuỗi con | `heSoLoaiXe()` | Hệ số tổng `1.15 × heSoLoaiXe()` | Ví dụ đầu vào |
|---|---:|---:|---|
| Chứa `"may"` | `0.80` | `0.920` | `"Xe may"`, `"XE MAY"` |
| Chứa `"tai"` | `1.50` | `1.725` | `"Xe tai"`, `"Xe ban tai"` |
| Chứa `"o to"` hoặc `"oto"` | `1.20` | `1.380` | `"O to con"`, `"Oto 7 cho"` |
| Các giá trị khác | `1.10` | `1.265` | `"Xe khach"`, `"Xe chuyen dung"` |

---

## 3. Chi tiết hạn mức bồi thường tối đa (`mucBoiThuongToiDa()`) và khấu trừ

| Loại hợp đồng | Công thức hạn mức tối đa | Ý nghĩa nghiệp vụ & biên giá trị |
|---|---|---|
| `BaoHiemNhanTho` | $\text{round}(\text{SoTienBaoHiem})$ | Chi trả tối đa 100% mệnh giá hợp đồng. |
| `BaoHiemSucKhoe` | $\text{round}(\text{SoTienBaoHiem} \times \text{tyLeChiTra})$ | Chi trả theo tỷ lệ đồng chi trả (`0 < tyLeChiTra <= 1.0`, mặc định `0.80`). |
| `BaoHiemSucKhoeCaoCap` | $\text{round}(\text{SoTienBaoHiem} \times 1.0 + \text{hanMucBoSungNgoaiTru})$ | Tận dụng `BaoHiemSucKhoe::mucBoiThuongToiDa()` (với `tyLeChiTra = 1.0`) cộng thêm hạn mức ngoại trú (`>= 0`). |
| `BaoHiemXeCoGioi` | $\max\big(0,\; \text{round}(\min(\text{SoTienBaoHiem}, \text{GiaTriXe}) - \text{MucKhauTru})\big)$ | Không bồi thường vượt giá trị thực của xe và luôn trừ `mucKhauTru_`. Nếu `mucKhauTru_ >= min(soTienBaoHiem_, giaTriXe_)`, hạn mức bằng `0` và `kiemTraDieuKien(...)` sẽ từ chối yêu cầu. |

> Khi xét duyệt yêu cầu bồi thường tại `CongTyBaoHiem::xetDuyetYeuCau(...)`, số tiền duyệt thực tế là `std::min(yc->getSoTienYeuCau(), hd->mucBoiThuongToiDa())`.

---

## 4. Ma trận phạm vi sự kiện được bảo hiểm (`suKienDuocBaoHiem()`)

| Sự kiện (`LoaiSuKien`) | `BaoHiemNhanTho` | `BaoHiemSucKhoe` | `BaoHiemSucKhoeCaoCap` | `BaoHiemXeCoGioi` |
|---|:---:|:---:|:---:|:---:|
| `TU_VONG` (1) | Có | Có *(kế thừa)* | Có *(kế thừa)* | Không |
| `THUONG_TAT_VINH_VIEN` (2) | Có | Có *(kế thừa)* | Có *(kế thừa)* | Không |
| `NAM_VIEN` (3) | Không | Có *(bổ sung)* | Có *(kế thừa)* | Không |
| `PHAU_THUAT` (4) | Không | Có *(bổ sung)* | Có *(kế thừa)* | Không |
| `DIEU_TRI_NGOAI_TRU` (5) | Không | Không | Có *(bổ sung)* | Không |
| `TAI_NAN_GIAO_THONG` (6) | Không | Không | Không | Có |
| `MAT_CAP_XE` (7) | Không | Không | Không | Có |
| `THIEN_TAI_XE` (8) | Không | Không | Không | Có |
| **Tổng số sự kiện** | **2** | **4** | **5** | **3** |

---

## 5. Luồng kiểm tra điều kiện bồi thường (`kiemTraDieuKien(...)`)

Tất cả 4 lớp con đều gọi ngược lên `HopDongBaoHiem::kiemTraDieuKien(...)` trước khi kiểm tra quy tắc riêng, tạo thành chuỗi kiểm tra theo thứ tự ưu tiên rõ ràng:

1. **Bước 1 — Trạng thái hợp đồng (`HopDongBaoHiem`):**
   - Chỉ chấp nhận `DANG_HIEU_LUC`.
   - Nếu hợp đồng là `HET_HAN` hoặc `DA_HUY` → trả về `false` và ghi lý do `"Hop dong khong con hieu luc (Trang thai: ...)."`.
2. **Bước 2 — Tính hợp lệ của ngày sự kiện (`HopDongBaoHiem`):**
   - Nếu `!ngaySuKien.hopLe()` (ví dụ `29/02/2025` hoặc `31/04/2026`) → trả về `false`.
3. **Bước 3 — Khoảng thời gian hiệu lực (`HopDongBaoHiem`):**
   - Tính `ngayKetThuc = ngayBatDau_.congThang(thoiHanThang_)`.
   - Chấp nhận khi `ngayBatDau_ <= ngaySuKien <= ngayKetThuc` (bao gồm cả hai đầu mút).
   - Ngoài khoảng này → trả về `false` và ghi lý do nằm ngoài thời hạn hiệu lực.
4. **Bước 4 — Phạm vi sự kiện (`BaoHiemNhanTho` / `BaoHiemXeCoGioi`):**
   - Kiểm tra `suKienThuocDanhSach(loaiSuKien, suKienDuocBaoHiem())`.
   - Do `suKienDuocBaoHiem()` và `loaiHopDong()` là hàm ảo, `BaoHiemSucKhoe` và `BaoHiemSucKhoeCaoCap` khi gọi lại `BaoHiemNhanTho::kiemTraDieuKien(...)` vẫn tự động đối chiếu đúng danh sách sự kiện và tên loại hợp đồng của chính lớp dẫn xuất.
5. **Bước 5 — Điều kiện hạn mức dương (`BaoHiemSucKhoe`, `BaoHiemSucKhoeCaoCap`, `BaoHiemXeCoGioi`):**
   - Kiểm tra `mucBoiThuongToiDa() > 0.0`.
   - Đặc biệt với `BaoHiemXeCoGioi`, nếu `mucKhauTru_ >= min(soTienBaoHiem_, giaTriXe_)` thì hạn mức bằng `0` và yêu cầu bị từ chối với lý do `"Han muc boi thuong toi da bang 0 (muc khau tru lon hon gia tri bao hiem)."`.

---

## 6. Xây dựng chuỗi thông tin chi tiết (`thongTinChiTiet()`)

`HopDongBaoHiem::thongTinChiTiet()` đóng vai trò khung mẫu (Template-like) gọi đa hình trực tiếp tới `loaiHopDong()`, `tinhPhi()`, `mucBoiThuongToiDa()` và `suKienDuocBaoHiem()`, sau đó mỗi tầng con nối thêm thông tin đặc thù của riêng mình:

- **Khung gốc (`HopDongBaoHiem`):** `Ma HD`, `Loai HD`, `Trang thai`, `Khach hang`, `Hieu luc` (ngày bắt đầu → ngày kết thúc, số tháng / số ngày), `Cong thuc`, `Phi co ban`, `Phi thuc thu`, `So tien BH`, `Han muc BT`, `Su kien BH`.
- **`BaoHiemNhanTho`:** `+ Nguoi thu huong`.
- **`BaoHiemSucKhoe`:** `+ Nguoi thu huong` + `Ty le chi tra` (định dạng phần trăm nguyên).
- **`BaoHiemSucKhoeCaoCap`:** `+ Nguoi thu huong` + `Ty le chi tra` (`100%`) + `Bao lanh QT` (`Co`/`Khong`) + `Bo sung ngoai tru`.
- **`BaoHiemXeCoGioi`:** `+ Bien so xe` + `Loai xe` + `Gia tri xe` + `Muc khau tru`.

---

## 7. Ứng dụng đa hình trong toàn hệ thống

Nhờ thiết kế đa hình hoàn chỉnh trên `HopDongBaoHiem`, các tầng quản lý và hiển thị không cần `if`/`switch` hoặc `dynamic_cast` để phân loại hợp đồng:
- `CongTyBaoHiem::xetDuyetYeuCau`: gọi trực tiếp `hd->kiemTraDieuKien(...)` và `hd->mucBoiThuongToiDa()`.
- `CongTyBaoHiem::thongKeTaiChinh`: duyệt `danhSachHopDong_` và gọi trực tiếp `hd->tinhPhi()` cùng `hd->loaiHopDong()`.
- `Menu.cpp::inChiTietHopDongKemYeuCau`: gọi trực tiếp `hd->thongTinChiTiet()`.

> Xem chi tiết cấu trúc cây kế thừa và sơ đồ lớp tại [docs/inheritance-hierarchy.md](inheritance-hierarchy.md), và xem các ca kiểm thử đa hình tại [tests/test_polymorphism.cpp](../tests/test_polymorphism.cpp).
