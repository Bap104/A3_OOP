#include "BaoHiemNhanTho.h"
#include "BaoHiemSucKhoe.h"
#include "BaoHiemSucKhoeCaoCap.h"
#include "BaoHiemXeCoGioi.h"
#include "Common.h"
#include "CongThucPhi.h"
#include "HopDongBaoHiem.h"
#include "HopDongFactory.h"
#include "KhachHang.h"
#include "NgayThang.h"

#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

bool ganBang(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) <= eps;
}

void kiemTra(bool dieuKien, const std::string& moTa) {
    if (!dieuKien) {
        throw std::runtime_error("Test that bai: " + moTa);
    }
}

template <typename ExceptionType, typename Func>
void kiemTraNemNgoaiLe(Func fn, const std::string& moTa) {
    bool daNem = false;
    try {
        fn();
    } catch (const ExceptionType&) {
        daNem = true;
    }
    kiemTra(daNem, moTa);
}

void testTaoCongThucPhi() {
    auto fTuoi = HopDongFactory::taoCongThucPhi(THEO_TUOI);
    kiemTra(fTuoi != nullptr && fTuoi->loaiCongThuc() == THEO_TUOI, "Tao CongThucTheoTuoi");
    kiemTra(dynamic_cast<CongThucTheoTuoi*>(fTuoi.get()) != nullptr, "Dung kieu CongThucTheoTuoi");

    auto fNghe = HopDongFactory::taoCongThucPhi(THEO_NGHE_NGHIEP);
    kiemTra(fNghe != nullptr && fNghe->loaiCongThuc() == THEO_NGHE_NGHIEP, "Tao CongThucTheoNgheNghiep");
    kiemTra(dynamic_cast<CongThucTheoNgheNghiep*>(fNghe.get()) != nullptr, "Dung kieu CongThucTheoNgheNghiep");

    auto fThoiHan = HopDongFactory::taoCongThucPhi(THEO_THOI_HAN);
    kiemTra(fThoiHan != nullptr && fThoiHan->loaiCongThuc() == THEO_THOI_HAN, "Tao CongThucTheoThoiHan");
    kiemTra(dynamic_cast<CongThucTheoThoiHan*>(fThoiHan.get()) != nullptr, "Dung kieu CongThucTheoThoiHan");

    kiemTraNemNgoaiLe<std::invalid_argument>(
        []() {
            HopDongFactory::taoCongThucPhi(static_cast<LoaiCongThucPhi>(99));
        },
        "taoCongThucPhi voi enum khong hop le phai nem std::invalid_argument");
}

