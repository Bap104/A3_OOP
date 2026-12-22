#include "BaoHiemNhanTho.h"
#include "BaoHiemSucKhoe.h"
#include "BaoHiemSucKhoeCaoCap.h"
#include "BaoHiemXeCoGioi.h"
#include "Common.h"
#include "CongThucPhi.h"
#include "HopDongBaoHiem.h"
#include "KhachHang.h"
#include "NgayThang.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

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

std::vector<std::unique_ptr<HopDongBaoHiem>> taoBo4HopDong(
    const KhachHang& kh,
    const NgayThang& ngayBD,
    int thoiHanThang) {
    std::vector<std::unique_ptr<HopDongBaoHiem>> ds;
    ds.push_back(std::make_unique<BaoHiemNhanTho>(
        "HD-NT", &kh, std::make_unique<CongThucTheoTuoi>(),
        10000000.0, 500000000.0, ngayBD, thoiHanThang, "Nguoi Thu Huong 1"));
    ds.push_back(std::make_unique<BaoHiemSucKhoe>(
        "HD-SK", &kh, std::make_unique<CongThucTheoTuoi>(),
        10000000.0, 200000000.0, ngayBD, thoiHanThang, "Nguoi Thu Huong 2", 0.80));
    ds.push_back(std::make_unique<BaoHiemSucKhoeCaoCap>(
        "HD-SKCC", &kh, std::make_unique<CongThucTheoTuoi>(),
        10000000.0, 300000000.0, ngayBD, thoiHanThang, "Nguoi Thu Huong 3", true, 50000000.0));
    ds.push_back(std::make_unique<BaoHiemXeCoGioi>(
        "HD-XE", &kh, std::make_unique<CongThucTheoTuoi>(),
        10000000.0, 400000000.0, ngayBD, thoiHanThang, "51A-12345", "O to con", 500000000.0, 5000000.0));
    return ds;
}

LoaiSuKien suKienHopLeTieuBieu(LoaiHopDong loai) {
    switch (loai) {
        case NHAN_THO: return TU_VONG;
        case SUC_KHOE: return NAM_VIEN;
        case SUC_KHOE_CAO_CAP: return DIEU_TRI_NGOAI_TRU;
        case XE_CO_GIOI: return TAI_NAN_GIAO_THONG;
    }
    return TU_VONG;
}

