#include "BaoHiemNhanTho.h"
#include "BaoHiemSucKhoe.h"
#include "BaoHiemSucKhoeCaoCap.h"
#include "BaoHiemXeCoGioi.h"
#include "CongThucPhi.h"
#include "HopDongBaoHiem.h"
#include "KhachHang.h"
#include "NgayThang.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace {

int gPassed = 0;
int gFailed = 0;

void check(bool condition, const std::string& message) {
    if (condition) {
        ++gPassed;
    } else {
        ++gFailed;
        std::cerr << "[FAIL] " << message << "\n";
    }
}

bool ganBang(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) <= eps;
}

template <typename ExceptionType, typename Func>
void checkThrows(Func fn, const std::string& message) {
    try {
        fn();
        ++gFailed;
        std::cerr << "[FAIL] " << message << " (khong nem ngoai le nhu mong doi)\n";
    } catch (const ExceptionType&) {
        ++gPassed;
    } catch (const std::exception& ex) {
        ++gFailed;
        std::cerr << "[FAIL] " << message << " (nem sai loai ngoai le: " << ex.what() << ")\n";
    }
}

// Kiem tra tinh truu tuong va quan he ke thua tai thoi diem bien dich (C++17)
static_assert(std::is_abstract_v<HopDongBaoHiem>,
              "HopDongBaoHiem phai la lop co so truu tuong.");
static_assert(!std::is_abstract_v<BaoHiemNhanTho>,
              "BaoHiemNhanTho phai la lop cu the.");
static_assert(!std::is_abstract_v<BaoHiemSucKhoe>,
              "BaoHiemSucKhoe phai la lop cu the.");
static_assert(!std::is_abstract_v<BaoHiemSucKhoeCaoCap>,
              "BaoHiemSucKhoeCaoCap phai la lop cu the.");
static_assert(!std::is_abstract_v<BaoHiemXeCoGioi>,
              "BaoHiemXeCoGioi phai la lop cu the.");

static_assert(std::has_virtual_destructor_v<HopDongBaoHiem>,
              "HopDongBaoHiem phai co ham huy ao.");
static_assert(!std::is_copy_constructible_v<HopDongBaoHiem>,
              "HopDongBaoHiem khong duoc phep sao chep.");
static_assert(!std::is_copy_assignable_v<HopDongBaoHiem>,
              "HopDongBaoHiem khong duoc phep gan sao chep.");

// Chuoi ke thua da cap: HopDongBaoHiem -> BaoHiemNhanTho -> BaoHiemSucKhoe -> BaoHiemSucKhoeCaoCap
static_assert(std::is_base_of_v<HopDongBaoHiem, BaoHiemNhanTho>,
              "BaoHiemNhanTho phai ke thua HopDongBaoHiem.");
static_assert(std::is_base_of_v<HopDongBaoHiem, BaoHiemSucKhoe>,
              "BaoHiemSucKhoe phai ke thua gian tiep HopDongBaoHiem.");
static_assert(std::is_base_of_v<HopDongBaoHiem, BaoHiemSucKhoeCaoCap>,
              "BaoHiemSucKhoeCaoCap phai ke thua gian tiep HopDongBaoHiem.");
static_assert(std::is_base_of_v<BaoHiemNhanTho, BaoHiemSucKhoe>,
              "BaoHiemSucKhoe phai ke thua BaoHiemNhanTho.");
static_assert(std::is_base_of_v<BaoHiemNhanTho, BaoHiemSucKhoeCaoCap>,
              "BaoHiemSucKhoeCaoCap phai ke thua gian tiep BaoHiemNhanTho.");
static_assert(std::is_base_of_v<BaoHiemSucKhoe, BaoHiemSucKhoeCaoCap>,
              "BaoHiemSucKhoeCaoCap phai ke thua BaoHiemSucKhoe.");

// Nhanh doc lap: HopDongBaoHiem -> BaoHiemXeCoGioi
static_assert(std::is_base_of_v<HopDongBaoHiem, BaoHiemXeCoGioi>,
              "BaoHiemXeCoGioi phai ke thua HopDongBaoHiem.");
static_assert(!std::is_base_of_v<BaoHiemNhanTho, BaoHiemXeCoGioi>,
              "BaoHiemXeCoGioi khong duoc ke thua BaoHiemNhanTho.");
static_assert(!std::is_base_of_v<BaoHiemSucKhoe, BaoHiemXeCoGioi>,
              "BaoHiemXeCoGioi khong duoc ke thua BaoHiemSucKhoe.");
