#include "Common.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

std::string tenLoaiHopDong(LoaiHopDong loai) {
    switch (loai) {
        case NHAN_THO: return "Bao hiem Nhan tho";
        case SUC_KHOE: return "Bao hiem Suc khoe";
        case SUC_KHOE_CAO_CAP: return "Bao hiem Suc khoe Cao cap";
        case XE_CO_GIOI: return "Bao hiem Xe co gioi";
    }
    return "Khong xac dinh";
}

std::string tenLoaiCongThucPhi(LoaiCongThucPhi loai) {
    switch (loai) {
        case THEO_TUOI: return "Cong thuc theo tuoi";
        case THEO_NGHE_NGHIEP: return "Cong thuc theo muc rui ro nghe nghiep";
        case THEO_THOI_HAN: return "Cong thuc theo thoi han hop dong";
    }
    return "Khong xac dinh";
}

std::string tenLoaiSuKien(LoaiSuKien loai) {
    switch (loai) {
        case TU_VONG: return "Tu vong";
        case THUONG_TAT_VINH_VIEN: return "Thuong tat vinh vien";
        case NAM_VIEN: return "Nam vien dieu tri noi tru";
        case PHAU_THUAT: return "Phau thuat";
        case DIEU_TRI_NGOAI_TRU: return "Dieu tri ngoai tru";
        case TAI_NAN_GIAO_THONG: return "Tai nan giao thong";
        case MAT_CAP_XE: return "Mat cap xe";
        case THIEN_TAI_XE: return "Thien tai gay hu hong xe";
    }
    return "Khong xac dinh";
}

std::string tenTrangThaiHopDong(TrangThaiHopDong tt) {
    switch (tt) {
        case DANG_HIEU_LUC: return "Dang hieu luc";
        case HET_HAN: return "Het han";
        case DA_HUY: return "Da huy";
    }
    return "Khong xac dinh";
}

std::string tenTrangThaiYeuCau(TrangThaiYeuCau tt) {
    switch (tt) {
        case CHO_XET_DUYET: return "Cho xet duyet";
        case DA_DUYET: return "Da duyet";
        case TU_CHOI: return "Tu choi";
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

double lamTronTien(double soTien) {
    if (!std::isfinite(soTien)) {
        return 0.0;
    }
    double kq = std::round(soTien);
    return (kq == -0.0) ? 0.0 : kq;
}

std::string dinhDangTien(double soTien) {
    double lamTron = lamTronTien(soTien);
    bool am = (lamTron < 0.0);
    double giaTriDuong = am ? -lamTron : lamTron;

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(0) << giaTriDuong;
    std::string raw = oss.str();

    if (raw == "0") {
        am = false;
    }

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

std::string xoaKhoangTrang(const std::string& s) {
    std::size_t dau = 0;
    while (dau < s.size() && std::isspace(static_cast<unsigned char>(s[dau]))) {
        ++dau;
    }
    std::size_t cuoi = s.size();
    while (cuoi > dau && std::isspace(static_cast<unsigned char>(s[cuoi - 1]))) {
        --cuoi;
    }
    return s.substr(dau, cuoi - dau);
}

std::string chuyenChuThuong(const std::string& s) {
    std::string kq = s;
    for (char& ch : kq) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return kq;
}

bool bangKhongPhanBietHoaThuong(const std::string& a, const std::string& b) {
    return chuyenChuThuong(xoaKhoangTrang(a)) == chuyenChuThuong(xoaKhoangTrang(b));
}

bool chuaKhongPhanBietHoaThuong(const std::string& chuoi, const std::string& tuKhoa) {
    std::string c = chuyenChuThuong(chuoi);
    std::string k = chuyenChuThuong(xoaKhoangTrang(tuKhoa));
    if (k.empty()) return false;
    return c.find(k) != std::string::npos;
}

bool suKienThuocDanhSach(LoaiSuKien sk, const std::vector<LoaiSuKien>& ds) {
    return std::find(ds.begin(), ds.end(), sk) != ds.end();
}

std::string noiDanhSachSuKien(const std::vector<LoaiSuKien>& ds) {
    std::ostringstream oss;
    for (std::size_t i = 0; i < ds.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << tenLoaiSuKien(ds[i]);
    }
    return oss.str();
}
