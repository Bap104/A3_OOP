#ifndef COMMON_H
#define COMMON_H

#include <string>
#include <vector>

enum LoaiHopDong {
    NHAN_THO = 1,
    SUC_KHOE = 2,
    SUC_KHOE_CAO_CAP = 3,
    XE_CO_GIOI = 4
};

enum LoaiCongThucPhi {
    THEO_TUOI = 1,
    THEO_NGHE_NGHIEP = 2,
    THEO_THOI_HAN = 3
};

enum LoaiSuKien {
    TU_VONG = 1,
    THUONG_TAT_VINH_VIEN = 2,
    NAM_VIEN = 3,
    PHAU_THUAT = 4,
    DIEU_TRI_NGOAI_TRU = 5,
    TAI_NAN_GIAO_THONG = 6,
    MAT_CAP_XE = 7,
    THIEN_TAI_XE = 8
};

enum TrangThaiHopDong {
    DANG_HIEU_LUC = 1,
    HET_HAN = 2,
    DA_HUY = 3
};

enum TrangThaiYeuCau {
    CHO_XET_DUYET = 1,
    DA_DUYET = 2,
    TU_CHOI = 3
};

// Goi du lieu dau vao cho Strategy tinh phi
struct ThongTinTinhPhi {
    double phiCoBan = 0.0;
    int tuoiKhachHang = 30;
    int mucRuiRoNgheNghiep = 1; // 1: Thap, 2: Trung binh, 3: Cao
    int thoiHanThang = 12;
    double heSoLoaiHopDong = 1.0;
};

struct ThongKeLoaiHopDong {
    LoaiHopDong loai;
    int soLuong;
    double tongPhi;

    explicit ThongKeLoaiHopDong(LoaiHopDong l = NHAN_THO, int sl = 0, double tp = 0.0)
        : loai(l), soLuong(sl), tongPhi(tp) {}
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

// Lam tron so tien ve dong (VND) gan nhat de tranh sai so chia du khi cong don
double lamTronTien(double soTien);
std::string dinhDangTien(double soTien);

std::string xoaKhoangTrang(const std::string& s);
std::string chuyenChuThuong(const std::string& s);
bool bangKhongPhanBietHoaThuong(const std::string& a, const std::string& b);
bool chuaKhongPhanBietHoaThuong(const std::string& chuoi, const std::string& tuKhoa);

bool suKienThuocDanhSach(LoaiSuKien sk, const std::vector<LoaiSuKien>& ds);
std::string noiDanhSachSuKien(const std::vector<LoaiSuKien>& ds);

#endif // COMMON_H
