#include "Common.h"
#include "CongTyBaoHiem.h"
#include "KiemTraDieuKienHopDong.h"
#include "KiemTraYeuCau.h"
#include "LichSuBoiThuong.h"
#include "NgayThang.h"
#include "QuyTrinhXetDuyet.h"
#include "TinhToanBoiThuong.h"
#include "YeuCauBoiThuong.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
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

template <typename Fn>
bool nemNgoaiLe(Fn fn) {
    try {
        fn();
    } catch (const std::exception&) {
        return true;
    }
    return false;
}

HopDongBaoHiem* taoHopDongNhanTho(CongTyBaoHiem& ct, const KhachHang* kh) {
    ThongTinTaoHopDong info;
    info.loai = NHAN_THO;
    info.phiCoBan = 10000000.0;
    info.soTienBaoHiem = 200000000.0;
    info.ngayBatDau = NgayThang(1, 1, 2026);
    info.thoiHanThang = 12;
    info.nguoiThuHuong = "Nguyen Van B";
    return ct.lapHopDong(info, kh);
}

HopDongBaoHiem* taoHopDongSucKhoe(CongTyBaoHiem& ct, const KhachHang* kh) {
    ThongTinTaoHopDong info;
    info.loai = SUC_KHOE;
    info.phiCoBan = 8000000.0;
    info.soTienBaoHiem = 100000000.0;
    info.ngayBatDau = NgayThang(1, 1, 2026);
    info.thoiHanThang = 12;
    info.nguoiThuHuong = "Nguyen Van C";
    info.tyLeChiTra = 0.80;
    return ct.lapHopDong(info, kh);
}

HopDongBaoHiem* taoHopDongSucKhoeCaoCap(CongTyBaoHiem& ct, const KhachHang* kh) {
    ThongTinTaoHopDong info;
    info.loai = SUC_KHOE_CAO_CAP;
    info.phiCoBan = 12000000.0;
    info.soTienBaoHiem = 300000000.0;
    info.ngayBatDau = NgayThang(1, 1, 2026);
    info.thoiHanThang = 12;
    info.nguoiThuHuong = "Nguyen Van D";
    info.baoLanhQuocTe = true;
    info.hanMucBoSungNgoaiTru = 50000000.0;
    return ct.lapHopDong(info, kh);
}

HopDongBaoHiem* taoHopDongXe(CongTyBaoHiem& ct,
                             const KhachHang* kh,
                             double soTienBH = 400000000.0,
                             double giaTriXe = 500000000.0,
                             double mucKhauTru = 5000000.0) {
    ThongTinTaoHopDong info;
    info.loai = XE_CO_GIOI;
    info.phiCoBan = 6000000.0;
    info.soTienBaoHiem = soTienBH;
    info.ngayBatDau = NgayThang(1, 1, 2026);
    info.thoiHanThang = 12;
    info.bienSoXe = "51A-12345";
    info.loaiXe = "O to con";
    info.giaTriXe = giaTriXe;
    info.mucKhauTru = mucKhauTru;
    return ct.lapHopDong(info, kh);
}

