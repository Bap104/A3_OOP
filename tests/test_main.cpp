#include "CongThucPhi.h"
#include "CongTyBaoHiem.h"
#include "HopDongBaoHiem.h"
#include "HopDongFactory.h"
#include "KhachHang.h"
#include "Types.h"
#include "YeuCauBoiThuong.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <type_traits>

namespace {
bool ganBang(double a, double b, double eps = 1e-3) {
    return std::fabs(a - b) <= eps;
}
} // namespace

void testPhanCapKeThua() {
    static_assert(std::is_abstract_v<HopDongBaoHiem>, "HopDongBaoHiem phai la lop truu tuong");
    static_assert(std::is_abstract_v<CongThucPhi>, "CongThucPhi phai la lop truu tuong");
    static_assert(std::is_base_of_v<HopDongBaoHiem, BaoHiemNhanTho>, "NhanTho ke thua HopDong");
    static_assert(std::is_base_of_v<BaoHiemNhanTho, BaoHiemSucKhoe>, "SucKhoe ke thua NhanTho");
    static_assert(std::is_base_of_v<BaoHiemSucKhoe, BaoHiemSucKhoeCaoCap>, "SucKhoeCaoCap ke thua SucKhoe");
    static_assert(std::is_base_of_v<HopDongBaoHiem, BaoHiemXeCoGioi>, "XeCoGioi ke thua HopDong");
    static_assert(!std::is_base_of_v<BaoHiemNhanTho, BaoHiemXeCoGioi>, "XeCoGioi la nhanh rieng");
    std::cout << "[PASS] testPhanCapKeThua\n";
}

void testCongThucPhiVaStrategy() {
    CongTyBaoHiem cty;
    auto kh = cty.taoKhachHang("Nguyen Van A", 40, "Ky su cong trinh", 3, "0901234567", false);

    ThongTinTaoHopDong info;
    info.loai = LoaiHopDong::NHAN_THO;
    info.phiCoBan = 10000000.0;
    info.soTienBaoHiem = 500000000.0;
    info.ngayBatDau = NgayThang{1, 1, 2026};
    info.thoiHanThang = 24;
    info.nguoiThuHuong = "Tran Thi B";

    // Mac dinh la theo tuoi: tuoi 40 -> 1.25; NhanTho -> 1.20; 24 thang -> *2
    // 10,000,000 * 1.20 * 1.25 * 2 = 30,000,000
    auto hd = cty.lapHopDong(info, kh);
    assert(hd->getMaHopDong() == "HD001");
    assert(ganBang(hd->tinhPhi(), 30000000.0));

    // Doi sang theo muc rui ro nghe nghiep: muc 3 -> 1.85
    // 10,000,000 * 1.20 * 1.85 * 2 = 44,400,000
    double phiNghe = cty.doiCongThucChoHopDong("HD001", LoaiCongThucPhi::THEO_NGHE_NGHIEP);
    assert(ganBang(phiNghe, 44400000.0));
    assert(ganBang(hd->tinhPhi(), 44400000.0));

    // Doi sang theo thoi han: 24 thang -> 1.00
    // 10,000,000 * 1.20 * 1.00 * 2 = 24,000,000
    double phiThoiHan = cty.doiCongThucChoHopDong("HD001", LoaiCongThucPhi::THEO_THOI_HAN);
    assert(ganBang(phiThoiHan, 24000000.0));

    std::cout << "[PASS] testCongThucPhiVaStrategy\n";
}