static_assert(!std::is_base_of_v<BaoHiemSucKhoeCaoCap, BaoHiemXeCoGioi>,
              "BaoHiemXeCoGioi khong duoc ke thua BaoHiemSucKhoeCaoCap.");
static_assert(!std::is_base_of_v<BaoHiemXeCoGioi, BaoHiemNhanTho>,
              "BaoHiemNhanTho khong duoc ke thua BaoHiemXeCoGioi.");
static_assert(!std::is_base_of_v<BaoHiemSucKhoe, BaoHiemNhanTho>,
              "Quan he ke thua khong duoc dao chieu giua NhanTho va SucKhoe.");
static_assert(!std::is_base_of_v<BaoHiemSucKhoeCaoCap, BaoHiemSucKhoe>,
              "Quan he ke thua khong duoc dao chieu giua SucKhoe va SucKhoeCaoCap.");

void testTypeTraitsRuntime() {
    check(std::is_abstract_v<HopDongBaoHiem>, "Runtime trait: HopDongBaoHiem la lop truu tuong");
    check(!std::is_abstract_v<BaoHiemNhanTho>, "Runtime trait: BaoHiemNhanTho khong truu tuong");
    check(!std::is_abstract_v<BaoHiemSucKhoe>, "Runtime trait: BaoHiemSucKhoe khong truu tuong");
    check(!std::is_abstract_v<BaoHiemSucKhoeCaoCap>, "Runtime trait: BaoHiemSucKhoeCaoCap khong truu tuong");
    check(!std::is_abstract_v<BaoHiemXeCoGioi>, "Runtime trait: BaoHiemXeCoGioi khong truu tuong");

    check(std::is_base_of_v<HopDongBaoHiem, BaoHiemNhanTho>, "Trait: HopDongBaoHiem -> BaoHiemNhanTho");
    check(std::is_base_of_v<BaoHiemNhanTho, BaoHiemSucKhoe>, "Trait: BaoHiemNhanTho -> BaoHiemSucKhoe");
    check(std::is_base_of_v<BaoHiemSucKhoe, BaoHiemSucKhoeCaoCap>, "Trait: BaoHiemSucKhoe -> BaoHiemSucKhoeCaoCap");
    check(std::is_base_of_v<HopDongBaoHiem, BaoHiemSucKhoeCaoCap>, "Trait: HopDongBaoHiem -> BaoHiemSucKhoeCaoCap");
    check(std::is_base_of_v<HopDongBaoHiem, BaoHiemXeCoGioi>, "Trait: HopDongBaoHiem -> BaoHiemXeCoGioi");
    check(!std::is_base_of_v<BaoHiemNhanTho, BaoHiemXeCoGioi>, "Trait: BaoHiemXeCoGioi tach khoi nhanh NhanTho");
}

