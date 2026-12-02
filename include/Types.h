#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <vector>

enum class LoaiHopDong {
    NHAN_THO = 1,
    SUC_KHOE = 2,
    SUC_KHOE_CAO_CAP = 3,
    XE_CO_GIOI = 4
};

enum class LoaiCongThucPhi {
    THEO_TUOI = 1,
    THEO_NGHE_NGHIEP = 2,
    THEO_THOI_HAN = 3
};

enum class LoaiSuKien {
    TU_VONG = 1,
    THUONG_TAT_VINH_VIEN = 2,
    NAM_VIEN = 3,
    PHAU_THUAT = 4,
    DIEU_TRI_NGOAI_TRU = 5,
    TAI_NAN_GIAO_THONG = 6,
    MAT_CAP_XE = 7,
    THIEN_TAI_XE = 8
};

enum class TrangThaiHopDong {
    DANG_HIEU_LUC = 1,
    HET_HAN = 2,
    DA_HUY = 3
};

enum class TrangThaiYeuCau {
    CHO_XET_DUYET = 1,
    DA_DUYET = 2,
    TU_CHOI = 3
};

struct NgayThang {
    int ngay = 1;
    int thang = 1;
    int nam = 2026;

    bool hopLe() const;
    NgayThang congThang(int soThang) const;
    std::string toString() const;

    bool operator<(const NgayThang& other) const;
    bool operator<=(const NgayThang& other) const;
    bool operator>(const NgayThang& other) const;
    bool operator>=(const NgayThang& other) const;
    bool operator==(const NgayThang& other) const;
};

struct ThongTinTinhPhi {
    double phiCoBan = 0.0;
    int tuoiKhachHang = 30;
    int mucRuiRoNgheNghiep = 1; // 1: Thap, 2: Trung binh, 3: Cao
    int thoiHanThang = 12;
    double heSoLoaiHopDong = 1.0;
};

struct ThongKeLoaiHopDong {
    LoaiHopDong loai;
    int soLuong = 0;
    double tongPhi = 0.0;
};

struct ThongKeTaiChinh {
    int tongHopDong = 0;
    int hopDongHieuLuc = 0;
    int hopDongHetHanHoacHuy = 0;
    double tongPhiThu = 0.0;

    int tongYeuCau = 0;
    int yeuCauChoDuyet = 0;
    int yeuCauDaDuyet = 0;
    int yeuCauTuChoi = 0;
    double tongTienChi = 0.0;

    double chenhLechThuChi = 0.0;
    double tyLeBoiThuongPhanTram = 0.0;
    std::vector<ThongKeLoaiHopDong> theoLoai;
};

std::string tenLoaiHopDong(LoaiHopDong loai);
std::string tenLoaiCongThucPhi(LoaiCongThucPhi loai);
std::string tenLoaiSuKien(LoaiSuKien loai);
std::string tenTrangThaiHopDong(TrangThaiHopDong tt);
std::string tenTrangThaiYeuCau(TrangThaiYeuCau tt);
std::string tenMucRuiRoNghe(int muc);
std::string dinhDangTien(double soTien);

#endif // TYPES_H
