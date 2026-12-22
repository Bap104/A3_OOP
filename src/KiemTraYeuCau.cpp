#include "KiemTraYeuCau.h"

#include <cctype>
#include <cmath>
#include <sstream>

void KetQuaKiemTraYeuCau::themLoi(const std::string& thongBao) {
    if (!thongBao.empty()) {
        hopLe = false;
        danhSachLoi.push_back(thongBao);
    }
}

std::string KetQuaKiemTraYeuCau::loiDauTien() const {
    return danhSachLoi.empty() ? "" : danhSachLoi.front();
}

std::string KetQuaKiemTraYeuCau::tomTat() const {
    if (hopLe) {
        return "Du lieu yeu cau boi thuong hop le.";
    }
    std::ostringstream oss;
    oss << "Du lieu yeu cau khong hop le (" << danhSachLoi.size() << " loi): ";
    for (std::size_t i = 0; i < danhSachLoi.size(); ++i) {
        if (i > 0) {
            oss << "; ";
        }
        oss << danhSachLoi[i];
    }
    return oss.str();
}

bool KiemTraYeuCau::laLoaiSuKienHopLe(LoaiSuKien loai) {
    int giaTri = static_cast<int>(loai);
    return giaTri >= static_cast<int>(TU_VONG) &&
           giaTri <= static_cast<int>(THIEN_TAI_XE);
}

bool KiemTraYeuCau::coKyTuDieuKhien(const std::string& chuoi) {
    for (char ch : chuoi) {
        unsigned char uch = static_cast<unsigned char>(ch);
        if (std::iscntrl(uch)) {
            return true;
        }
    }
    return false;
}

bool KiemTraYeuCau::kiemTraMaHopDong(const std::string& maHopDong, std::string& lyDoLoi) {
    std::string daCat = xoaKhoangTrang(maHopDong);
    if (daCat.empty()) {
        lyDoLoi = "Ma hop dong khong duoc de trong hoac chi chua khoang trang.";
        return false;
    }
    if (coKyTuDieuKhien(daCat)) {
        lyDoLoi = "Ma hop dong chua ky tu dieu khien khong hop le.";
        return false;
    }
    for (char ch : daCat) {
        if (std::isspace(static_cast<unsigned char>(ch))) {
            lyDoLoi = "Ma hop dong khong duoc chua khoang trang o giua.";
            return false;
        }
    }
    lyDoLoi.clear();
    return true;
}

bool KiemTraYeuCau::kiemTraSoTien(double soTien,
                                  std::string& lyDoLoi,
                                  double toiThieu,
                                  double toiDa) {
    if (!std::isfinite(soTien)) {
        lyDoLoi = "So tien yeu cau khong phai gia tri so huu han hop le.";
        return false;
    }
    if (!std::isfinite(toiThieu) || !std::isfinite(toiDa) || toiThieu <= 0.0 || toiDa < toiThieu) {
        lyDoLoi = "Nguong kiem tra so tien khong hop le.";
        return false;
    }
    double tienLamTron = lamTronTien(soTien);
    if (tienLamTron <= 0.0) {
        lyDoLoi = "So tien yeu cau boi thuong phai lon hon 0.";
        return false;
    }
    if (tienLamTron < lamTronTien(toiThieu)) {
        lyDoLoi = "So tien yeu cau thap hon muc toi thieu cho phep (" +
                  dinhDangTien(toiThieu) + ").";
        return false;
    }
    if (tienLamTron > lamTronTien(toiDa)) {
        lyDoLoi = "So tien yeu cau vuot qua nguong toi da he thong (" +
                  dinhDangTien(toiDa) + ").";
        return false;
    }
    lyDoLoi.clear();
    return true;
}

bool KiemTraYeuCau::kiemTraNgaySuKien(const NgayThang& ngaySuKien, std::string& lyDoLoi) {
    if (!ngaySuKien.hopLe()) {
        lyDoLoi = "Ngay xay ra su kien (" + ngaySuKien.toString() +
                  ") khong ton tai tren lich hoac nam ngoai pham vi 1900-2100.";
        return false;
    }
    lyDoLoi.clear();
    return true;
}