void testValidInitializationAndUpcasting() {
    KhachHang kh("KH001", "Le Thi Tu Trinh", 28, "Ky su phan mem", 1, "0901234567", false);
    NgayThang ngayBD(15, 3, 2026);

    // 1. BaoHiemNhanTho
    BaoHiemNhanTho hdNT(
        "HD001", &kh, std::make_unique<CongThucTheoTuoi>(),
        10000000.0, 500000000.0, ngayBD, 24, "Nguyen Van An");
    const HopDongBaoHiem* baseNT = &hdNT;
    check(baseNT->getMaHopDong() == "HD001", "NhanTho: ma hop dong ke thua chinh xac");
    check(baseNT->getKhachHang() == &kh, "NhanTho: con tro khach hang khop");
    check(ganBang(baseNT->getPhiCoBan(), 10000000.0), "NhanTho: phi co ban khop");
    check(ganBang(baseNT->getSoTienBaoHiem(), 500000000.0), "NhanTho: so tien bao hiem khop");
    check(baseNT->getNgayBatDau() == ngayBD, "NhanTho: ngay bat dau khop");
    check(baseNT->getNgayKetThuc() == NgayThang(15, 3, 2028), "NhanTho: ngay ket thuc cong 24 thang");
    check(baseNT->getTrangThai() == DANG_HIEU_LUC, "NhanTho: trang thai mac dinh DANG_HIEU_LUC");
    check(hdNT.getNguoiThuHuong() == "Nguyen Van An", "NhanTho: nguoi thu huong khop");

    // 2. BaoHiemSucKhoe (mac dinh tyLeChiTra = 0.80 va gia tri tuy chinh)
    BaoHiemSucKhoe hdSKMacDinh(
        "HD002", &kh, std::make_unique<CongThucTheoTuoi>(),
        8000000.0, 200000000.0, ngayBD, 12, "Tran Thi Binh");
    const BaoHiemNhanTho* upNT = &hdSKMacDinh;
    const HopDongBaoHiem* upBaseSK = &hdSKMacDinh;
    check(ganBang(hdSKMacDinh.getTyLeChiTra(), 0.80), "SucKhoe: ty le chi tra mac dinh la 0.80");
    check(upNT->getNguoiThuHuong() == "Tran Thi Binh", "SucKhoe: ke thua nguoi thu huong tu NhanTho");
    check(upBaseSK->getThoiHanThang() == 12, "SucKhoe: upcast len HopDongBaoHiem thanh cong");

    BaoHiemSucKhoe hdSKBien(
        "HD003", &kh, std::make_unique<CongThucTheoThoiHan>(),
        8000000.0, 200000000.0, ngayBD, 12, "Tran Thi Binh", 1.0);
    check(ganBang(hdSKBien.getTyLeChiTra(), 1.0), "SucKhoe: chap nhan bien tyLeChiTra = 1.0");

    // 3. BaoHiemSucKhoeCaoCap (luon co dinh tyLeChiTra = 1.0)
    BaoHiemSucKhoeCaoCap hdSKCC(
        "HD004", &kh, std::make_unique<CongThucTheoNgheNghiep>(),
        15000000.0, 300000000.0, ngayBD, 12, "Pham Minh Chau", true, 50000000.4);
    const BaoHiemSucKhoe* upSK = &hdSKCC;
    const BaoHiemNhanTho* upNT2 = &hdSKCC;
    const HopDongBaoHiem* upBaseCC = &hdSKCC;
    check(ganBang(upSK->getTyLeChiTra(), 1.0), "SucKhoeCaoCap: tyLeChiTra duoc co dinh bang 1.0");
    check(hdSKCC.coBaoLanhQuocTe(), "SucKhoeCaoCap: baoLanhQuocTe = true");
    check(ganBang(hdSKCC.getHanMucBoSungNgoaiTru(), 50000000.0), "SucKhoeCaoCap: hanMucBoSungNgoaiTru lam tron VND");
    check(upNT2->getNguoiThuHuong() == "Pham Minh Chau", "SucKhoeCaoCap: ke thua nguoiThuHuong qua 2 tang");
    check(upBaseCC->getMaHopDong() == "HD004", "SucKhoeCaoCap: upcast len HopDongBaoHiem thanh cong");

    BaoHiemSucKhoeCaoCap hdSKCCKhongBoSung(
        "HD005", &kh, std::make_unique<CongThucTheoTuoi>(),
        15000000.0, 300000000.0, ngayBD, 12, "Pham Minh Chau", false, 0.0);
    check(!hdSKCCKhongBoSung.coBaoLanhQuocTe(), "SucKhoeCaoCap: baoLanhQuocTe = false");
    check(ganBang(hdSKCCKhongBoSung.getHanMucBoSungNgoaiTru(), 0.0), "SucKhoeCaoCap: chap nhan hanMucBoSungNgoaiTru = 0");

    // 4. BaoHiemXeCoGioi
    BaoHiemXeCoGioi hdXe(
        "HD006", &kh, std::make_unique<CongThucTheoTuoi>(),
        6000000.0, 400000000.0, ngayBD, 12, "51A-88888", "O to con", 550000000.0, 5000000.0);
    const HopDongBaoHiem* upBaseXe = &hdXe;
    check(upBaseXe->getMaHopDong() == "HD006", "XeCoGioi: upcast len HopDongBaoHiem thanh cong");
    check(hdXe.getBienSoXe() == "51A-88888", "XeCoGioi: bienSoXe khop");
    check(hdXe.getLoaiXe() == "O to con", "XeCoGioi: loaiXe khop");
    check(ganBang(hdXe.getGiaTriXe(), 550000000.0), "XeCoGioi: giaTriXe khop");
    check(ganBang(hdXe.getMucKhauTru(), 5000000.0), "XeCoGioi: mucKhauTru khop");

    BaoHiemXeCoGioi hdXeKhauTru0(
        "HD007", &kh, std::make_unique<CongThucTheoTuoi>(),
        2000000.0, 30000000.0, ngayBD, 12, "59X1-12345", "Xe may", 35000000.0, 0.0);
    check(ganBang(hdXeKhauTru0.getMucKhauTru(), 0.0), "XeCoGioi: chap nhan mucKhauTru = 0");
}