void testPolymorphicTinhPhiVaHanMuc() {
    // Khach hang 1: 30 tuoi (heSoTuoi = 1.00), nghe muc 1, khong tien su benh
    KhachHang khKhoe("KH01", "Nguyen Van An", 30, "Ky su", 1, "0901111111", false);
    // Khach hang 2: 42 tuoi (heSoTuoi = 1.25), nghe muc 2, co tien su benh
    KhachHang khBenh("KH02", "Le Thi Binh", 42, "Ky thuat", 2, "0902222222", true);
    NgayThang ngayBD(1, 1, 2026);

    // 1. Goi da hinh tinhPhi() va mucBoiThuongToiDa() qua vector<unique_ptr<HopDongBaoHiem>>
    auto dsKhoe = taoBo4HopDong(khKhoe, ngayBD, 12);
    const std::vector<LoaiHopDong> expectedLoai = {
        NHAN_THO, SUC_KHOE, SUC_KHOE_CAO_CAP, XE_CO_GIOI
    };
    // Phi mong doi (phiCoBan = 10M, heSoTuoi = 1.0, thoiHan = 12t):
    // - NhanTho: 10M * 1.20 = 12M
    // - SucKhoe: 10M * 1.35 = 13.5M
    // - SucKhoeCaoCap (baoLanhQT=true): 10M * 1.90 = 19M
    // - XeCoGioi (O to con -> 1.20): 10M * 1.15 * 1.20 = 13.8M
    const std::vector<double> expectedPhi = {
        12000000.0, 13500000.0, 19000000.0, 13800000.0
    };
    const std::vector<double> expectedHanMuc = {
        500000000.0, 160000000.0, 350000000.0, 395000000.0
    };

    for (std::size_t i = 0; i < dsKhoe.size(); ++i) {
        HopDongBaoHiem* hd = dsKhoe[i].get();
        check(hd->loaiHopDong() == expectedLoai[i],
              "Da hinh loaiHopDong() cho " + hd->getMaHopDong());
        check(ganBang(hd->tinhPhi(), expectedPhi[i]),
              "Da hinh tinhPhi() cho " + hd->getMaHopDong());
        check(ganBang(hd->mucBoiThuongToiDa(), expectedHanMuc[i]),
              "Da hinh mucBoiThuongToiDa() cho " + hd->getMaHopDong());
    }

    // 2. Kiem tra phu phi tien su benh va bao lanh quoc te qua unique_ptr<HopDongBaoHiem>
    std::unique_ptr<HopDongBaoHiem> ntBenh = std::make_unique<BaoHiemNhanTho>(
        "HD-NT-B", &khBenh, std::make_unique<CongThucTheoTuoi>(),
        10000000.0, 400000000.0, ngayBD, 12, "Nguoi A");
    check(ganBang(ntBenh->tinhPhi(), 15000000.0),
          "NhanTho khong cong phu phi benh: 10M * 1.20 * 1.25 = 15M");

    std::unique_ptr<HopDongBaoHiem> skBenh = std::make_unique<BaoHiemSucKhoe>(
        "HD-SK-B", &khBenh, std::make_unique<CongThucTheoTuoi>(),
        10000000.0, 200000000.0, ngayBD, 12, "Nguoi B", 0.75);
    check(ganBang(skBenh->tinhPhi(), 19406250.0),
          "SucKhoe co tien su benh (+15%): 10M * 1.35 * 1.25 * 1.15 = 19,406,250");
    check(ganBang(skBenh->mucBoiThuongToiDa(), 150000000.0),
          "SucKhoe tyLeChiTra 0.75: 200M * 0.75 = 150M");

    std::unique_ptr<HopDongBaoHiem> skccKhongQT = std::make_unique<BaoHiemSucKhoeCaoCap>(
        "HD-CC-NOQT", &khKhoe, std::make_unique<CongThucTheoTuoi>(),
        10000000.0, 300000000.0, ngayBD, 12, "Nguoi C", false, 40000000.0);
    check(ganBang(skccKhongQT->tinhPhi(), 17000000.0),
          "SucKhoeCaoCap khong bao lanh QT (he so 1.70): 17M");
    check(ganBang(skccKhongQT->mucBoiThuongToiDa(), 340000000.0),
          "SucKhoeCaoCap han muc: 300M + 40M = 340M");

    std::unique_ptr<HopDongBaoHiem> skccBenhQT = std::make_unique<BaoHiemSucKhoeCaoCap>(
        "HD-CC-BQT", &khBenh, std::make_unique<CongThucTheoTuoi>(),
        10000000.0, 300000000.0, ngayBD, 12, "Nguoi D", true, 80000000.0);
    check(ganBang(skccBenhQT->tinhPhi(), 26125000.0),
          "SucKhoeCaoCap co QT + tien su benh (+10%): 10M * 1.90 * 1.25 * 1.10 = 26,125,000");
    check(ganBang(skccBenhQT->mucBoiThuongToiDa(), 380000000.0),
          "SucKhoeCaoCap han muc: 300M + 80M = 380M");

    // 3. Kiem tra heSoLoaiXe va khau tru trong BaoHiemXeCoGioi qua con tro co so
    std::unique_ptr<HopDongBaoHiem> xeMay = std::make_unique<BaoHiemXeCoGioi>(
        "HD-XM", &khKhoe, std::make_unique<CongThucTheoTuoi>(),
        10000000.0, 40000000.0, ngayBD, 12, "59X1-11111", "Xe may", 35000000.0, 2000000.0);
    check(ganBang(xeMay->tinhPhi(), 9200000.0),
          "XeCoGioi (Xe may -> 0.80): 10M * 1.15 * 0.80 = 9.2M");
    check(ganBang(xeMay->mucBoiThuongToiDa(), 33000000.0),
          "XeCoGioi han muc bi chan theo giaTriXe: min(40M, 35M) - 2M = 33M");

    std::unique_ptr<HopDongBaoHiem> xeTai = std::make_unique<BaoHiemXeCoGioi>(
        "HD-XT", &khKhoe, std::make_unique<CongThucTheoTuoi>(),
        10000000.0, 800000000.0, ngayBD, 12, "51C-22222", "Xe tai", 900000000.0, 15000000.0);
    check(ganBang(xeTai->tinhPhi(), 17250000.0),
          "XeCoGioi (Xe tai -> 1.50): 10M * 1.15 * 1.50 = 17.25M");
    check(ganBang(xeTai->mucBoiThuongToiDa(), 785000000.0),
          "XeCoGioi han muc: min(800M, 900M) - 15M = 785M");

    std::unique_ptr<HopDongBaoHiem> xeKhac = std::make_unique<BaoHiemXeCoGioi>(
        "HD-XK", &khKhoe, std::make_unique<CongThucTheoTuoi>(),
        10000000.0, 50000000.0, ngayBD, 12, "51B-33333", "Xe khach", 40000000.0, 45000000.0);
    check(ganBang(xeKhac->tinhPhi(), 12650000.0),
          "XeCoGioi (loai khac -> 1.10): 10M * 1.15 * 1.10 = 12.65M");
    check(ganBang(xeKhac->mucBoiThuongToiDa(), 0.0),
          "XeCoGioi mucKhauTru >= min(soTienBH, giaTriXe) -> han muc bang 0");

    // 4. Doi Strategy tinh phi runtime qua con tro co so HopDongBaoHiem*
    HopDongBaoHiem* hdNT = dsKhoe[0].get();
    hdNT->setCongThucPhi(std::make_unique<CongThucTheoThoiHan>());
    // Thoi han 12 thang -> heSoThoiHan = 1.10 => 10M * 1.20 * 1.10 = 13.2M
    check(ganBang(hdNT->tinhPhi(), 13200000.0),
          "Da hinh doi Strategy qua HopDongBaoHiem*: NhanTho theo thoi han 12t = 13.2M");
}

