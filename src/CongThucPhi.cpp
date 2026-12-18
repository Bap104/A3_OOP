#include "CongThucPhi.h"

// -------------------- CongThucTheoTuoi --------------------
double CongThucTheoTuoi::heSoTuoi(int tuoi) const {
    if (tuoi < 18) return 0.85;
    if (tuoi <= 35) return 1.00;
    if (tuoi <= 50) return 1.25;
    if (tuoi <= 65) return 1.60;
    return 2.10;
}

double CongThucTheoTuoi::tinhPhi(const ThongTinTinhPhi& thongTin) const {
    double tyLeThoiHan = static_cast<double>(thongTin.thoiHanThang) / 12.0;
    return thongTin.phiCoBan * thongTin.heSoLoaiHopDong *
           heSoTuoi(thongTin.tuoiKhachHang) * tyLeThoiHan;
}

LoaiCongThucPhi CongThucTheoTuoi::loaiCongThuc() const {
    return THEO_TUOI;
}

std::string CongThucTheoTuoi::tenCongThuc() const {
    return tenLoaiCongThucPhi(THEO_TUOI);
}

std::string CongThucTheoTuoi::moTaCongThuc() const {
    return "Phi = PhiCoBan * HeSoLoaiHD * HeSoTuoi (<18:0.85, 18-35:1.0, 36-50:1.25, 51-65:1.6, >65:2.1) * (ThoiHan/12)";
}

std::unique_ptr<CongThucPhi> CongThucTheoTuoi::clone() const {
    return std::make_unique<CongThucTheoTuoi>(*this);
}

// -------------------- CongThucTheoNgheNghiep --------------------
double CongThucTheoNgheNghiep::heSoNghe(int muc) const {
    switch (muc) {
        case 1: return 1.00;
        case 2: return 1.35;
        case 3: return 1.85;
        default: return 1.35;
    }
}

double CongThucTheoNgheNghiep::tinhPhi(const ThongTinTinhPhi& thongTin) const {
    double tyLeThoiHan = static_cast<double>(thongTin.thoiHanThang) / 12.0;
    return thongTin.phiCoBan * thongTin.heSoLoaiHopDong *
           heSoNghe(thongTin.mucRuiRoNgheNghiep) * tyLeThoiHan;
}

LoaiCongThucPhi CongThucTheoNgheNghiep::loaiCongThuc() const {
    return THEO_NGHE_NGHIEP;
}

std::string CongThucTheoNgheNghiep::tenCongThuc() const {
    return tenLoaiCongThucPhi(THEO_NGHE_NGHIEP);
}

std::string CongThucTheoNgheNghiep::moTaCongThuc() const {
    return "Phi = PhiCoBan * HeSoLoaiHD * HeSoNghe (Thap:1.0, TB:1.35, Cao:1.85) * (ThoiHan/12)";
}

std::unique_ptr<CongThucPhi> CongThucTheoNgheNghiep::clone() const {
    return std::make_unique<CongThucTheoNgheNghiep>(*this);
}

// -------------------- CongThucTheoThoiHan --------------------
double CongThucTheoThoiHan::heSoThoiHan(int thoiHanThang) const {
    if (thoiHanThang <= 12) return 1.10;
    if (thoiHanThang <= 36) return 1.00;
    if (thoiHanThang <= 60) return 0.90;
    return 0.80;
}

double CongThucTheoThoiHan::tinhPhi(const ThongTinTinhPhi& thongTin) const {
    double tyLeThoiHan = static_cast<double>(thongTin.thoiHanThang) / 12.0;
    return thongTin.phiCoBan * thongTin.heSoLoaiHopDong *
           heSoThoiHan(thongTin.thoiHanThang) * tyLeThoiHan;
}

LoaiCongThucPhi CongThucTheoThoiHan::loaiCongThuc() const {
    return THEO_THOI_HAN;
}

std::string CongThucTheoThoiHan::tenCongThuc() const {
    return tenLoaiCongThucPhi(THEO_THOI_HAN);
}

std::string CongThucTheoThoiHan::moTaCongThuc() const {
    return "Phi = PhiCoBan * HeSoLoaiHD * HeSoThoiHan (<=12t:1.1, <=36t:1.0, <=60t:0.9, >60t:0.8) * (ThoiHan/12)";
}

std::unique_ptr<CongThucPhi> CongThucTheoThoiHan::clone() const {
    return std::make_unique<CongThucTheoThoiHan>(*this);
}
