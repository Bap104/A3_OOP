#include "BaoHiemSucKhoe.h"

#include <sstream>
#include <stdexcept>
#include <utility>

BaoHiemSucKhoe::BaoHiemSucKhoe(const std::string& maHopDong,
                               const KhachHang* khachHang,
                               std::unique_ptr<CongThucPhi> congThucPhi,
                               double phiCoBan,
                               double soTienBaoHiem,
                               const NgayThang& ngayBatDau,
                               int thoiHanThang,
                               const std::string& nguoiThuHuong,
                               double tyLeChiTra)
    : BaoHiemNhanTho(maHopDong, khachHang, std::move(congThucPhi), phiCoBan,
                     soTienBaoHiem, ngayBatDau, thoiHanThang, nguoiThuHuong),
      tyLeChiTra_(tyLeChiTra) {
    if (tyLeChiTra_ <= 0.0 || tyLeChiTra_ > 1.0) {
        throw std::invalid_argument("Ty le chi tra phai trong khoang (0, 1].");
    }
}

double BaoHiemSucKhoe::tinhPhi() const {
    // He so loai Bao hiem Suc khoe = 1.35; phu phi +15% neu co tien su benh
    double phi = congThucPhi_->tinhPhi(taoThongTinTinhPhi(1.35));
    if (khachHang_->coTienSuBenh()) {
        phi *= 1.15;
    }
    return lamTronTien(phi);
}

double BaoHiemSucKhoe::mucBoiThuongToiDa() const {
    return lamTronTien(soTienBaoHiem_ * tyLeChiTra_);
}

LoaiHopDong BaoHiemSucKhoe::loaiHopDong() const {
    return SUC_KHOE;
}

std::vector<LoaiSuKien> BaoHiemSucKhoe::suKienDuocBaoHiem() const {
    std::vector<LoaiSuKien> ds = BaoHiemNhanTho::suKienDuocBaoHiem();
    ds.push_back(NAM_VIEN);
    ds.push_back(PHAU_THUAT);
    return ds;
}

bool BaoHiemSucKhoe::kiemTraDieuKien(LoaiSuKien loaiSuKien,
                                      const NgayThang& ngaySuKien,
                                      std::string& lyDoTuChoi) const {
    if (!BaoHiemNhanTho::kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi)) {
        return false;
    }
    if (mucBoiThuongToiDa() <= 0.0) {
        lyDoTuChoi = "Han muc boi thuong cua hop dong suc khoe khong hop le.";
        return false;
    }
    return true;
}

std::string BaoHiemSucKhoe::thongTinChiTiet() const {
    std::ostringstream oss;
    oss << BaoHiemNhanTho::thongTinChiTiet() << "\n"
        << "Ty le chi tra  : " << static_cast<int>(tyLeChiTra_ * 100.0 + 0.5) << "%";
    return oss.str();
}