void testKiemTraYeuCau() {
    DuLieuYeuCauBoiThuong hopLe;
    hopLe.maHopDong = "HD001";
    hopLe.loaiSuKien = NAM_VIEN;
    hopLe.ngaySuKien = NgayThang(29, 2, 2024); // nam nhuan hop le
    hopLe.soTienYeuCau = 15000000.4;
    hopLe.moTaSuKien = "Nam vien dieu tri 5 ngay";

    KetQuaKiemTraYeuCau kq = KiemTraYeuCau::kiemTraDuLieu(hopLe);
    check(kq.hopLe, "Du lieu yeu cau hop le phai pass");
    check(kq.danhSachLoi.empty(), "Khong co loi voi du lieu hop le");

    // Kiem tra thu thap nhieu loi cung luc
    DuLieuYeuCauBoiThuong saiNhieu;
    saiNhieu.maHopDong = "   ";
    saiNhieu.loaiSuKien = static_cast<LoaiSuKien>(99);
    saiNhieu.ngaySuKien = NgayThang(29, 2, 2025); // khong phai nam nhuan
    saiNhieu.soTienYeuCau = std::numeric_limits<double>::quiet_NaN();
    saiNhieu.moTaSuKien = std::string(KiemTraYeuCau::DO_DAI_MO_TA_TOI_DA + 1, 'a');

    KetQuaKiemTraYeuCau kqSai = KiemTraYeuCau::kiemTraDuLieu(saiNhieu);
    check(!kqSai.hopLe, "Du lieu sai nhieu truong phai bi tu choi");
    check(kqSai.danhSachLoi.size() == 5, "Phai gom du ca 5 loi du lieu");

    // Kiem tra ma HD co khoang trang o giua, ky tu dieu khien, so tien <= 0, Inf, vuot nguong
    std::string loi;
    check(!KiemTraYeuCau::kiemTraMaHopDong("HD 001", loi), "Ma HD co khoang trang giua phai sai");
    check(!KiemTraYeuCau::kiemTraMaHopDong("HD\n001", loi), "Ma HD co ky tu dieu khien phai sai");
    check(!KiemTraYeuCau::kiemTraSoTien(0.0, loi), "So tien 0 phai sai");
    check(!KiemTraYeuCau::kiemTraSoTien(-5000.0, loi), "So tien am phai sai");
    check(!KiemTraYeuCau::kiemTraSoTien(std::numeric_limits<double>::infinity(), loi),
          "So tien vo cuc phai sai");
    check(!KiemTraYeuCau::kiemTraSoTien(100.0, loi, 1000.0, 1e9),
          "So tien duoi nguong toi thieu phai sai");
    check(!KiemTraYeuCau::kiemTraSoTien(2e9, loi, 1000.0, 1e9),
          "So tien vuot nguong toi da phai sai");
    check(!KiemTraYeuCau::kiemTraLyDoTuChoi("   \t  ", loi), "Ly do tu choi rong phai sai");
    check(KiemTraYeuCau::kiemTraLyDoTuChoi("Thieu chung tu vien phi", loi),
          "Ly do tu choi hop le phai pass");
    check(!KiemTraYeuCau::kiemTraMoTa("Co ky tu \x07 loi", loi),
          "Mo ta chua ky tu dieu khien phai sai");

    // Kiem tra trung lap (bo qua yeu cau da TU_CHOI)
    YeuCauBoiThuong yc1("YC001", "HD001", NAM_VIEN, NgayThang(29, 2, 2024), 15000000.0, "Lan 1");
    YeuCauBoiThuong yc2("YC002", "HD001", NAM_VIEN, NgayThang(29, 2, 2024), 15000000.0, "Lan 2");
    yc2.tuChoi("Ho so khong hop le");

    check(KiemTraYeuCau::laYeuCauTrungLap(hopLe, {&yc1}),
          "Phai phat hien yeu cau trung lap dang CHO_XET_DUYET");
    check(!KiemTraYeuCau::laYeuCauTrungLap(hopLe, {&yc2}),
          "Khong coi yeu cau da TU_CHOI la trung lap");

    DuLieuYeuCauBoiThuong khacTien = hopLe;
    khacTien.soTienYeuCau = 16000000.0;
    check(!KiemTraYeuCau::laYeuCauTrungLap(khacTien, {&yc1}),
          "Khac so tien khong phai trung lap");

    check(KiemTraYeuCau::kiemTraDoiTuong(yc1).hopLe, "Doi tuong YeuCauBoiThuong hop le phai pass");
}

