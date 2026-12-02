#include "YeuCauBoiThuong.h"

#include <sstream>
#include <stdexcept>
#include <utility>

YeuCauBoiThuong::YeuCauBoiThuong(std::string maYeuCau,
                                 std::string maHopDong,
                                 LoaiSuKien loaiSuKien,
                                 NgayThang ngaySuKien,
                                 double soTienYeuCau,
                                 std::string moTaSuKien)
    : maYeuCau_(std::move(maYeuCau)),
      maHopDong_(std::move(maHopDong)),
      loaiSuKien_(loaiSuKien),
      ngaySuKien_(ngaySuKien),
      soTienYeuCau_(soTienYeuCau),
      moTaSuKien_(std::move(moTaSuKien)),
      trangThai_(TrangThaiYeuCau::CHO_XET_DUYET),
      soTienDuocDuyet_(0.0) {
    if (maYeuCau_.empty() || maHopDong_.empty()) {
        throw std::invalid_argument("Ma yeu cau va ma hop dong khong duoc rong.");
    }
    if (!ngaySuKien_.hopLe()) {
        throw std::invalid_argument("Ngay xay ra su kien khong hop le.");
    }
    if (soTienYeuCau_ <= 0.0) {
        throw std::invalid_argument("So tien yeu cau boi thuong phai lon hon 0.");
    }
}

const std::string& YeuCauBoiThuong::getMaYeuCau() const { return maYeuCau_; }
const std::string& YeuCauBoiThuong::getMaHopDong() const { return maHopDong_; }
LoaiSuKien YeuCauBoiThuong::getLoaiSuKien() const { return loaiSuKien_; }
const NgayThang& YeuCauBoiThuong::getNgaySuKien() const { return ngaySuKien_; }
double YeuCauBoiThuong::getSoTienYeuCau() const { return soTienYeuCau_; }
const std::string& YeuCauBoiThuong::getMoTaSuKien() const { return moTaSuKien_; }
TrangThaiYeuCau YeuCauBoiThuong::getTrangThai() const { return trangThai_; }
double YeuCauBoiThuong::getSoTienDuocDuyet() const { return soTienDuocDuyet_; }
const std::string& YeuCauBoiThuong::getLyDoKetQua() const { return lyDoKetQua_; }

void YeuCauBoiThuong::duyet(double soTienDuyet, const std::string& ghiChu) {
    if (trangThai_ != TrangThaiYeuCau::CHO_XET_DUYET) {
        throw std::logic_error("Yeu cau nay da duoc xet duyet truoc do.");
    }
    if (soTienDuyet < 0.0) {
        throw std::invalid_argument("So tien duoc duyet khong duoc am.");
    }
    trangThai_ = TrangThaiYeuCau::DA_DUYET;
    soTienDuocDuyet_ = soTienDuyet;
    lyDoKetQua_ = ghiChu;
}

void YeuCauBoiThuong::tuChoi(const std::string& lyDo) {
    if (trangThai_ != TrangThaiYeuCau::CHO_XET_DUYET) {
        throw std::logic_error("Yeu cau nay da duoc xet duyet truoc do.");
    }
    trangThai_ = TrangThaiYeuCau::TU_CHOI;
    soTienDuocDuyet_ = 0.0;
    lyDoKetQua_ = lyDo;
}

std::string YeuCauBoiThuong::thongTinChiTiet() const {
    std::ostringstream oss;
    oss << "Ma YC       : " << maYeuCau_ << "\n"
        << "Ma HD       : " << maHopDong_ << "\n"
        << "Su kien     : " << tenLoaiSuKien(loaiSuKien_) << "\n"
        << "Ngay su kien: " << ngaySuKien_.toString() << "\n"
        << "Tien yeu cau: " << dinhDangTien(soTienYeuCau_) << "\n"
        << "Mo ta       : " << (moTaSuKien_.empty() ? "(Khong co)" : moTaSuKien_) << "\n"
        << "Trang thai  : " << tenTrangThaiYeuCau(trangThai_);
    if (trangThai_ == TrangThaiYeuCau::DA_DUYET) {
        oss << "\nTien duyet  : " << dinhDangTien(soTienDuocDuyet_)
            << "\nGhi chu     : " << lyDoKetQua_;
    } else if (trangThai_ == TrangThaiYeuCau::TU_CHOI) {
        oss << "\nLy do       : " << lyDoKetQua_;
    }
    return oss.str();
}
