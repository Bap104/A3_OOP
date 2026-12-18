#include "BaoHiemXeCoGioi.h"

#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <utility>

BaoHiemXeCoGioi::BaoHiemXeCoGioi(const std::string& maHopDong,
                                 const KhachHang* khachHang,
                                 std::unique_ptr<CongThucPhi> congThucPhi,
                                 double phiCoBan,
                                 double soTienBaoHiem,
                                 const NgayThang& ngayBatDau,
                                 int thoiHanThang,
                                 const std::string& bienSoXe,
                                 const std::string& loaiXe,
                                 double giaTriXe,
                                 double mucKhauTru)
    : HopDongBaoHiem(maHopDong, khachHang, std::move(congThucPhi), phiCoBan,
                     soTienBaoHiem, ngayBatDau, thoiHanThang),
      bienSoXe_(bienSoXe),
      loaiXe_(loaiXe),
      giaTriXe_(lamTronTien(giaTriXe)),
      mucKhauTru_(lamTronTien(mucKhauTru)) {
    if (bienSoXe_.empty() || loaiXe_.empty()) {
        throw std::invalid_argument("Bien so xe va loai xe khong duoc rong.");
    }
    if (giaTriXe_ <= 0.0) {
        throw std::invalid_argument("Gia tri xe phai lon hon 0.");
    }
    if (mucKhauTru_ < 0.0) {
        throw std::invalid_argument("Muc khau tru khong duoc am.");
    }
}

double BaoHiemXeCoGioi::heSoLoaiXe() const {
    std::string lower = chuyenChuThuong(loaiXe_);
    if (lower.find("may") != std::string::npos) return 0.80;
    if (lower.find("tai") != std::string::npos) return 1.50;
    if (lower.find("o to") != std::string::npos || lower.find("oto") != std::string::npos) return 1.20;
    return 1.10;
}

double BaoHiemXeCoGioi::tinhPhi() const {
    // He so xe co gioi = 1.15 * heSoLoaiXe
    return lamTronTien(congThucPhi_->tinhPhi(taoThongTinTinhPhi(1.15 * heSoLoaiXe())));
}

double BaoHiemXeCoGioi::mucBoiThuongToiDa() const {
    double gioiHan = std::min(soTienBaoHiem_, giaTriXe_) - mucKhauTru_;
    return (gioiHan > 0.0) ? lamTronTien(gioiHan) : 0.0;
}

LoaiHopDong BaoHiemXeCoGioi::loaiHopDong() const {
    return XE_CO_GIOI;
}

std::vector<LoaiSuKien> BaoHiemXeCoGioi::suKienDuocBaoHiem() const {
    return {TAI_NAN_GIAO_THONG, MAT_CAP_XE, THIEN_TAI_XE};
}

bool BaoHiemXeCoGioi::kiemTraDieuKien(LoaiSuKien loaiSuKien,
                                       const NgayThang& ngaySuKien,
                                       std::string& lyDoTuChoi) const {
    if (!HopDongBaoHiem::kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi)) {
        return false;
    }
    if (!suKienThuocDanhSach(loaiSuKien, suKienDuocBaoHiem())) {
        lyDoTuChoi = "Su kien '" + tenLoaiSuKien(loaiSuKien) +
                     "' khong thuoc pham vi Bao hiem Xe co gioi.";
        return false;
    }
    if (mucBoiThuongToiDa() <= 0.0) {
        lyDoTuChoi = "Han muc boi thuong toi da bang 0 (muc khau tru lon hon gia tri bao hiem).";
        return false;
    }
    return true;
}

std::string BaoHiemXeCoGioi::thongTinChiTiet() const {
    std::ostringstream oss;
    oss << HopDongBaoHiem::thongTinChiTiet() << "\n"
        << "Bien so xe     : " << bienSoXe_ << "\n"
        << "Loai xe        : " << loaiXe_ << "\n"
        << "Gia tri xe     : " << dinhDangTien(giaTriXe_) << "\n"
        << "Muc khau tru   : " << dinhDangTien(mucKhauTru_);
    return oss.str();
}