void testKiemTraDieuKienHopDong() {
    CongTyBaoHiem ct;
    KhachHang* kh = ct.taoKhachHang("Nguyen Van A", 30, "Ky su", 1, "0901234567", false);
    HopDongBaoHiem* hdNT = taoHopDongNhanTho(ct, kh);
    HopDongBaoHiem* hdSK = taoHopDongSucKhoe(ct, kh);
    HopDongBaoHiem* hdSKCC = taoHopDongSucKhoeCaoCap(ct, kh);
    HopDongBaoHiem* hdXe = taoHopDongXe(ct, kh, 3000000.0, 3000000.0, 5000000.0);

    // Null contract
    KetQuaKiemTraHopDong kqNull =
        KiemTraDieuKienHopDong::kiemTra(nullptr, TU_VONG, NgayThang(10, 5, 2026));
    check(!kqNull.duDieuKien && kqNull.coMaLoi(HOP_DONG_KHONG_TON_TAI),
          "Hop dong null phai tra ma HOP_DONG_KHONG_TON_TAI");

    // Bien ngay bat dau / ket thuc hop le (inclusive)
    check(KiemTraDieuKienHopDong::kiemTra(hdNT, TU_VONG, NgayThang(1, 1, 2026)).duDieuKien,
          "Ngay bat dau hop dong phai hop le");
    check(KiemTraDieuKienHopDong::kiemTra(hdNT, THUONG_TAT_VINH_VIEN, NgayThang(1, 1, 2027)).duDieuKien,
          "Ngay ket thuc hop dong phai hop le");
    check(KiemTraDieuKienHopDong::soNgayConLaiDenHetHan(hdNT, NgayThang(1, 1, 2027)) == 0,
          "So ngay con lai ngay cuoi bang 0");

    // Ke thua pham vi su kien
    check(KiemTraDieuKienHopDong::laSuKienThuocPhamVi(hdSK, TU_VONG),
          "BH Suc khoe ke thua su kien TU_VONG tu Nhan tho");
    check(KiemTraDieuKienHopDong::laSuKienThuocPhamVi(hdSK, NAM_VIEN),
          "BH Suc khoe ho tro NAM_VIEN");
    check(!KiemTraDieuKienHopDong::laSuKienThuocPhamVi(hdSK, DIEU_TRI_NGOAI_TRU),
          "BH Suc khoe thuong khong ho tro DIEU_TRI_NGOAI_TRU");
    check(KiemTraDieuKienHopDong::laSuKienThuocPhamVi(hdSKCC, DIEU_TRI_NGOAI_TRU),
          "BH Suc khoe Cao cap ho tro DIEU_TRI_NGOAI_TRU");
    check(!KiemTraDieuKienHopDong::laSuKienThuocPhamVi(hdNT, TAI_NAN_GIAO_THONG),
          "BH Nhan tho khong bao hiem TAI_NAN_GIAO_THONG");

    // Kiem tra gom nhieu loi cung luc: huy HD + ngoai thoi han + ngoai pham vi + han muc = 0
    hdXe->chuyenTrangThai(DA_HUY);
    KetQuaKiemTraHopDong kqMulti =
        KiemTraDieuKienHopDong::kiemTra(hdXe, TU_VONG, NgayThang(10, 10, 2028));
    check(!kqMulti.duDieuKien, "Hop dong vi pham nhieu dieu kien phai khong dat");
    check(kqMulti.coMaLoi(HOP_DONG_KHONG_HIEU_LUC), "Phat hien HD da huy");
    check(kqMulti.coMaLoi(NGOAI_THOI_HAN_HIEU_LUC), "Phat hien su kien ngoai thoi han");
    check(kqMulti.coMaLoi(SU_KIEN_NGOAI_PHAM_VI), "Phat hien su kien ngoai pham vi");
    check(kqMulti.coMaLoi(HAN_MUC_KHONG_KHA_DUNG), "Phat hien han muc bang 0 do khau tru");
    check(!KiemTraDieuKienHopDong::moTaPhamViBaoHiem(hdSKCC).empty(),
          "Mo ta pham vi bao hiem khong duoc rong");
}

