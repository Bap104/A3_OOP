#include "HopDongBaoHiem.h"

#include <sstream>
#include <stdexcept>
#include <utility>

HopDongBaoHiem::HopDongBaoHiem(const std::string& maHopDong,
                               const KhachHang* khachHang,
                               std::unique_ptr<CongThucPhi> congThucPhi,
                               double phiCoBan,
                               double soTienBaoHiem,
                               const NgayThang& ngayBatDau,
                               int thoiHanThang,
                               TrangThaiHopDong trangThai)
    : maHopDong_(maHopDong),
      khachHang_(khachHang),
      congThucPhi_(std::move(congThucPhi)),
      phiCoBan_(lamTronTien(phiCoBan)),
      soTienBaoHiem_(lamTronTien(soTienBaoHiem)),
      ngayBatDau_(ngayBatDau),
      thoiHanThang_(thoiHanThang),
      trangThai_(trangThai) {
    if (maHopDong_.empty()) {
        throw std::invalid_argument("Ma hop dong khong duoc rong.");
    }
    if (khachHang_ == nullptr) {
        throw std::invalid_argument("Hop dong phai gan voi khach hang hop le.");
    }
    if (!congThucPhi_) {
        throw std::invalid_argument("Hop dong phai co cong thuc tinh phi.");
    }
    if (phiCoBan_ <= 0.0 || soTienBaoHiem_ <= 0.0) {
        throw std::invalid_argument("Phi co ban va so tien bao hiem phai lon hon 0.");
    }
    if (!ngayBatDau_.hopLe()) {
        throw std::invalid_argument("Ngay bat dau hop dong khong hop le.");
    }
    if (thoiHanThang_ <= 0) {
        throw std::invalid_argument("Thoi han hop dong phai lon hon 0 thang.");
    }
}

ThongTinTinhPhi HopDongBaoHiem::taoThongTinTinhPhi(double heSoLoaiHopDong) const {
    ThongTinTinhPhi tt;
    tt.phiCoBan = phiCoBan_;
    tt.tuoiKhachHang = khachHang_->getTuoi();
    tt.mucRuiRoNgheNghiep = khachHang_->getMucRuiRoNgheNghiep();
    tt.thoiHanThang = thoiHanThang_;
    tt.heSoLoaiHopDong = heSoLoaiHopDong;
    return tt;
}

void HopDongBaoHiem::setCongThucPhi(std::unique_ptr<CongThucPhi> congThucMoi) {
    if (!congThucMoi) {
        throw std::invalid_argument("Cong thuc tinh phi khong duoc rong.");
    }
    if (trangThai_ != DANG_HIEU_LUC) {
        throw std::logic_error("Chi co the doi cong thuc tinh phi cho hop dong dang hieu luc.");
    }
    congThucPhi_ = std::move(congThucMoi);
}

bool HopDongBaoHiem::coTheChuyenTrangThai(TrangThaiHopDong trangThaiMoi) const {
    if (trangThai_ == trangThaiMoi) {
        return false;
    }
    // Chi hop dong DANG_HIEU_LUC moi co the chuyen sang HET_HAN hoac DA_HUY;
    // HET_HAN va DA_HUY la cac trang thai ket thuc.
    if (trangThai_ == DANG_HIEU_LUC) {
        return trangThaiMoi == HET_HAN || trangThaiMoi == DA_HUY;
    }
    return false;
}

void HopDongBaoHiem::chuyenTrangThai(TrangThaiHopDong trangThaiMoi) {
    if (trangThai_ == trangThaiMoi) {
        throw std::logic_error("Hop dong hien da o trang thai '" +
                               tenTrangThaiHopDong(trangThaiMoi) + "'.");
    }
    if (!coTheChuyenTrangThai(trangThaiMoi)) {
        throw std::logic_error("Khong the chuyen trang thai hop dong tu '" +
                               tenTrangThaiHopDong(trangThai_) + "' sang '" +
                               tenTrangThaiHopDong(trangThaiMoi) + "'.");
    }
    trangThai_ = trangThaiMoi;
}

bool HopDongBaoHiem::kiemTraDieuKien(LoaiSuKien /*loaiSuKien*/,
                                     const NgayThang& ngaySuKien,
                                     std::string& lyDoTuChoi) const {
    if (trangThai_ != DANG_HIEU_LUC) {
        lyDoTuChoi = "Hop dong khong con hieu luc (Trang thai: " +
                     tenTrangThaiHopDong(trangThai_) + ").";
        return false;
    }
    if (!ngaySuKien.hopLe()) {
        lyDoTuChoi = "Ngay xay ra su kien khong hop le.";
        return false;
    }
    NgayThang ngayKetThuc = getNgayKetThuc();
    if (ngaySuKien < ngayBatDau_ || ngaySuKien > ngayKetThuc) {
        lyDoTuChoi = "Ngay su kien (" + ngaySuKien.toString() +
                     ") nam ngoai thoi han hieu luc (" +
                     ngayBatDau_.toString() + " - " + ngayKetThuc.toString() + ").";
        return false;
    }
    lyDoTuChoi.clear();
    return true;
}

std::string HopDongBaoHiem::thongTinChiTiet() const {
    std::ostringstream oss;
    oss << "Ma HD       : " << maHopDong_ << "\n"
        << "Loai HD     : " << tenLoaiHopDong(loaiHopDong()) << "\n"
        << "Trang thai  : " << tenTrangThaiHopDong(trangThai_) << "\n"
        << "Khach hang  : " << khachHang_->moTaTomTat() << "\n"
        << "Hieu luc    : " << ngayBatDau_.toString() << " -> " << getNgayKetThuc().toString()
        << " (" << thoiHanThang_ << " thang / " << soNgayHieuLuc() << " ngay)\n"
        << "Cong thuc   : " << congThucPhi_->tenCongThuc() << "\n"
        << "Phi co ban  : " << dinhDangTien(phiCoBan_) << "/nam\n"
        << "Phi thuc thu: " << dinhDangTien(tinhPhi()) << "\n"
        << "So tien BH  : " << dinhDangTien(soTienBaoHiem_) << "\n"
        << "Han muc BT  : " << dinhDangTien(mucBoiThuongToiDa()) << "\n"
        << "Su kien BH  : " << noiDanhSachSuKien(suKienDuocBaoHiem());
    return oss.str();
}