void testPolymorphicSuKienVaDieuKien() {
    KhachHang kh("KH03", "Tran Minh Cuong", 32, "Van phong", 1, "0903333333", false);
    NgayThang ngayBD(1, 3, 2026);
    auto ds = taoBo4HopDong(kh, ngayBD, 12); // Hieu luc: 01/03/2026 -> 01/03/2027

    NgayThang ngayTrongHan(15, 8, 2026);
    NgayThang ngayBienDau(1, 3, 2026);
    NgayThang ngayBienCuoi(1, 3, 2027);
    NgayThang ngayTruocHan(28, 2, 2026);
    NgayThang ngaySauHan(2, 3, 2027);
    NgayThang ngayKhongHopLe(29, 2, 2025);

    const std::vector<LoaiSuKien> tatCaSuKien = {
        TU_VONG, THUONG_TAT_VINH_VIEN, NAM_VIEN, PHAU_THUAT,
        DIEU_TRI_NGOAI_TRU, TAI_NAN_GIAO_THONG, MAT_CAP_XE, THIEN_TAI_XE
    };

    // Ma tran ky vong su kien cho tung hop dong:
    // 0: NhanTho -> TU_VONG, THUONG_TAT_VINH_VIEN
    // 1: SucKhoe -> + NAM_VIEN, PHAU_THUAT
    // 2: SucKhoeCaoCap -> + DIEU_TRI_NGOAI_TRU
    // 3: XeCoGioi -> TAI_NAN_GIAO_THONG, MAT_CAP_XE, THIEN_TAI_XE
    const std::size_t expectedCounts[4] = {2, 4, 5, 3};

    for (std::size_t i = 0; i < ds.size(); ++i) {
        HopDongBaoHiem* hd = ds[i].get();
        std::vector<LoaiSuKien> dsSuKienHD = hd->suKienDuocBaoHiem();
        check(dsSuKienHD.size() == expectedCounts[i],
              "So luong su kien bao hiem cho " + hd->getMaHopDong());

        // Kiem tra tat ca 8 loai su kien trong han hieu luc
        for (LoaiSuKien sk : tatCaSuKien) {
            bool kyVong = suKienThuocDanhSach(sk, dsSuKienHD);
            std::string lyDo;
            bool ketQua = hd->kiemTraDieuKien(sk, ngayTrongHan, lyDo);
            check(ketQua == kyVong,
                  "kiemTraDieuKien(" + hd->getMaHopDong() + ", " + tenLoaiSuKien(sk) + ")");
            if (kyVong) {
                check(lyDo.empty(), "Hop le thi lyDoTuChoi phai rong (" + hd->getMaHopDong() + ")");
            } else {
                check(!lyDo.empty(), "Tu choi thi lyDoTuChoi khong duoc rong (" + hd->getMaHopDong() + ")");
            }
        }

        // Kiem tra bien thoi han hieu luc (bien dau, bien cuoi, truoc han, sau han, ngay sai)
        LoaiSuKien skHopLe = suKienHopLeTieuBieu(hd->loaiHopDong());
        std::string lyDo;

        check(hd->kiemTraDieuKien(skHopLe, ngayBienDau, lyDo) && lyDo.empty(),
              "Chap nhan dung ngay bat dau hieu luc (" + hd->getMaHopDong() + ")");
        check(hd->kiemTraDieuKien(skHopLe, ngayBienCuoi, lyDo) && lyDo.empty(),
              "Chap nhan dung ngay ket thuc hieu luc (" + hd->getMaHopDong() + ")");

        check(!hd->kiemTraDieuKien(skHopLe, ngayTruocHan, lyDo) && !lyDo.empty(),
              "Tu choi ngay truoc hieu luc (" + hd->getMaHopDong() + ")");
        check(!hd->kiemTraDieuKien(skHopLe, ngaySauHan, lyDo) && !lyDo.empty(),
              "Tu choi ngay sau hieu luc (" + hd->getMaHopDong() + ")");
        check(!hd->kiemTraDieuKien(skHopLe, ngayKhongHopLe, lyDo) && !lyDo.empty(),
              "Tu choi ngay khong ton tai tren lich (" + hd->getMaHopDong() + ")");
    }

    // Kiem tra tu choi khi XeCoGioi co mucKhauTru >= min(soTienBH, giaTriXe)
    std::unique_ptr<HopDongBaoHiem> hdXeHanMuc0 = std::make_unique<BaoHiemXeCoGioi>(
        "HD-XE-0", &kh, std::make_unique<CongThucTheoTuoi>(),
        5000000.0, 30000000.0, ngayBD, 12, "59A-00000", "Xe may", 25000000.0, 25000000.0);
    std::string lyDoXe0;
    check(!hdXeHanMuc0->kiemTraDieuKien(TAI_NAN_GIAO_THONG, ngayTrongHan, lyDoXe0),
          "XeCoGioi han muc bang 0 phai bi tu choi boi thuong");
    check(lyDoXe0.find("bang 0") != std::string::npos,
          "Ly do tu choi cua XeCoGioi han muc 0 neu ro nguyen nhan");
}