bool KiemTraYeuCau::kiemTraMoTa(const std::string& moTa,
                                std::string& lyDoLoi,
                                std::size_t doDaiToiDa) {
    if (moTa.size() > doDaiToiDa) {
        std::ostringstream oss;
        oss << "Mo ta su kien vuot qua do dai toi da (" << doDaiToiDa << " ky tu).";
        lyDoLoi = oss.str();
        return false;
    }
    if (coKyTuDieuKhien(moTa)) {
        lyDoLoi = "Mo ta su kien chua ky tu dieu khien khong hop le.";
        return false;
    }
    lyDoLoi.clear();
    return true;
}

bool KiemTraYeuCau::kiemTraLyDoTuChoi(const std::string& lyDo, std::string& lyDoLoi) {
    std::string daCat = xoaKhoangTrang(lyDo);
    if (daCat.empty()) {
        lyDoLoi = "Ly do tu choi khong duoc de trong hoac chi chua khoang trang.";
        return false;
    }
    if (coKyTuDieuKhien(daCat)) {
        lyDoLoi = "Ly do tu choi chua ky tu dieu khien khong hop le.";
        return false;
    }
    lyDoLoi.clear();
    return true;
}

KetQuaKiemTraYeuCau KiemTraYeuCau::kiemTraDuLieu(const DuLieuYeuCauBoiThuong& duLieu,
                                                 double soTienToiThieu,
                                                 double soTienToiDa) {
    KetQuaKiemTraYeuCau kq;
    std::string loi;

    if (!kiemTraMaHopDong(duLieu.maHopDong, loi)) {
        kq.themLoi(loi);
    }
    if (!laLoaiSuKienHopLe(duLieu.loaiSuKien)) {
        kq.themLoi("Loai su kien bao hiem khong hop le.");
    }
    if (!kiemTraNgaySuKien(duLieu.ngaySuKien, loi)) {
        kq.themLoi(loi);
    }
    if (!kiemTraSoTien(duLieu.soTienYeuCau, loi, soTienToiThieu, soTienToiDa)) {
        kq.themLoi(loi);
    }
    if (!kiemTraMoTa(duLieu.moTaSuKien, loi)) {
        kq.themLoi(loi);
    }

    return kq;
}

KetQuaKiemTraYeuCau KiemTraYeuCau::kiemTraDoiTuong(const YeuCauBoiThuong& yeuCau) {
    KetQuaKiemTraYeuCau kq;
    if (xoaKhoangTrang(yeuCau.getMaYeuCau()).empty()) {
        kq.themLoi("Ma yeu cau khong duoc de trong hoac chi chua khoang trang.");
    }

    DuLieuYeuCauBoiThuong duLieu;
    duLieu.maHopDong = yeuCau.getMaHopDong();
    duLieu.loaiSuKien = yeuCau.getLoaiSuKien();
    duLieu.ngaySuKien = yeuCau.getNgaySuKien();
    duLieu.soTienYeuCau = yeuCau.getSoTienYeuCau();
    duLieu.moTaSuKien = yeuCau.getMoTaSuKien();

    KetQuaKiemTraYeuCau kqDuLieu = kiemTraDuLieu(duLieu);
    for (const std::string& loi : kqDuLieu.danhSachLoi) {
        kq.themLoi(loi);
    }
    return kq;
}

bool KiemTraYeuCau::laYeuCauTrungLap(
    const DuLieuYeuCauBoiThuong& duLieu,
    const std::vector<const YeuCauBoiThuong*>& danhSachHienCo) {
    double tienMoi = lamTronTien(duLieu.soTienYeuCau);
    for (const YeuCauBoiThuong* yc : danhSachHienCo) {
        if (yc == nullptr) {
            continue;
        }
        if (yc->getTrangThai() == TU_CHOI) {
            continue;
        }
        bool cungHD = bangKhongPhanBietHoaThuong(yc->getMaHopDong(), duLieu.maHopDong);
        bool cungSuKien = (yc->getLoaiSuKien() == duLieu.loaiSuKien);
        bool cungNgay = (yc->getNgaySuKien() == duLieu.ngaySuKien);
        bool cungSoTien = (lamTronTien(yc->getSoTienYeuCau()) == tienMoi);
        if (cungHD && cungSuKien && cungNgay && cungSoTien) {
            return true;
        }
    }
    return false;
}
