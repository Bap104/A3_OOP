#include "Types.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace {
bool laNamNhuan(int nam) {
    return (nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0);
}

int soNgayTrongThang(int thang, int nam) {
    switch (thang) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return laNamNhuan(nam) ? 29 : 28;
        default:
            return 0;
    }
}
} // namespace

bool NgayThang::hopLe() const {
    if (nam < 1900 || nam > 2100) {
        return false;
    }
    if (thang < 1 || thang > 12) {
        return false;
    }
    int maxNgay = soNgayTrongThang(thang, nam);
    return ngay >= 1 && ngay <= maxNgay;
}

NgayThang NgayThang::congThang(int soThang) const {
    int tongThang = (nam * 12 + (thang - 1)) + soThang;
    int namMoi = tongThang / 12;
    int thangMoi = (tongThang % 12) + 1;
    if (tongThang < 0) {
        namMoi -= 1;
        thangMoi += 12;
    }
    int maxNgay = soNgayTrongThang(thangMoi, namMoi);
    int ngayMoi = std::min(ngay, maxNgay);
    return NgayThang{ngayMoi, thangMoi, namMoi};
}

std::string NgayThang::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << ngay << "/"
        << std::setw(2) << thang << "/"
        << std::setw(4) << nam;
    return oss.str();
}

bool NgayThang::operator<(const NgayThang& other) const {
    if (nam != other.nam) return nam < other.nam;
    if (thang != other.thang) return thang < other.thang;
    return ngay < other.ngay;
}

bool NgayThang::operator<=(const NgayThang& other) const {
    return (*this < other) || (*this == other);
}

bool NgayThang::operator>(const NgayThang& other) const {
    return other < *this;
}

bool NgayThang::operator>=(const NgayThang& other) const {
    return !(*this < other);
}

bool NgayThang::operator==(const NgayThang& other) const {
    return ngay == other.ngay && thang == other.thang && nam == other.nam;
}

std::string tenLoaiHopDong(LoaiHopDong loai) {
    switch (loai) {
        case LoaiHopDong::NHAN_THO: return "Bao hiem Nhan tho";
        case LoaiHopDong::SUC_KHOE: return "Bao hiem Suc khoe";
        case LoaiHopDong::SUC_KHOE_CAO_CAP: return "Bao hiem Suc khoe Cao cap";
        case LoaiHopDong::XE_CO_GIOI: return "Bao hiem Xe co gioi";
    }
    return "Khong xac dinh";
}

std::string tenLoaiCongThucPhi(LoaiCongThucPhi loai) {
    switch (loai) {
        case LoaiCongThucPhi::THEO_TUOI: return "Cong thuc theo tuoi";
        case LoaiCongThucPhi::THEO_NGHE_NGHIEP: return "Cong thuc theo muc rui ro nghe nghiep";
        case LoaiCongThucPhi::THEO_THOI_HAN: return "Cong thuc theo thoi han hop dong";
    }
    return "Khong xac dinh";
}

std::string tenLoaiSuKien(LoaiSuKien loai) {
    switch (loai) {
        case LoaiSuKien::TU_VONG: return "Tu vong";
        case LoaiSuKien::THUONG_TAT_VINH_VIEN: return "Thuong tat vinh vien";
        case LoaiSuKien::NAM_VIEN: return "Nam vien dieu tri noi tru";
        case LoaiSuKien::PHAU_THUAT: return "Phau thuat";
        case LoaiSuKien::DIEU_TRI_NGOAI_TRU: return "Dieu tri ngoai tru";
        case LoaiSuKien::TAI_NAN_GIAO_THONG: return "Tai nan giao thong";
        case LoaiSuKien::MAT_CAP_XE: return "Mat cap xe";
        case LoaiSuKien::THIEN_TAI_XE: return "Thien tai gay hu hong xe";
    }
    return "Khong xac dinh";
}

std::string tenTrangThaiHopDong(TrangThaiHopDong tt) {
    switch (tt) {
        case TrangThaiHopDong::DANG_HIEU_LUC: return "Dang hieu luc";
        case TrangThaiHopDong::HET_HAN: return "Het han";
        case TrangThaiHopDong::DA_HUY: return "Da huy";
    }
    return "Khong xac dinh";
}

std::string tenTrangThaiYeuCau(TrangThaiYeuCau tt) {
    switch (tt) {
        case TrangThaiYeuCau::CHO_XET_DUYET: return "Cho xet duyet";
        case TrangThaiYeuCau::DA_DUYET: return "Da duyet";
        case TrangThaiYeuCau::TU_CHOI: return "Tu choi";
    }
    return "Khong xac dinh";
}

std::string tenMucRuiRoNghe(int muc) {
    switch (muc) {
        case 1: return "Thap (Van phong / Giao duc)";
        case 2: return "Trung binh (Ky thuat / Dich vu)";
        case 3: return "Cao (Xay dung / Ham mo / Van tai nang)";
        default: return "Khong xac dinh";
    }
}

std::string dinhDangTien(double soTien) {
    long long lamTron = static_cast<long long>(std::llround(soTien));
    bool am = lamTron < 0;
    unsigned long long absVal = am ? static_cast<unsigned long long>(-lamTron)
                                   : static_cast<unsigned long long>(lamTron);
    std::string raw = std::to_string(absVal);
    std::string ketQua;
    int dem = 0;
    for (int i = static_cast<int>(raw.size()) - 1; i >= 0; --i) {
        if (dem > 0 && dem % 3 == 0) {
            ketQua.push_back(',');
        }
        ketQua.push_back(raw[static_cast<std::size_t>(i)]);
        ++dem;
    }
    std::reverse(ketQua.begin(), ketQua.end());
    if (am) {
        ketQua = "-" + ketQua;
    }
    return ketQua + " VND";
}
