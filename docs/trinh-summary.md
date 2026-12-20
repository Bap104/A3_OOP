# Tổng hợp phần việc nhánh `Trinh` — Cây Kế Thừa Đa Cấp & Đa Hình

Tài liệu này tổng hợp toàn bộ phần việc thuộc phạm vi nhánh `Trinh` trong dự án **Chủ đề 17: Hệ thống Mô phỏng Bảo hiểm (`A3_OOP`)** sau khi đồng bộ với bản C++17 mới nhất từ nhánh `main`.

> **Nguyên tắc thực hiện:** Không chỉnh sửa bất kỳ tệp nào đã có sẵn trên `main` (`README.md`, `Makefile`, `.gitignore`, `include/*`, `src/*`) để tránh xung đột khi merge; toàn bộ tài liệu và kiểm thử đơn vị của nhánh `Trinh` được bổ sung độc lập trong `docs/` và `tests/`.

---

## 1. Phạm vi kiến trúc phụ trách

| Hạng mục OOP | Tệp mã nguồn tham chiếu trên `main` | Tài liệu chi tiết | Kiểm thử đơn vị |
|---|---|---|---|
| **Cây kế thừa đa cấp (`HopDongBaoHiem`)** | [include/HopDongBaoHiem.h](../include/HopDongBaoHiem.h), [include/BaoHiemNhanTho.h](../include/BaoHiemNhanTho.h), [include/BaoHiemSucKhoe.h](../include/BaoHiemSucKhoe.h), [include/BaoHiemSucKhoeCaoCap.h](../include/BaoHiemSucKhoeCaoCap.h), [include/BaoHiemXeCoGioi.h](../include/BaoHiemXeCoGioi.h) | [docs/inheritance-hierarchy.md](inheritance-hierarchy.md) | [tests/test_inheritance.cpp](../tests/test_inheritance.cpp) |
| **Đa hình & Quy tắc nghiệp vụ 4 lớp con** | [src/HopDongBaoHiem.cpp](../src/HopDongBaoHiem.cpp), [src/BaoHiemNhanTho.cpp](../src/BaoHiemNhanTho.cpp), [src/BaoHiemSucKhoe.cpp](../src/BaoHiemSucKhoe.cpp), [src/BaoHiemSucKhoeCaoCap.cpp](../src/BaoHiemSucKhoeCaoCap.cpp), [src/BaoHiemXeCoGioi.cpp](../src/BaoHiemXeCoGioi.cpp) | [docs/polymorphism-rules.md](polymorphism-rules.md) | [tests/test_polymorphism.cpp](../tests/test_polymorphism.cpp) |

---

## 2. Tóm tắt nội dung đã hoàn thiện

### A. Tài liệu kỹ thuật (`docs/`)

1. **[docs/inheritance-hierarchy.md](inheritance-hierarchy.md)**
   - Trình bày cấu trúc cây kế thừa 2 nhánh từ lớp cơ sở trừu tượng `HopDongBaoHiem`:
     - Nhánh nhân thân đa cấp (3 mức): `HopDongBaoHiem` → `BaoHiemNhanTho` → `BaoHiemSucKhoe` → `BaoHiemSucKhoeCaoCap`.
     - Nhánh tài sản độc lập (1 mức): `HopDongBaoHiem` → `BaoHiemXeCoGioi`.
   - Liệt kê chi tiết thuộc tính bổ sung ở từng tầng, phạm vi truy cập (`protected` / `private`), ràng buộc dữ liệu trong hàm tạo và quy tắc sở hữu `std::unique_ptr<CongThucPhi>`.
   - Minh họa trực quan bằng sơ đồ lớp Mermaid (`classDiagram`).