void testBaseConstructorValidation() {
    KhachHang kh("KH002", "Nguyen Van B", 35, "Giao vien", 1, "0912345678", false);
    NgayThang ngayHopLe(1, 1, 2026);
    NgayThang ngaySaiNhuan(29, 2, 2025);

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemNhanTho hd("", &kh, std::make_unique<CongThucTheoTuoi>(),
                          5000000.0, 100000000.0, ngayHopLe, 12, "Nguoi A");
    }, "Base validation: maHopDong rong phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemNhanTho hd("HD101", nullptr, std::make_unique<CongThucTheoTuoi>(),
                          5000000.0, 100000000.0, ngayHopLe, 12, "Nguoi A");
    }, "Base validation: khachHang == nullptr phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemSucKhoe hd("HD102", &kh, nullptr,
                          5000000.0, 100000000.0, ngayHopLe, 12, "Nguoi A", 0.8);
    }, "Base validation: congThucPhi == nullptr phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemSucKhoe hd("HD103", &kh, std::make_unique<CongThucTheoTuoi>(),
                          0.0, 100000000.0, ngayHopLe, 12, "Nguoi A", 0.8);
    }, "Base validation: phiCoBan == 0 phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemSucKhoeCaoCap hd("HD104", &kh, std::make_unique<CongThucTheoTuoi>(),
                                -1000.0, 100000000.0, ngayHopLe, 12, "Nguoi A", true, 1000000.0);
    }, "Base validation: phiCoBan am phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemSucKhoeCaoCap hd("HD105", &kh, std::make_unique<CongThucTheoTuoi>(),
                                5000000.0, 0.0, ngayHopLe, 12, "Nguoi A", true, 1000000.0);
    }, "Base validation: soTienBaoHiem == 0 phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemXeCoGioi hd("HD106", &kh, std::make_unique<CongThucTheoTuoi>(),
                           5000000.0, 100000000.0, ngaySaiNhuan, 12, "30A-11111", "O to con", 300000000.0, 1000000.0);
    }, "Base validation: ngayBatDau khong hop le (29/02/2025) phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemXeCoGioi hd("HD107", &kh, std::make_unique<CongThucTheoTuoi>(),
                           5000000.0, 100000000.0, ngayHopLe, 0, "30A-11111", "O to con", 300000000.0, 1000000.0);
    }, "Base validation: thoiHanThang <= 0 phai nem invalid_argument");
}