void testQuyTrinhXetDuyet() {
    CongTyBaoHiem ct;
    KhachHang* kh = ct.taoKhachHang("Tran Thi B", 28, "Giao vien", 1, "0911222333", false);
    HopDongBaoHiem* hdSK = taoHopDongSucKhoe(ct, kh); // han muc 80% * 100tr = 80tr

    YeuCauBoiThuong* yc1 = ct.nopYeuCauBoiThuong(
        hdSK->getMaHopDong(), NAM_VIEN, NgayThang(10, 3, 2026), 50000000.0, "Nam vien dot 1");
    YeuCauBoiThuong* yc2 = ct.nopYeuCauBoiThuong(
        hdSK->getMaHopDong(), PHAU_THUAT, NgayThang(15, 6, 2026), 50000000.0, "Phau thuat dot 2");
    YeuCauBoiThuong* yc3 = ct.nopYeuCauBoiThuong(
        hdSK->getMaHopDong(), NAM_VIEN, NgayThang(20, 9, 2026), 10000000.0, "Dot 3 het han muc");
    YeuCauBoiThuong* yc4 = ct.nopYeuCauBoiThuong(
        hdSK->getMaHopDong(), MAT_CAP_XE, NgayThang(25, 9, 2026), 5000000.0, "Sai pham vi");

    // Dry-run khong doi trang thai
    KetQuaXetDuyet kqPreview = QuyTrinhXetDuyet::danhGiaTruocXetDuyet(ct, yc1->getMaYeuCau());
    check(kqPreview.thanhCong && kqPreview.hanhDong == CHAP_THUAN_TOAN_BO,
          "Preview YC1 phai la chap thuan toan bo");
    check(yc1->getTrangThai() == CHO_XET_DUYET, "Preview khong duoc lam thay doi trang thai YC1");

    // Duyet lo: YC1 duyet 50tr, YC2 duyet mot phan 30tr (tong 80tr), YC3 tu choi het han muc, YC4 tu choi sai pham vi
    TongKetXetDuyetLo tkLo = QuyTrinhXetDuyet::xetDuyetLoChoDuyet(ct);
    check(tkLo.tongXemXet == 4, "Tong xem xet theo lo phai la 4");
    check(tkLo.soChapThuanToanBo == 1, "Co 1 yeu cau chap thuan toan bo");
    check(tkLo.soChapThuanMotPhan == 1, "Co 1 yeu cau chap thuan mot phan");
    check(tkLo.soTuChoi == 2, "Co 2 yeu cau bi tu choi");
    check(ganBang(tkLo.tongTienDaDuyet, 80000000.0), "Tong tien duyet lo khong vuot han muc 80tr");
    check(yc1->getTrangThai() == DA_DUYET && ganBang(yc1->getSoTienDuocDuyet(), 50000000.0),
          "YC1 phai duyet 50tr");
    check(yc2->getTrangThai() == DA_DUYET && ganBang(yc2->getSoTienDuocDuyet(), 30000000.0),
          "YC2 phai duyet mot phan 30tr");
    check(yc3->getTrangThai() == TU_CHOI, "YC3 phai bi tu choi do het han muc con lai");
    check(yc4->getTrangThai() == TU_CHOI, "YC4 phai bi tu choi do sai pham vi");

    // Khong duyet lai yeu cau da xu ly
    KetQuaXetDuyet kqLai = QuyTrinhXetDuyet::xetDuyetTuDong(ct, yc1->getMaYeuCau());
    check(!kqLai.thanhCong && !kqLai.daCapNhatTrangThai, "Khong duoc duyet lai yeu cau da xu ly");

    // Thu cong: chap thuan / tu choi
    HopDongBaoHiem* hdNT = taoHopDongNhanTho(ct, kh); // han muc 200tr
    YeuCauBoiThuong* ycTC1 = ct.nopYeuCauBoiThuong(
        hdNT->getMaHopDong(), TU_VONG, NgayThang(1, 5, 2026), 100000000.0, "Thu cong duyet");
    check(!QuyTrinhXetDuyet::chapThuanThuCong(ct, ycTC1->getMaYeuCau(), 150000000.0, "Vuot YC").thanhCong,
          "Khong duoc chap thuan thu cong vuot qua so tien yeu cau");
    check(!QuyTrinhXetDuyet::chapThuanThuCong(ct, ycTC1->getMaYeuCau(), -1.0, "Am").thanhCong,
          "Khong duoc chap thuan thu cong so tien am");
    KetQuaXetDuyet kqTC =
        QuyTrinhXetDuyet::chapThuanThuCong(ct, ycTC1->getMaYeuCau(), 60000000.0, "Duyet mot phan theo bien ban");
    check(kqTC.thanhCong && kqTC.hanhDong == CHAP_THUAN_MOT_PHAN &&
              ganBang(ycTC1->getSoTienDuocDuyet(), 60000000.0),
          "Chap thuan thu cong mot phan thanh cong");

    YeuCauBoiThuong* ycTC2 = ct.nopYeuCauBoiThuong(
        hdNT->getMaHopDong(), THUONG_TAT_VINH_VIEN, NgayThang(2, 5, 2026), 40000000.0, "Thu cong tu choi");
    check(!QuyTrinhXetDuyet::tuChoiThuCong(ct, ycTC2->getMaYeuCau(), "   ").thanhCong,
          "Tu choi thu cong bat buoc co ly do");
    check(QuyTrinhXetDuyet::tuChoiThuCong(ct, ycTC2->getMaYeuCau(), "Khong du ho so y khoa").thanhCong &&
              ycTC2->getTrangThai() == TU_CHOI,
          "Tu choi thu cong voi ly do hop le thanh cong");
    check(!QuyTrinhXetDuyet::xetDuyetTuDong(ct, "YC999").thanhCong,
          "Xet duyet ma YC khong ton tai phai bao that bai");
}