2. **[docs/polymorphism-rules.md](polymorphism-rules.md)**
   - Tổng hợp bảng so sánh hành vi đa hình của cả 4 lớp con cho 5 phương thức ảo chính: `tinhPhi()`, `mucBoiThuongToiDa()`, `suKienDuocBaoHiem()`, `kiemTraDieuKien(...)` và `thongTinChiTiet()`.
   - Nêu rõ hệ số loại hợp đồng, phụ phí tiền sử bệnh (`+15%` ở Sức khỏe, `+10%` ở Sức khỏe Cao cấp), hệ số bảo lãnh quốc tế (`1.90` vs `1.70`), hệ số theo loại xe (`heSoLoaiXe()`), công thức khấu trừ và ma trận 8 loại sự kiện bảo hiểm.
   - Phân tích luồng kiểm tra điều kiện bồi thường nhiều tầng và các điểm gọi đa hình thực tế trong `CongTyBaoHiem` và `Menu`.

### B. Bộ kiểm thử đơn vị (`tests/`)

1. **[tests/test_inheritance.cpp](../tests/test_inheritance.cpp)**
   - Kiểm chứng cả ở compile-time (`static_assert`) và runtime các tính chất C++17: `std::is_abstract_v<HopDongBaoHiem>`, `std::has_virtual_destructor_v<HopDongBaoHiem>`, chặn sao chép, chuỗi `std::is_base_of_v` qua từng tầng kế thừa và sự tách biệt của nhánh `BaoHiemXeCoGioi`.
   - Kiểm thử khởi tạo hợp lệ, upcasting lên lớp cha và kiểm tra ngoại lệ `std::invalid_argument` / `std::logic_error` với toàn bộ ràng buộc đầu vào ở lớp cơ sở và cả 4 lớp con.

2. **[tests/test_polymorphism.cpp](../tests/test_polymorphism.cpp)**
   - Kiểm thử gọi đa hình qua `HopDongBaoHiem*` và `std::unique_ptr<HopDongBaoHiem>` cho `tinhPhi()`, `mucBoiThuongToiDa()`, `loaiHopDong()`, `suKienDuocBaoHiem()`, `thongTinChiTiet()` và đổi Strategy lúc chạy trên đủ 4 loại hợp đồng.
   - Kiểm thử ma trận `kiemTraDieuKien(...)`: đầy đủ 8 loại sự kiện (hợp lệ/không hợp lệ), biên thời hạn hiệu lực (đúng ngày bắt đầu, trong hạn, đúng ngày kết thúc, trước hạn, sau hạn, ngày không tồn tại trên lịch), hạn mức bằng `0` do khấu trừ và cả 3 trạng thái `DANG_HIEU_LUC` / `HET_HAN` / `DA_HUY`.

---

## 3. Hướng dẫn biên dịch và chạy kiểm thử

Mở terminal tại thư mục gốc `A3_OOP` và liên kết từng tệp test với toàn bộ các tệp `.cpp` trong `src/` (trừ `src/main.cpp` để tránh trùng hàm `main()`).

### Trên Windows (PowerShell với `g++` C++17)

```powershell
$srcFiles = Get-ChildItem src\*.cpp | Where-Object { $_.Name -ne "main.cpp" } | ForEach-Object { $_.FullName }

# 1. Bien dich va chay kiem thu ke thua (test_inheritance.cpp)
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_inheritance.cpp $srcFiles -o test_inheritance.exe
.\test_inheritance.exe

# 2. Bien dich va chay kiem thu da hinh (test_polymorphism.cpp)
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_polymorphism.cpp $srcFiles -o test_polymorphism.exe
.\test_polymorphism.exe

# Don tep nhi phan tam sau khi chay
Remove-Item test_inheritance.exe, test_polymorphism.exe -ErrorAction SilentlyContinue
```

### Trên macOS / Linux (Bash)

```bash
SRC_FILES=$(find src -name '*.cpp' ! -name 'main.cpp')

# 1. Bien dich va chay kiem thu ke thua (test_inheritance.cpp)
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_inheritance.cpp $SRC_FILES -o test_inheritance
./test_inheritance

# 2. Bien dich va chay kiem thu da hinh (test_polymorphism.cpp)
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_polymorphism.cpp $SRC_FILES -o test_polymorphism
./test_polymorphism

# Don tep nhi phan tam sau khi chay
rm -f test_inheritance test_polymorphism
```