void testTaoBonLoaiHopDong() {
    KhachHang khKhoe("KH001", "Tran Hai Yen", 28, "Giao vien", 1, "0912345678", false);
    KhachHang khBenh("KH002", "Le Van B", 45, "Ky su", 2, "0987654321", true);

    // 1. Bao hiem Nhan tho
    ThongTinTaoHopDong infoNT;
    infoNT.maHopDong = "HD001";
    infoNT.loai = NHAN_THO;
    infoNT.phiCoBan = 5000000.0;
    infoNT.soTienBaoHiem = 500000000.0;
    infoNT.ngayBatDau = NgayThang(1, 3, 2026);
    infoNT.thoiHanThang = 12;
    infoNT.nguoiThuHuong = "Tran Van C";

    auto hdNT = HopDongFactory::taoHopDong(infoNT, &khKhoe, HopDongFactory::taoCongThucPhi(THEO_TUOI));
    auto* ntPtr = dynamic_cast<BaoHiemNhanTho*>(hdNT.get());
    kiemTra(ntPtr != nullptr, "taoHopDong(NHAN_THO) tra ve BaoHiemNhanTho");
    kiemTra(hdNT->loaiHopDong() == NHAN_THO, "loaiHopDong() == NHAN_THO");
    kiemTra(ntPtr->getNguoiThuHuong() == "Tran Van C", "Giu dung nguoiThuHuong");
    kiemTra(ganBang(hdNT->tinhPhi(), 6000000.0), "Phi BaoHiemNhanTho = 5M * 1.20 * 1.00 = 6,000,000");
    kiemTra(ganBang(hdNT->mucBoiThuongToiDa(), 500000000.0), "Han muc BaoHiemNhanTho = 500,000,000");

    // 2. Bao hiem Suc khoe (khach hang co tien su benh -> phu phi +15%)
    ThongTinTaoHopDong infoSK;
    infoSK.maHopDong = "HD002";
    infoSK.loai = SUC_KHOE;
    infoSK.phiCoBan = 4000000.0;
    infoSK.soTienBaoHiem = 200000000.0;
    infoSK.ngayBatDau = NgayThang(10, 4, 2026);
    infoSK.thoiHanThang = 12;
    infoSK.nguoiThuHuong = "Le Thi D";
    infoSK.tyLeChiTra = 0.80;

    auto hdSK = HopDongFactory::taoHopDong(infoSK, &khBenh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
    auto* skPtr = dynamic_cast<BaoHiemSucKhoe*>(hdSK.get());
    kiemTra(skPtr != nullptr, "taoHopDong(SUC_KHOE) tra ve BaoHiemSucKhoe");
    kiemTra(hdSK->loaiHopDong() == SUC_KHOE, "loaiHopDong() == SUC_KHOE");
    kiemTra(ganBang(skPtr->getTyLeChiTra(), 0.80), "tyLeChiTra == 0.80");
    // 4,000,000 * 1.35 * 1.25 (tuoi 45) * 1.15 (tien su benh) = 7,762,500
    kiemTra(ganBang(hdSK->tinhPhi(), 7762500.0), "Phi BaoHiemSucKhoe co phu phi tien su benh");
    kiemTra(ganBang(hdSK->mucBoiThuongToiDa(), 160000000.0), "Han muc BaoHiemSucKhoe = 80% * 200M");

    // 3. Bao hiem Suc khoe Cao cap
    ThongTinTaoHopDong infoSKCC;
    infoSKCC.maHopDong = "HD003";
    infoSKCC.loai = SUC_KHOE_CAO_CAP;
    infoSKCC.phiCoBan = 10000000.0;
    infoSKCC.soTienBaoHiem = 1000000000.0;
    infoSKCC.ngayBatDau = NgayThang(1, 5, 2026);
    infoSKCC.thoiHanThang = 12;
    infoSKCC.nguoiThuHuong = "Tran Van E";
    infoSKCC.baoLanhQuocTe = true;
    infoSKCC.hanMucBoSungNgoaiTru = 50000000.0;

    auto hdSKCC = HopDongFactory::taoHopDong(infoSKCC, &khKhoe, HopDongFactory::taoCongThucPhi(THEO_NGHE_NGHIEP));
    auto* skccPtr = dynamic_cast<BaoHiemSucKhoeCaoCap*>(hdSKCC.get());
    kiemTra(skccPtr != nullptr, "taoHopDong(SUC_KHOE_CAO_CAP) tra ve BaoHiemSucKhoeCaoCap");
    kiemTra(hdSKCC->loaiHopDong() == SUC_KHOE_CAO_CAP, "loaiHopDong() == SUC_KHOE_CAO_CAP");
    kiemTra(skccPtr->coBaoLanhQuocTe(), "baoLanhQuocTe == true");
    kiemTra(ganBang(skccPtr->getHanMucBoSungNgoaiTru(), 50000000.0), "hanMucBoSungNgoaiTru == 50M");
    // 10,000,000 * 1.90 * 1.00 = 19,000,000
    kiemTra(ganBang(hdSKCC->tinhPhi(), 19000000.0), "Phi BaoHiemSucKhoeCaoCap bao lanh QT");
    kiemTra(ganBang(hdSKCC->mucBoiThuongToiDa(), 1050000000.0), "Han muc = 1,000M + 50M");

    // 4. Bao hiem Xe co gioi
    ThongTinTaoHopDong infoXe;
    infoXe.maHopDong = "HD004";
    infoXe.loai = XE_CO_GIOI;
    infoXe.phiCoBan = 8000000.0;
    infoXe.soTienBaoHiem = 600000000.0;
    infoXe.ngayBatDau = NgayThang(20, 6, 2026);
    infoXe.thoiHanThang = 12;
    infoXe.bienSoXe = "51A-99999";
    infoXe.loaiXe = "O to con";
    infoXe.giaTriXe = 500000000.0;
    infoXe.mucKhauTru = 5000000.0;

    auto hdXe = HopDongFactory::taoHopDong(infoXe, &khKhoe, HopDongFactory::taoCongThucPhi(THEO_THOI_HAN));
    auto* xePtr = dynamic_cast<BaoHiemXeCoGioi*>(hdXe.get());
    kiemTra(xePtr != nullptr, "taoHopDong(XE_CO_GIOI) tra ve BaoHiemXeCoGioi");
    kiemTra(hdXe->loaiHopDong() == XE_CO_GIOI, "loaiHopDong() == XE_CO_GIOI");
    kiemTra(xePtr->getBienSoXe() == "51A-99999", "bienSoXe khop");
    kiemTra(xePtr->getLoaiXe() == "O to con", "loaiXe khop");
    // 8,000,000 * (1.15 * 1.20) * 1.10 (<=12 thang) = 12,144,000
    kiemTra(ganBang(hdXe->tinhPhi(), 12144000.0), "Phi BaoHiemXeCoGioi voi O to con");
    kiemTra(ganBang(hdXe->mucBoiThuongToiDa(), 495000000.0), "Han muc = min(600M, 500M) - 5M = 495M");
}

void testTruongHopDuLieuKhongHopLe() {
    KhachHang kh("KH010", "Nguyen Van Test", 30, "Nhan vien", 1, "0900000000", false);

    auto taoThongTinHopLe = []() {
        ThongTinTaoHopDong info;
        info.maHopDong = "HD100";
        info.loai = NHAN_THO;
        info.phiCoBan = 3000000.0;
        info.soTienBaoHiem = 100000000.0;
        info.ngayBatDau = NgayThang(1, 1, 2026);
        info.thoiHanThang = 12;
        info.nguoiThuHuong = "Nguoi Thu Huong";
        info.tyLeChiTra = 0.80;
        info.bienSoXe = "29A-12345";
        info.loaiXe = "Xe may";
        info.giaTriXe = 30000000.0;
        info.mucKhauTru = 500000.0;
        return info;
    };

    // 1. Loai hop dong khong hop le
    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            info.loai = static_cast<LoaiHopDong>(999);
            HopDongFactory::taoHopDong(info, &kh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "Loai hop dong khong hop le phai nem std::invalid_argument");

    // 2. Ma hop dong rong
    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            info.maHopDong = "";
            HopDongFactory::taoHopDong(info, &kh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "Ma hop dong rong phai nem std::invalid_argument");

    // 3. Khach hang nullptr
    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            HopDongFactory::taoHopDong(info, nullptr, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "khachHang == nullptr phai nem std::invalid_argument");

    // 4. Cong thuc phi nullptr
    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            HopDongFactory::taoHopDong(info, &kh, nullptr);
        },
        "congThucPhi == nullptr phai nem std::invalid_argument");

    // 5. Phi co ban <= 0
    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            info.phiCoBan = 0.0;
            HopDongFactory::taoHopDong(info, &kh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "phiCoBan <= 0 phai nem std::invalid_argument");

    // 6. So tien bao hiem <= 0
    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            info.soTienBaoHiem = -1000.0;
            HopDongFactory::taoHopDong(info, &kh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "soTienBaoHiem <= 0 phai nem std::invalid_argument");

    // 7. Ngay bat dau khong hop le (29/02 nam khong nhuan)
    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            info.ngayBatDau = NgayThang(29, 2, 2025);
            HopDongFactory::taoHopDong(info, &kh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "ngayBatDau khong hop le phai nem std::invalid_argument");

    // 8. Thoi han <= 0
    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            info.thoiHanThang = 0;
            HopDongFactory::taoHopDong(info, &kh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "thoiHanThang <= 0 phai nem std::invalid_argument");

    // 9. Nhan tho thieu nguoi thu huong
    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            info.nguoiThuHuong = "";
            HopDongFactory::taoHopDong(info, &kh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "NHAN_THO thieu nguoiThuHuong phai nem std::invalid_argument");

    // 10. Suc khoe voi tyLeChiTra ngoai (0, 1]
    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            info.loai = SUC_KHOE;
            info.tyLeChiTra = 1.5;
            HopDongFactory::taoHopDong(info, &kh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "SUC_KHOE voi tyLeChiTra > 1 phai nem std::invalid_argument");

    // 11. Suc khoe cao cap voi hanMucBoSungNgoaiTru am
    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            info.loai = SUC_KHOE_CAO_CAP;
            info.hanMucBoSungNgoaiTru = -100.0;
            HopDongFactory::taoHopDong(info, &kh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "SUC_KHOE_CAO_CAP voi hanMucBoSungNgoaiTru < 0 phai nem std::invalid_argument");

    // 12. Xe co gioi voi bien so rong, gia tri xe <= 0, muc khau tru < 0
    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            info.loai = XE_CO_GIOI;
            info.bienSoXe = "";
            HopDongFactory::taoHopDong(info, &kh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "XE_CO_GIOI thieu bienSoXe phai nem std::invalid_argument");

    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            info.loai = XE_CO_GIOI;
            info.giaTriXe = 0.0;
            HopDongFactory::taoHopDong(info, &kh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "XE_CO_GIOI voi giaTriXe <= 0 phai nem std::invalid_argument");

    kiemTraNemNgoaiLe<std::invalid_argument>(
        [&]() {
            auto info = taoThongTinHopLe();
            info.loai = XE_CO_GIOI;
            info.mucKhauTru = -1000.0;
            HopDongFactory::taoHopDong(info, &kh, HopDongFactory::taoCongThucPhi(THEO_TUOI));
        },
        "XE_CO_GIOI voi mucKhauTru < 0 phai nem std::invalid_argument");
}

} // namespace

int main() {
    try {
        testTaoCongThucPhi();
        testTaoBonLoaiHopDong();
        testTruongHopDuLieuKhongHopLe();
        std::cout << "[PASS] Tat ca ca kiem thu Factory (HopDongFactory) deu thanh cong!\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "[FAIL] " << ex.what() << "\n";
        return 1;
    }
}
