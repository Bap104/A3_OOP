#include "BaoHiemNhanTho.h"

#include <sstream>
#include <stdexcept>
#include <utility>

BaoHiemNhanTho::BaoHiemNhanTho(const std::string& maHopDong,
                               const KhachHang* khachHang,
                               std::unique_ptr<CongThucPhi> congThucPhi,
                               double phiCoBan,
                               double soTienBaoHiem,
                               const NgayThang& ngayBatDau,
                               int thoiHanThang,
                               const std::string& nguoiThuHuong)
    : HopDongBaoHiem(maHopDong, khachHang, std::move(congThucPhi), phiCoBan,
                     soTienBaoHiem, ngayBatDau, thoiHanThang),
      nguoiThuHuong_(nguoiThuHuong) {
    if (nguoiThuHuong_.empty()) {
        throw std::invalid_argument("Nguoi thu huong khong duoc rong.");
    }
}

double BaoHiemNhanTho::tinhPhi() const {
    // He so loai hop dong Bao hiem Nhan tho = 1.20
    return lamTronTien(congThucPhi_->tinhPhi(taoThongTinTinhPhi(1.20)));
}

double BaoHiemNhanTho::mucBoiThuongToiDa() const {
    return lamTronTien(soTienBaoHiem_);
}

LoaiHopDong BaoHiemNhanTho::loaiHopDong() const {
    return NHAN_THO;
}

std::vector<LoaiSuKien> BaoHiemNhanTho::suKienDuocBaoHiem() const {
    return {TU_VONG, THUONG_TAT_VINH_VIEN};
}

bool BaoHiemNhanTho::kiemTraDieuKien(LoaiSuKien loaiSuKien,
                                      const NgayThang& ngaySuKien,
                                      std::string& lyDoTuChoi) const {
    if (!HopDongBaoHiem::kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi)) {
        return false;
    }
    if (!suKienThuocDanhSach(loaiSuKien, suKienDuocBaoHiem())) {
        lyDoTuChoi = "Su kien '" + tenLoaiSuKien(loaiSuKien) +
                     "' khong thuoc pham vi " + tenLoaiHopDong(loaiHopDong()) + ".";
        return false;
    }
    return true;
}

std::string BaoHiemNhanTho::thongTinChiTiet() const {
    std::ostringstream oss;
    oss << HopDongBaoHiem::thongTinChiTiet() << "\n"
        << "Nguoi thu huong: " << nguoiThuHuong_;
    return oss.str();
}
