#include "Common.h"
#include "CongThucPhi.h"
#include "CongTyBaoHiem.h"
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

void testCongThucTheoTuoi() {
    CongThucTheoTuoi ct;
    kiemTra(ct.loaiCongThuc() == THEO_TUOI, "loaiCongThuc() == THEO_TUOI");
    kiemTra(ct.tenCongThuc() == tenLoaiCongThucPhi(THEO_TUOI), "tenCongThuc() khop tenLoaiCongThucPhi");
    kiemTra(!ct.moTaCongThuc().empty(), "moTaCongThuc() khong rong");

    ThongTinTinhPhi tt;
    tt.phiCoBan = 1000000.0;
    tt.heSoLoaiHopDong = 1.0;
    tt.thoiHanThang = 12;

    tt.tuoiKhachHang = 15;
    kiemTra(ganBang(ct.tinhPhi(tt), 850000.0), "Tuoi < 18 ap dung he so 0.85");

    tt.tuoiKhachHang = 18;
    kiemTra(ganBang(ct.tinhPhi(tt), 1000000.0), "Tuoi = 18 ap dung he so 1.00");

    tt.tuoiKhachHang = 35;
    kiemTra(ganBang(ct.tinhPhi(tt), 1000000.0), "Tuoi = 35 ap dung he so 1.00");

    tt.tuoiKhachHang = 36;
    kiemTra(ganBang(ct.tinhPhi(tt), 1250000.0), "Tuoi = 36 ap dung he so 1.25");

    tt.tuoiKhachHang = 50;
    kiemTra(ganBang(ct.tinhPhi(tt), 1250000.0), "Tuoi = 50 ap dung he so 1.25");

    tt.tuoiKhachHang = 65;
    kiemTra(ganBang(ct.tinhPhi(tt), 1600000.0), "Tuoi = 65 ap dung he so 1.60");

    tt.tuoiKhachHang = 70;
    kiemTra(ganBang(ct.tinhPhi(tt), 2100000.0), "Tuoi > 65 ap dung he so 2.10");

    tt.tuoiKhachHang = 30;
    tt.thoiHanThang = 6;
    tt.heSoLoaiHopDong = 1.20;
    kiemTra(ganBang(ct.tinhPhi(tt), 600000.0), "Ty le thoi han 6/12 va heSoLoaiHopDong 1.20");
}

void testCongThucTheoNgheNghiep() {
    CongThucTheoNgheNghiep ct;
    kiemTra(ct.loaiCongThuc() == THEO_NGHE_NGHIEP, "loaiCongThuc() == THEO_NGHE_NGHIEP");
    kiemTra(ct.tenCongThuc() == tenLoaiCongThucPhi(THEO_NGHE_NGHIEP), "tenCongThuc() khop tenLoaiCongThucPhi");
    kiemTra(!ct.moTaCongThuc().empty(), "moTaCongThuc() khong rong");

    ThongTinTinhPhi tt;
    tt.phiCoBan = 1000000.0;
    tt.heSoLoaiHopDong = 1.0;
    tt.thoiHanThang = 12;

    tt.mucRuiRoNgheNghiep = 1;
    kiemTra(ganBang(ct.tinhPhi(tt), 1000000.0), "Nghe nghiep muc 1 he so 1.00");

    tt.mucRuiRoNgheNghiep = 2;
    kiemTra(ganBang(ct.tinhPhi(tt), 1350000.0), "Nghe nghiep muc 2 he so 1.35");

    tt.mucRuiRoNgheNghiep = 3;
    kiemTra(ganBang(ct.tinhPhi(tt), 1850000.0), "Nghe nghiep muc 3 he so 1.85");

    tt.mucRuiRoNgheNghiep = 99;
    kiemTra(ganBang(ct.tinhPhi(tt), 1350000.0), "Nghe nghiep ngoai pham vi mac dinh 1.35");
}

void testCongThucTheoThoiHan() {
    CongThucTheoThoiHan ct;
    kiemTra(ct.loaiCongThuc() == THEO_THOI_HAN, "loaiCongThuc() == THEO_THOI_HAN");
    kiemTra(ct.tenCongThuc() == tenLoaiCongThucPhi(THEO_THOI_HAN), "tenCongThuc() khop tenLoaiCongThucPhi");
    kiemTra(!ct.moTaCongThuc().empty(), "moTaCongThuc() khong rong");

    ThongTinTinhPhi tt;
    tt.phiCoBan = 1200000.0;
    tt.heSoLoaiHopDong = 1.0;

    tt.thoiHanThang = 12;
    kiemTra(ganBang(ct.tinhPhi(tt), 1320000.0), "Thoi han 12 thang he so 1.10");

    tt.thoiHanThang = 24;
    kiemTra(ganBang(ct.tinhPhi(tt), 2400000.0), "Thoi han 24 thang he so 1.00");

    tt.thoiHanThang = 48;
    kiemTra(ganBang(ct.tinhPhi(tt), 4320000.0), "Thoi han 48 thang he so 0.90");

    tt.thoiHanThang = 72;
    kiemTra(ganBang(ct.tinhPhi(tt), 5760000.0), "Thoi han 72 thang he so 0.80");
}