void testDaHinhVaDieuKienBoiThuong() {
    CongTyBaoHiem cty;
    auto kh = cty.taoKhachHang("Le Thi C", 28, "Giao vien", 1, "0988888888", true);

    // Suc khoe: heSo=1.35, tien su benh *1.15, tuoi 28 -> 1.0, 12 thang -> *1
    ThongTinTaoHopDong skInfo;
    skInfo.loai = LoaiHopDong::SUC_KHOE;
    skInfo.phiCoBan = 5000000.0;
    skInfo.soTienBaoHiem = 100000000.0;
    skInfo.ngayBatDau = NgayThang{10, 3, 2026};
    skInfo.thoiHanThang = 12;
    skInfo.nguoiThuHuong = "Le Van D";
    skInfo.tyLeChiTra = 0.80;
    auto hdSK = cty.lapHopDong(skInfo, kh);
    assert(ganBang(hdSK->tinhPhi(), 5000000.0 * 1.35 * 1.0 * 1.0 * 1.15));
    assert(ganBang(hdSK->mucBoiThuongToiDa(), 80000000.0));

    std::string lyDo;
    assert(hdSK->kiemTraDieuKien(LoaiSuKien::NAM_VIEN, NgayThang{15, 5, 2026}, lyDo));
    assert(!hdSK->kiemTraDieuKien(LoaiSuKien::DIEU_TRI_NGOAI_TRU, NgayThang{15, 5, 2026}, lyDo));
    assert(!hdSK->kiemTraDieuKien(LoaiSuKien::TAI_NAN_GIAO_THONG, NgayThang{15, 5, 2026}, lyDo));
    assert(!hdSK->kiemTraDieuKien(LoaiSuKien::NAM_VIEN, NgayThang{1, 1, 2026}, lyDo));

    // Suc khoe cao cap: bao lanh quoc te -> 1.90, tien su benh *1.10
    ThongTinTaoHopDong skccInfo;
    skccInfo.loai = LoaiHopDong::SUC_KHOE_CAO_CAP;
    skccInfo.phiCoBan = 10000000.0;
    skccInfo.soTienBaoHiem = 200000000.0;
    skccInfo.ngayBatDau = NgayThang{1, 1, 2026};
    skccInfo.thoiHanThang = 12;
    skccInfo.nguoiThuHuong = "Le Van D";
    skccInfo.baoLanhQuocTe = true;
    skccInfo.hanMucBoSungNgoaiTru = 50000000.0;
    auto hdSKCC = cty.lapHopDong(skccInfo, kh);
    assert(ganBang(hdSKCC->tinhPhi(), 10000000.0 * 1.90 * 1.10));
    assert(ganBang(hdSKCC->mucBoiThuongToiDa(), 250000000.0));
    assert(hdSKCC->kiemTraDieuKien(LoaiSuKien::DIEU_TRI_NGOAI_TRU, NgayThang{15, 5, 2026}, lyDo));

    // Xe co gioi: O to con -> 1.15 * 1.20 = 1.38
    ThongTinTaoHopDong xeInfo;
    xeInfo.loai = LoaiHopDong::XE_CO_GIOI;
    xeInfo.phiCoBan = 8000000.0;
    xeInfo.soTienBaoHiem = 600000000.0;
    xeInfo.ngayBatDau = NgayThang{1, 2, 2026};
    xeInfo.thoiHanThang = 12;
    xeInfo.bienSoXe = "51G-99999";
    xeInfo.loaiXe = "O to con";
    xeInfo.giaTriXe = 500000000.0;
    xeInfo.mucKhauTru = 5000000.0;
    auto hdXe = cty.lapHopDong(xeInfo, kh);
    assert(ganBang(hdXe->tinhPhi(), 8000000.0 * 1.15 * 1.20));
    assert(ganBang(hdXe->mucBoiThuongToiDa(), 495000000.0));
    assert(hdXe->kiemTraDieuKien(LoaiSuKien::TAI_NAN_GIAO_THONG, NgayThang{1, 3, 2026}, lyDo));
    assert(!hdXe->kiemTraDieuKien(LoaiSuKien::TU_VONG, NgayThang{1, 3, 2026}, lyDo));

    std::cout << "[PASS] testDaHinhVaDieuKienBoiThuong\n";
}