void testTinhToanBoiThuong() {
    CongTyBaoHiem ct;
    KhachHang* kh = ct.taoKhachHang("Le Van C", 35, "Tai xe", 2, "0988777666", false);
    HopDongBaoHiem* hdXe = taoHopDongXe(ct, kh, 400000000.0, 500000000.0, 5000000.0); // cap = 395tr
    HopDongBaoHiem* hdSK = taoHopDongSucKhoe(ct, kh); // cap = 80tr, tyLe = 0.8

    check(ganBang(TinhToanBoiThuong::mucKhauTruCuaHopDong(hdXe), 5000000.0),
          "Lay dung muc khau tru cua BH xe co gioi");
    check(ganBang(TinhToanBoiThuong::mucKhauTruCuaHopDong(hdSK), 0.0),
          "BH suc khoe khong co muc khau tru xe");
    check(ganBang(TinhToanBoiThuong::tyLeChiTraCuaHopDong(hdSK), 0.80),
          "Lay dung ty le chi tra cua BH suc khoe");

    // Yeu cau <= muc khau tru -> chi tra 0
    KetQuaTinhBoiThuong kqNho = TinhToanBoiThuong::tinhToan(hdXe, 4000000.0, 0.0);
    check(!kqNho.duocPhepChiTra && ganBang(kqNho.soTienDuocChiTra, 0.0) &&
              ganBang(kqNho.soTienKhauTru, 4000000.0),
          "Yeu cau <= khau tru thi thuc chi bang 0");
    check(TinhToanBoiThuong::kiemTraNhatQuan(kqNho), "Bat bien so hoc dung (truong hop nho hon khau tru)");

    // Tru khau tru va cat han muc con lai
    // Han muc = 395tr, da chi tra 380tr -> con lai 15tr
    // Yeu cau 30tr -> tru 5tr khau tru = 25tr -> cat han muc con lai 15tr
    KetQuaTinhBoiThuong kqCat = TinhToanBoiThuong::tinhToan(hdXe, 30000000.0, 380000000.0);
    check(kqCat.duocPhepChiTra, "Duoc phep chi tra phan han muc con lai");
    check(ganBang(kqCat.soTienKhauTru, 5000000.0), "Khau tru 5tr");
    check(ganBang(kqCat.soTienSauKhauTru, 25000000.0), "Sau khau tru 25tr");
    check(ganBang(kqCat.soTienDuocChiTra, 15000000.0), "Chi tra gioi han 15tr");
    check(ganBang(kqCat.soTienBiCatDoHanMuc, 10000000.0), "Bi cat han muc 10tr");
    check(ganBang(kqCat.soTienKhachTuChiTra, 15000000.0), "Khach tu chi 15tr (5tr + 10tr)");
    check(TinhToanBoiThuong::kiemTraNhatQuan(kqCat), "Bat bien so hoc dung (khau tru + cat han muc)");

    // Tinh qua CongTyBaoHiem sau khi da duyet 1 yeu cau
    YeuCauBoiThuong* yc1 = ct.nopYeuCauBoiThuong(
        hdSK->getMaHopDong(), NAM_VIEN, NgayThang(10, 4, 2026), 60000000.0, "Dot 1");
    QuyTrinhXetDuyet::xetDuyetTuDong(ct, yc1->getMaYeuCau());
    KetQuaTinhBoiThuong kqCT =
        TinhToanBoiThuong::tinhToanTheoCongTy(ct, hdSK->getMaHopDong(), 35000000.0);
    check(ganBang(kqCT.hanMucConLai, 20000000.0), "Han muc con lai sau khi duyet 60tr/80tr la 20tr");
    check(ganBang(kqCT.soTienDuocChiTra, 20000000.0), "Thuc chi theo cong ty bi gioi han 20tr");
    check(TinhToanBoiThuong::kiemTraNhatQuan(kqCT), "Bat bien so hoc dung (theo cong ty)");

    // Dau vao khong hop le
    check(!TinhToanBoiThuong::tinhToan(nullptr, 1000000.0).duocPhepChiTra,
          "Hop dong null khong duoc chi tra");
    check(!TinhToanBoiThuong::tinhToan(hdSK, std::numeric_limits<double>::quiet_NaN()).duocPhepChiTra,
          "So tien NaN khong duoc chi tra");
    check(!TinhToanBoiThuong::tinhToan(hdSK, 1000000.0, -500.0).duocPhepChiTra,
          "Da boi thuong truoc do am khong hop le");
}