void testPolymorphicTrangThaiVaThongTinChiTiet() {
    KhachHang kh("KH04", "Pham Thi Dung", 29, "Ke toan", 1, "0904444444", false);
    NgayThang ngayBD(10, 4, 2026);
    NgayThang ngaySuKien(20, 6, 2026);

    // 1. Kiem tra thongTinChiTiet() da hinh va chuyen sang HET_HAN tren du 4 loai HD
    auto dsHetHan = taoBo4HopDong(kh, ngayBD, 12);
    const std::string expectedSnippets[4] = {
        "Nguoi thu huong:",
        "Ty le chi tra  :",
        "Bao lanh QT    :",
        "Bien so xe     :"
    };

    for (std::size_t i = 0; i < dsHetHan.size(); ++i) {
        HopDongBaoHiem* hd = dsHetHan[i].get();
        std::string chiTiet = hd->thongTinChiTiet();
        check(chiTiet.find(expectedSnippets[i]) != std::string::npos,
              "Da hinh thongTinChiTiet() chua thong tin dac thu cho " + hd->getMaHopDong());

        LoaiSuKien sk = suKienHopLeTieuBieu(hd->loaiHopDong());
        std::string lyDo;
        check(hd->kiemTraDieuKien(sk, ngaySuKien, lyDo),
              "Trang thai DANG_HIEU_LUC cho phep boi thuong (" + hd->getMaHopDong() + ")");

        hd->chuyenTrangThai(HET_HAN);
        check(!hd->kiemTraDieuKien(sk, ngaySuKien, lyDo),
              "Trang thai HET_HAN tu choi boi thuong (" + hd->getMaHopDong() + ")");
        check(lyDo.find("Het han") != std::string::npos,
              "Ly do tu choi neu trang thai Het han (" + hd->getMaHopDong() + ")");
    }

    // 2. Kiem tra chuyen sang DA_HUY tren du 4 loai HD
    auto dsDaHuy = taoBo4HopDong(kh, ngayBD, 12);
    for (const auto& ptr : dsDaHuy) {
        HopDongBaoHiem* hd = ptr.get();
        LoaiSuKien sk = suKienHopLeTieuBieu(hd->loaiHopDong());
        std::string lyDo;

        hd->chuyenTrangThai(DA_HUY);
        check(!hd->kiemTraDieuKien(sk, ngaySuKien, lyDo),
              "Trang thai DA_HUY tu choi boi thuong (" + hd->getMaHopDong() + ")");
        check(lyDo.find("Da huy") != std::string::npos,
              "Ly do tu choi neu trang thai Da huy (" + hd->getMaHopDong() + ")");
    }
}

} // namespace

int main() {
    testPolymorphicTinhPhiVaHanMuc();
    testPolymorphicSuKienVaDieuKien();
    testPolymorphicTrangThaiVaThongTinChiTiet();

    std::cout << "Ket qua test_polymorphism: " << gPassed << " pass, " << gFailed << " fail.\n";
    return (gFailed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
