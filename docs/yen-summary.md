# Tổng hợp phần việc nhánh `Yen` — Strategy & Factory Pattern

Tài liệu tổng hợp toàn bộ phần việc thuộc phạm vi nhánh `Yen` trong dự án **Chủ đề 17: Hệ thống Mô phỏng Bảo hiểm (`A3_OOP`)** sau khi đồng bộ từ bản C++17 trên nhánh `main`.

> **Nguyên tắc thực hiện:** Không chỉnh sửa bất kỳ file nào có sẵn trên `main` (`README.md`, `Makefile`, `.gitignore`, `include/*`, `src/*`); toàn bộ tài liệu và kiểm thử đơn vị của nhánh `Yen` được bổ sung độc lập trong `docs/` và `tests/`.

---

## 1. Phạm vi kiến trúc phụ trách

| Mẫu thiết kế | Tệp mã nguồn tham chiếu trên `main` | Tài liệu chi tiết | Kiểm thử đơn vị |
|---|---|---|---|
| **Strategy Pattern** | [include/CongThucPhi.h](../include/CongThucPhi.h), [src/CongThucPhi.cpp](../src/CongThucPhi.cpp) | [docs/strategy-pattern.md](strategy-pattern.md) | [tests/test_strategy.cpp](../tests/test_strategy.cpp) |
| **Factory Pattern** | [include/HopDongFactory.h](../include/HopDongFactory.h), [src/HopDongFactory.cpp](../src/HopDongFactory.cpp) | [docs/factory-pattern.md](factory-pattern.md) | [tests/test_factory.cpp](../tests/test_factory.cpp) |

---

## 2. Tóm tắt nội dung đã hoàn thiện

### A. Tài liệu kỹ thuật

1. **[docs/strategy-pattern.md](strategy-pattern.md)**
   - Phân tích giao diện `CongThucPhi` và 3 chiến lược cụ thể: `CongThucTheoTuoi`, `CongThucTheoNgheNghiep`, `CongThucTheoThoiHan`.
   - Tổng hợp đầy đủ bảng hệ số theo tuổi, mức rủi ro nghề nghiệp, thời hạn hợp đồng và hệ số loại hợp đồng kèm phụ phí / làm tròn VND (`lamTronTien`).
   - Trình bày vai trò Context của `HopDongBaoHiem` (quản lý `std::unique_ptr<CongThucPhi>`, đổi chiến lược khi hợp đồng đang hiệu lực) và `CongTyBaoHiem` (`doiCongThucMacDinh`, `doiCongThucChoHopDong`).
   - Bổ sung sơ đồ lớp Mermaid (`classDiagram`).

2. **[docs/factory-pattern.md](factory-pattern.md)**
   - Phân tích hai phương thức tĩnh `HopDongFactory::taoHopDong` và `HopDongFactory::taoCongThucPhi`.
   - Mô tả chi tiết từng trường của `ThongTinTaoHopDong` cùng giá trị mặc định và ràng buộc kiểm tra đầu vào.
   - Trình bày luồng khởi tạo cho cả 4 loại hợp đồng (`NHAN_THO`, `SUC_KHOE`, `SUC_KHOE_CAO_CAP`, `XE_CO_GIOI`) và xử lý ngoại lệ `std::invalid_argument`.
   - Bổ sung sơ đồ lớp (`classDiagram`) và sơ đồ trình tự (`sequenceDiagram`) bằng Mermaid.

### B. Bộ kiểm thử đơn vị (`tests/`)

1. **[tests/test_strategy.cpp](../tests/test_strategy.cpp)**
   - Kiểm tra đầy đủ mọi ngưỡng hệ số của `CongThucTheoTuoi` (`<18`, `18–35`, `36–50`, `51–65`, `>65`), `CongThucTheoNgheNghiep` (mức `1`, `2`, `3`, mặc định) và `CongThucTheoThoiHan` (`<=12`, `13–36`, `37–60`, `>60` tháng).
   - Kiểm tra `clone()` tạo bản sao độc lập với kết quả tính phí giống hệt bản gốc.
   - Kiểm tra đổi công thức tính phí runtime qua `CongTyBaoHiem::doiCongThucChoHopDong`, `HopDongBaoHiem::setCongThucPhi`, `CongTyBaoHiem::doiCongThucMacDinh` và kiểm tra ném ngoại lệ khi truyền `nullptr` hoặc đổi công thức trên hợp đồng `DA_HUY`.

2. **[tests/test_factory.cpp](../tests/test_factory.cpp)**
   - Kiểm tra `HopDongFactory::taoCongThucPhi` cho `THEO_TUOI`, `THEO_NGHE_NGHIEP`, `THEO_THOI_HAN` và ném `std::invalid_argument` với enum không hợp lệ.
   - Kiểm tra `HopDongFactory::taoHopDong` trả về đúng kiểu đa hình (`BaoHiemNhanTho`, `BaoHiemSucKhoe`, `BaoHiemSucKhoeCaoCap`, `BaoHiemXeCoGioi`), đúng phí bảo hiểm và hạn mức bồi thường tối đa.
   - Kiểm tra các ca dữ liệu không hợp lệ (loại hợp đồng sai, mã rỗng, `khachHang == nullptr`, `congThucPhi == nullptr`, `phiCoBan <= 0`, `soTienBaoHiem <= 0`, ngày `29/02/2025`, thời hạn `<= 0`, thiếu `nguoiThuHuong`, `tyLeChiTra` ngoài `(0, 1]`, `hanMucBoSungNgoaiTru < 0`, thiếu `bienSoXe`, `giaTriXe <= 0`, `mucKhauTru < 0`).

---

## 3. Hướng dẫn biên dịch và chạy kiểm thử

Mở terminal tại thư mục gốc `A3_OOP` và liên kết tệp test với toàn bộ tệp `.cpp` trong `src/` (trừ `src/main.cpp` để tránh trùng hàm `main()`).

### Trên Windows (PowerShell với `g++` C++17)

```powershell
$srcFiles = Get-ChildItem src\*.cpp | Where-Object { $_.Name -ne "main.cpp" } | ForEach-Object { $_.FullName }

# 1. Bien dich va chay kiem thu Strategy
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_strategy.cpp $srcFiles -o test_strategy.exe
.\test_strategy.exe

# 2. Bien dich va chay kiem thu Factory
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_factory.cpp $srcFiles -o test_factory.exe
.\test_factory.exe
```

*(Lưu ý: nếu máy dùng bản TDM-GCC cũ như Dev-C++ 5.11 GCC 4.9.2 chưa hỗ trợ cờ `-std=c++17`, có thể thay tạm bằng `-std=c++14` để biên dịch chạy test trên máy cục bộ.)*

### Trên macOS / Linux (Bash)

```bash
SRC_FILES=$(find src -name '*.cpp' ! -name 'main.cpp')

# 1. Bien dich va chay kiem thu Strategy
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_strategy.cpp $SRC_FILES -o test_strategy
./test_strategy

# 2. Bien dich va chay kiem thu Factory
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_factory.cpp $SRC_FILES -o test_factory
./test_factory
```

Sau khi chạy xong, có thể xóa các tệp thực thi tạm (`test_strategy.exe`, `test_factory.exe` hoặc `test_strategy`, `test_factory`) trước khi commit/push nếu không muốn giữ tệp nhị phân trong thư mục làm việc.