void testLichSuBoiThuong() {
    CongTyBaoHiem ct;
    KhachHang* kh = ct.taoKhachHang("Pham Thi D", 40, "Bac si", 1, "0977666555", false);
    HopDongBaoHiem* hd = taoHopDongSucKhoeCaoCap(ct, kh); // han muc 350tr
    LichSuBoiThuong ls;

    YeuCauBoiThuong* yc1 = ct.nopYeuCauBoiThuong(
        hd->getMaHopDong(), DIEU_TRI_NGOAI_TRU, NgayThang(12, 2, 2026), 12000000.0, "Kham ngoai tru");
    ls.ghiNhanTiepNhan(*yc1, NgayThang(13, 2, 2026), "NV01");

    KetQuaXetDuyet kq1 = QuyTrinhXetDuyet::xetDuyetTuDong(ct, yc1->getMaYeuCau());
    ls.ghiNhanKetQuaXetDuyet(kq1, yc1->getLoaiSuKien(), NgayThang(14, 2, 2026), false, "GD01");

    ls.ghiNhanLoiKiemTra(hd->getMaHopDong(), NAM_VIEN, NgayThang(15, 2, 2026),
                         -5000.0, "So tien am", "He thong");

    // Dong bo: YC1 da co trang thai DA_DUYET o ban ghi moi nhat -> khong tao ban trung
    int them1 = ls.dongBoTuCongTy(ct, NgayThang(16, 2, 2026), "SyncBot");
    check(them1 == 0, "Dong bo khong tao ban ghi trung khi trang thai khong doi");

    YeuCauBoiThuong* yc2 = ct.nopYeuCauBoiThuong(
        hd->getMaHopDong(), TAI_NAN_GIAO_THONG, NgayThang(1, 3, 2026), 20000000.0, "Sai pham vi");
    int them2 = ls.dongBoTuCongTy(ct, NgayThang(2, 3, 2026), "SyncBot");
    check(them2 == 1, "Dong bo them 1 ban ghi moi cho YC2 CHO_XET_DUYET");

    QuyTrinhXetDuyet::xetDuyetTuDong(ct, yc2->getMaYeuCau());
    int them3 = ls.dongBoTuCongTy(ct, NgayThang(3, 3, 2026), "SyncBot");
    check(them3 == 1, "Dong bo them 1 ban ghi khi YC2 chuyen sang TU_CHOI");

    // Tra cuu
    check(ls.timTheoMaYeuCau("yc001").size() == 2, "Tra cuu ma YC khong phan biet hoa thuong");
    check(ls.timTheoMaHopDong(hd->getMaHopDong()).size() == 5, "Tong 5 ban ghi cua HD");
    check(ls.timTheoLoaiHanhDong(KIEM_TRA_KHONG_HOP_LE).size() == 1, "Co 1 ban ghi loi kiem tra");
    check(ls.timTheoTrangThai(DA_DUYET).size() == 1, "Co 1 ban ghi DA_DUYET");
    check(ls.timTheoKhoangNgay(NgayThang(13, 2, 2026), NgayThang(15, 2, 2026)).size() == 3,
          "Tra cuu khoang ngay chinh xac");
    check(ls.timTheoKhoangNgay(NgayThang(20, 2, 2026), NgayThang(10, 2, 2026)).empty(),
          "Khoang ngay dao chieu tra rong");
    check(ls.timKiemTuKhoa("gd01").size() == 1, "Tim kiem tu khoa theo nguoi thuc hien");
    const BanGhiLichSuBoiThuong* moiNhat = ls.timMoiNhatCuaYeuCau(yc2->getMaYeuCau());
    check(moiNhat != nullptr && moiNhat->trangThaiSauXuLy == TU_CHOI,
          "Ban ghi moi nhat cua YC2 la TU_CHOI");

    // Thong ke
    ThongKeLichSuBoiThuong tk = ls.thongKe();
    check(tk.tongBanGhi == 5, "Tong ban ghi thong ke la 5");
    check(tk.soTiepNhan == 2, "Co 2 lan tiep nhan");
    check(tk.soLoiKiemTra == 1, "Co 1 loi kiem tra");
    check(tk.soChapThuanToanBo == 1, "Co 1 chap thuan toan bo");
    check(tk.soTuChoi == 1, "Co 1 tu choi");
    check(ganBang(tk.tongTienDaDuyet, 12000000.0), "Tong tien da duyet trong lich su la 12tr");

    // Ngoai le khi ngay ghi nhan hoac ma HD khong hop le
    check(nemNgoaiLe([&]() {
              ls.ghiNhanLoiKiemTra("", NAM_VIEN, NgayThang(1, 3, 2026), 1000.0, "Loi");
          }),
          "Nem ngoai le khi ma HD rong");
    check(nemNgoaiLe([&]() {
              ls.ghiNhanLoiKiemTra("HD001", NAM_VIEN, NgayThang(31, 2, 2026), 1000.0, "Loi");
          }),
          "Nem ngoai le khi ngay ghi nhan khong hop le");

    ls.xoaLichSu();
    check(ls.rong() && ls.soLuong() == 0, "Xoa lich su thanh cong");
}

} // namespace

int main() {
    testKiemTraYeuCau();
    testKiemTraDieuKienHopDong();
    testQuyTrinhXetDuyet();
    testTinhToanBoiThuong();
    testLichSuBoiThuong();

    std::cout << "Ket qua test_boi_thuong: " << gPassed << " PASS, " << gFailed << " FAIL\n";
    return (gFailed == 0) ? 0 : 1;
}
