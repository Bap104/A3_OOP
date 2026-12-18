#include "BaoHiemSucKhoeCaoCap.h"

#include <sstream>
#include <stdexcept>
#include <utility>

BaoHiemSucKhoeCaoCap::BaoHiemSucKhoeCaoCap(const std::string& maHopDong,
                                           const KhachHang* khachHang,
                                           std::unique_ptr<CongThucPhi> congThucPhi,
                                           double phiCoBan,
                                           double soTienBaoHiem,
                                           const NgayThang& ngayBatDau,
                                           int thoiHanThang,
                                           const std::string& nguoiThuHuong,
                                           bool baoLanhQuocTe,
                                           double hanMucBoSungNgoaiTru)
    : BaoHiemSucKhoe(maHopDong, khachHang, std::move(congThucPhi), phiCoBan,
                     soTienBaoHiem, ngayBatDau, thoiHanThang,
                     nguoiThuHuong, 1.0),
      baoLanhQuocTe_(baoLanhQuocTe),
      hanMucBoSungNgoaiTru_(lamTronTien(hanMucBoSungNgoaiTru)) {
    if (hanMucBoSungNgoaiTru_ < 0.0) {
        throw std::invalid_argument("Han muc bo sung ngoai tru khong duoc am.");
    }
}

double BaoHiemSucKhoeCaoCap::tinhPhi() const {
    // Goi cao cap: he so 1.90 neu co bao lanh quoc te, nguoc lai 1.70;
    // phu phi +10% neu khach hang co tien su benh
    double heSo = baoLanhQuocTe_ ? 1.90 : 1.70;
    double phi = congThucPhi_->tinhPhi(taoThongTinTinhPhi(heSo));
    if (khachHang_->coTienSuBenh()) {
        phi *= 1.10;
    }
    return lamTronTien(phi);
}

double BaoHiemSucKhoeCaoCap::mucBoiThuongToiDa() const {
    return lamTronTien(BaoHiemSucKhoe::mucBoiThuongToiDa() + hanMucBoSungNgoaiTru_);
}

LoaiHopDong BaoHiemSucKhoeCaoCap::loaiHopDong() const {
    return SUC_KHOE_CAO_CAP;
}

std::vector<LoaiSuKien> BaoHiemSucKhoeCaoCap::suKienDuocBaoHiem() const {
    std::vector<LoaiSuKien> ds = BaoHiemSucKhoe::suKienDuocBaoHiem();
    ds.push_back(DIEU_TRI_NGOAI_TRU);
    return ds;
}

bool BaoHiemSucKhoeCaoCap::kiemTraDieuKien(LoaiSuKien loaiSuKien,
                                            const NgayThang& ngaySuKien,
                                            std::string& lyDoTuChoi) const {
    return BaoHiemSucKhoe::kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi);
}

std::string BaoHiemSucKhoeCaoCap::thongTinChiTiet() const {
    std::ostringstream oss;
    oss << BaoHiemSucKhoe::thongTinChiTiet() << "\n"
        << "Bao lanh QT    : " << (baoLanhQuocTe_ ? "Co" : "Khong") << "\n"
        << "Bo sung ngoai tru: " << dinhDangTien(hanMucBoSungNgoaiTru_);
    return oss.str();
}