void testSubclassSpecificValidation() {
    KhachHang kh("KH003", "Tran Van C", 40, "Ky thuat vien", 2, "0987654321", true);
    NgayThang ngayHopLe(29, 2, 2024); // Nam nhuan hop le

    // 1. BaoHiemNhanTho
    checkThrows<std::invalid_argument>([&]() {
        BaoHiemNhanTho hd("HD201", &kh, std::make_unique<CongThucTheoTuoi>(),
                          5000000.0, 100000000.0, ngayHopLe, 12, "");
    }, "NhanTho validation: nguoiThuHuong rong phai nem invalid_argument");

    // 2. BaoHiemSucKhoe
    checkThrows<std::invalid_argument>([&]() {
        BaoHiemSucKhoe hd("HD202", &kh, std::make_unique<CongThucTheoTuoi>(),
                          5000000.0, 100000000.0, ngayHopLe, 12, "", 0.80);
    }, "SucKhoe validation: nguoiThuHuong rong (kiem tra tu lop cha) phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemSucKhoe hd("HD203", &kh, std::make_unique<CongThucTheoTuoi>(),
                          5000000.0, 100000000.0, ngayHopLe, 12, "Nguoi B", 0.0);
    }, "SucKhoe validation: tyLeChiTra == 0 phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemSucKhoe hd("HD204", &kh, std::make_unique<CongThucTheoTuoi>(),
                          5000000.0, 100000000.0, ngayHopLe, 12, "Nguoi B", -0.25);
    }, "SucKhoe validation: tyLeChiTra am phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemSucKhoe hd("HD205", &kh, std::make_unique<CongThucTheoTuoi>(),
                          5000000.0, 100000000.0, ngayHopLe, 12, "Nguoi B", 1.05);
    }, "SucKhoe validation: tyLeChiTra > 1.0 phai nem invalid_argument");

    // 3. BaoHiemSucKhoeCaoCap
    checkThrows<std::invalid_argument>([&]() {
        BaoHiemSucKhoeCaoCap hd("HD206", &kh, std::make_unique<CongThucTheoTuoi>(),
                                10000000.0, 200000000.0, ngayHopLe, 12, "", true, 10000000.0);
    }, "SucKhoeCaoCap validation: nguoiThuHuong rong (kiem tra tu NhanTho) phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemSucKhoeCaoCap hd("HD207", &kh, std::make_unique<CongThucTheoTuoi>(),
                                10000000.0, 200000000.0, ngayHopLe, 12, "Nguoi C", false, -1000.0);
    }, "SucKhoeCaoCap validation: hanMucBoSungNgoaiTru am phai nem invalid_argument");

    // 4. BaoHiemXeCoGioi
    checkThrows<std::invalid_argument>([&]() {
        BaoHiemXeCoGioi hd("HD208", &kh, std::make_unique<CongThucTheoTuoi>(),
                           4000000.0, 200000000.0, ngayHopLe, 12, "", "O to con", 300000000.0, 2000000.0);
    }, "XeCoGioi validation: bienSoXe rong phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemXeCoGioi hd("HD209", &kh, std::make_unique<CongThucTheoTuoi>(),
                           4000000.0, 200000000.0, ngayHopLe, 12, "51F-99999", "", 300000000.0, 2000000.0);
    }, "XeCoGioi validation: loaiXe rong phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemXeCoGioi hd("HD210", &kh, std::make_unique<CongThucTheoTuoi>(),
                           4000000.0, 200000000.0, ngayHopLe, 12, "51F-99999", "O to con", 0.0, 2000000.0);
    }, "XeCoGioi validation: giaTriXe <= 0 phai nem invalid_argument");

    checkThrows<std::invalid_argument>([&]() {
        BaoHiemXeCoGioi hd("HD211", &kh, std::make_unique<CongThucTheoTuoi>(),
                           4000000.0, 200000000.0, ngayHopLe, 12, "51F-99999", "O to con", 300000000.0, -500000.0);
    }, "XeCoGioi validation: mucKhauTru am phai nem invalid_argument");
}

void testInheritedStateAndStrategyConstraints() {
    KhachHang kh("KH004", "Pham Thi D", 30, "Nhan vien van phong", 1, "0909090909", false);
    BaoHiemSucKhoeCaoCap hd(
        "HD301", &kh, std::make_unique<CongThucTheoTuoi>(),
        12000000.0, 250000000.0, NgayThang(1, 5, 2026), 12, "Pham Van E", true, 30000000.0);

    checkThrows<std::invalid_argument>([&]() {
        hd.setCongThucPhi(nullptr);
    }, "Base constraint: setCongThucPhi(nullptr) phai nem invalid_argument");

    check(hd.coTheChuyenTrangThai(HET_HAN), "Trang thai: DANG_HIEU_LUC -> HET_HAN hop le");
    check(hd.coTheChuyenTrangThai(DA_HUY), "Trang thai: DANG_HIEU_LUC -> DA_HUY hop le");
    check(!hd.coTheChuyenTrangThai(DANG_HIEU_LUC), "Trang thai: khong the chuyen sang trang thai hien tai");

    hd.chuyenTrangThai(HET_HAN);
    check(hd.getTrangThai() == HET_HAN, "Trang thai: da cap nhat thanh HET_HAN");
    check(!hd.coTheChuyenTrangThai(DANG_HIEU_LUC), "Trang thai: HET_HAN khong the quay lai DANG_HIEU_LUC");
    check(!hd.coTheChuyenTrangThai(DA_HUY), "Trang thai: HET_HAN khong the chuyen sang DA_HUY");

    checkThrows<std::logic_error>([&]() {
        hd.chuyenTrangThai(DANG_HIEU_LUC);
    }, "Trang thai: chuyen nguoc tu HET_HAN phai nem logic_error");

    checkThrows<std::logic_error>([&]() {
        hd.setCongThucPhi(std::make_unique<CongThucTheoThoiHan>());
    }, "Base constraint: khong cho doi cong thuc phi khi hop dong HET_HAN");
}

} // namespace

int main() {
    testTypeTraitsRuntime();
    testValidInitializationAndUpcasting();
    testBaseConstructorValidation();
    testSubclassSpecificValidation();
    testInheritedStateAndStrategyConstraints();

    std::cout << "Ket qua test_inheritance: " << gPassed << " pass, " << gFailed << " fail.\n";
    return (gFailed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