void testQuyTrinhBoiThuongVaThongKe() {
    CongTyBaoHiem cty;
    auto kh = cty.taoKhachHang("Pham Van E", 30, "Nhan vien IT", 1, "0911223344", false);

    ThongTinTaoHopDong info;
    info.loai = LoaiHopDong::SUC_KHOE;
    info.phiCoBan = 4000000.0;
    info.soTienBaoHiem = 100000000.0; // Han muc toi da 80,000,000
    info.ngayBatDau = NgayThang{1, 1, 2026};
    info.thoiHanThang = 12;
    info.nguoiThuHuong = "Pham Thi F";
    info.tyLeChiTra = 0.80;
    auto hd = cty.lapHopDong(info, kh);

    // Yeu cau 1: hop le, trong han muc
    auto yc1 = cty.nopYeuCauBoiThuong("HD001", LoaiSuKien::NAM_VIEN, NgayThang{20, 2, 2026}, 30000000.0, "Sot xuat huyet");
    // Yeu cau 2: hop le, vuot han muc -> bi chan tai 80,000,000
    auto yc2 = cty.nopYeuCauBoiThuong("HD001", LoaiSuKien::PHAU_THUAT, NgayThang{15, 6, 2026}, 120000000.0, "Phau thuat chan thuong");
    // Yeu cau 3: khong thuoc pham vi
    auto yc3 = cty.nopYeuCauBoiThuong("HD001", LoaiSuKien::DIEU_TRI_NGOAI_TRU, NgayThang{10, 7, 2026}, 5000000.0, "Kham ngoai tru");
    // Yeu cau 4: ngoai thoi han
    auto yc4 = cty.nopYeuCauBoiThuong("HD001", LoaiSuKien::NAM_VIEN, NgayThang{15, 2, 2027}, 10000000.0, "Het han");

    cty.xetDuyetTatCaChoDuyet();

    assert(yc1->getTrangThai() == TrangThaiYeuCau::DA_DUYET);
    assert(ganBang(yc1->getSoTienDuocDuyet(), 30000000.0));

    assert(yc2->getTrangThai() == TrangThaiYeuCau::DA_DUYET);
    assert(ganBang(yc2->getSoTienDuocDuyet(), 80000000.0));

    assert(yc3->getTrangThai() == TrangThaiYeuCau::TU_CHOI);
    assert(ganBang(yc3->getSoTienDuocDuyet(), 0.0));

    assert(yc4->getTrangThai() == TrangThaiYeuCau::TU_CHOI);
    assert(ganBang(yc4->getSoTienDuocDuyet(), 0.0));

    // Kiem tra xet duyet lai bi bao loi nghiep vu
    bool nemLoi = false;
    try {
        cty.xetDuyetYeuCau("YC001");
    } catch (const std::runtime_error&) {
        nemLoi = true;
    }
    assert(nemLoi);

    // Kiem tra tra cuu va thong ke
    auto kq = cty.traCuuHopDongTheoKhachHang("Pham Van");
    assert(kq.size() == 1 && kq[0]->getMaHopDong() == hd->getMaHopDong());

    ThongKeTaiChinh tk = cty.thongKeTaiChinh();
    assert(tk.tongHopDong == 1);
    assert(tk.hopDongHieuLuc == 1);
    assert(tk.tongYeuCau == 4);
    assert(tk.yeuCauDaDuyet == 2);
    assert(tk.yeuCauTuChoi == 2);
    assert(ganBang(tk.tongPhiThu, 4000000.0 * 1.35));
    assert(ganBang(tk.tongTienChi, 110000000.0));

    std::cout << "[PASS] testQuyTrinhBoiThuongVaThongKe\n";
}

int main() {
    testPhanCapKeThua();
    testCongThucPhiVaStrategy();
    testDaHinhVaDieuKienBoiThuong();
    testQuyTrinhBoiThuongVaThongKe();
    std::cout << "Tat ca kiem thu deu dat!\n";
    return 0;
}