void testCloneStrategies() {
    ThongTinTinhPhi tt;
    tt.phiCoBan = 2000000.0;
    tt.tuoiKhachHang = 42;
    tt.mucRuiRoNgheNghiep = 3;
    tt.thoiHanThang = 36;
    tt.heSoLoaiHopDong = 1.35;

    CongThucTheoTuoi theoTuoi;
    CongThucTheoNgheNghiep theoNghe;
    CongThucTheoThoiHan theoThoiHan;

    const CongThucPhi* danhSach[] = {&theoTuoi, &theoNghe, &theoThoiHan};
    for (const CongThucPhi* goc : danhSach) {
        std::unique_ptr<CongThucPhi> banSao = goc->clone();
        kiemTra(banSao != nullptr, "clone() khong tra ve nullptr");
        kiemTra(banSao.get() != goc, "clone() tao doi tuong doc lap moi");
        kiemTra(banSao->loaiCongThuc() == goc->loaiCongThuc(), "clone() giu nguyen loaiCongThuc()");
        kiemTra(banSao->tenCongThuc() == goc->tenCongThuc(), "clone() giu nguyen tenCongThuc()");
        kiemTra(ganBang(banSao->tinhPhi(tt), goc->tinhPhi(tt)), "clone() tinh phi giong ban goc");
    }
}

void testDoiCongThucRuntimeTrenHopDong() {
    CongTyBaoHiem congTy("Cong ty Test Strategy");
    kiemTra(congTy.getCongThucMacDinh()->loaiCongThuc() == THEO_TUOI,
            "Cong thuc mac dinh ban dau la THEO_TUOI");

    // Tuoi 40 -> he so tuoi 1.25; nghe muc 3 -> he so nghe 1.85
    KhachHang* kh = congTy.taoKhachHang("Nguyen Thi Yen", 40, "Ky su cong trinh", 3, "0901234567", false);

    ThongTinTaoHopDong info;
    info.loai = NHAN_THO;
    info.phiCoBan = 10000000.0;
    info.soTienBaoHiem = 500000000.0;
    info.ngayBatDau = NgayThang(15, 5, 2026);
    info.thoiHanThang = 24;
    info.nguoiThuHuong = "Nguyen Van A";

    HopDongBaoHiem* hd = congTy.lapHopDong(info, kh);
    // 10,000,000 * 1.20 * 1.25 * (24/12) = 30,000,000
    kiemTra(ganBang(hd->tinhPhi(), 30000000.0), "Phi ban dau voi THEO_TUOI phai la 30,000,000");

    // Doi cong thuc runtime qua CongTyBaoHiem
    double phiNghe = congTy.doiCongThucChoHopDong(hd->getMaHopDong(), THEO_NGHE_NGHIEP);
    // 10,000,000 * 1.20 * 1.85 * (24/12) = 44,400,000
    kiemTra(ganBang(phiNghe, 44400000.0), "Phi sau khi doi sang THEO_NGHE_NGHIEP phai la 44,400,000");
    kiemTra(hd->getCongThucPhi()->loaiCongThuc() == THEO_NGHE_NGHIEP,
            "Hop dong cap nhat cong thuc THEO_NGHE_NGHIEP");

    // Doi cong thuc truc tiep tren HopDongBaoHiem
    hd->setCongThucPhi(std::make_unique<CongThucTheoThoiHan>());
    // 10,000,000 * 1.20 * 1.00 * (24/12) = 24,000,000
    kiemTra(ganBang(hd->tinhPhi(), 24000000.0), "Phi sau khi doi sang THEO_THOI_HAN phai la 24,000,000");

    // Doi cong thuc mac dinh cho hop dong moi
    congTy.doiCongThucMacDinh(THEO_NGHE_NGHIEP);
    kiemTra(congTy.getCongThucMacDinh()->loaiCongThuc() == THEO_NGHE_NGHIEP,
            "Cong thuc mac dinh da doi sang THEO_NGHE_NGHIEP");
    HopDongBaoHiem* hd2 = congTy.lapHopDong(info, kh);
    kiemTra(ganBang(hd2->tinhPhi(), 44400000.0), "Hop dong moi dung cong thuc mac dinh moi");

    // Truyen nullptr vao setCongThucPhi phai nem invalid_argument
    bool nemInvalid = false;
    try {
        hd->setCongThucPhi(nullptr);
    } catch (const std::invalid_argument&) {
        nemInvalid = true;
    }
    kiemTra(nemInvalid, "setCongThucPhi(nullptr) phai nem std::invalid_argument");

    // Hop dong da huy khong duoc doi cong thuc
    congTy.capNhatTrangThaiHopDong(hd->getMaHopDong(), DA_HUY);
    bool nemLogic = false;
    try {
        congTy.doiCongThucChoHopDong(hd->getMaHopDong(), THEO_TUOI);
    } catch (const std::logic_error&) {
        nemLogic = true;
    }
    kiemTra(nemLogic, "Doi cong thuc tren hop dong DA_HUY phai nem std::logic_error");
}

} // namespace

int main() {
    try {
        testCongThucTheoTuoi();
        testCongThucTheoNgheNghiep();
        testCongThucTheoThoiHan();
        testCloneStrategies();
        testDoiCongThucRuntimeTrenHopDong();
        std::cout << "[PASS] Tat ca ca kiem thu Strategy (CongThucPhi) deu thanh cong!\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "[FAIL] " << ex.what() << "\n";
        return 1;
    }
}
