#include "YeuCauBoiThuong.h"

#include <sstream>
#include <stdexcept>

YeuCauBoiThuong::YeuCauBoiThuong(const std::string& maYeuCau,
                                 const std::string& maHopDong,
                                 LoaiSuKien loaiSuKien,
                                 const NgayThang& ngaySuKien,
                                 double soTienYeuCau,
                                 const std::string& moTaSuKien)
    : maYeuCau_(maYeuCau),
      maHopDong_(maHopDong),
      loaiSuKien_(loaiSuKien),
      ngaySuKien_(ngaySuKien),
      soTienYeuCau_(lamTronTien(soTienYeuCau)),
      moTaSuKien_(moTaSuKien),
      trangThai_(CHO_XET_DUYET),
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

void YeuCauBoiThuong::duyet(double soTienDuyet, const std::string& ghiChu) {
    if (trangThai_ != CHO_XET_DUYET) {
        throw std::logic_error("Yeu cau nay da duoc xet duyet truoc do.");
    }
    double tienLamTron = lamTronTien(soTienDuyet);
    if (tienLamTron < 0.0) {
        throw std::invalid_argument("So tien duoc duyet khong duoc am.");
    }
    trangThai_ = DA_DUYET;
    soTienDuocDuyet_ = tienLamTron;
    lyDoKetQua_ = ghiChu;
}

void YeuCauBoiThuong::tuChoi(const std::string& lyDo) {
    if (trangThai_ != CHO_XET_DUYET) {
        throw std::logic_error("Yeu cau nay da duoc xet duyet truoc do.");
    }
    trangThai_ = TU_CHOI;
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
    if (trangThai_ == DA_DUYET) {
        oss << "\nTien duyet  : " << dinhDangTien(soTienDuocDuyet_)
            << "\nGhi chu     : " << lyDoKetQua_;
    } else if (trangThai_ == TU_CHOI) {
        oss << "\nLy do       : " << lyDoKetQua_;
    }
    return oss.str();
}
