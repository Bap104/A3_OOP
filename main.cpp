// ============================================================================
// CHU DE 17: HE THONG MO PHONG BAO HIEM (TINH PHI & BOI THUONG) - C++11
// Luu y: Day la chuong trinh mo phong phuc vu hoc tap OOP, khong phai
//        tu van bao hiem thuc te. Cac he so va cong thuc dung de minh hoa
//        tinh ke thua, da hinh, Strategy Pattern va Factory Pattern.
// ============================================================================

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// ============================================================================
// PHAN 1: CAC KIEU DU LIEU DUNG CHUNG (ENUM, STRUCT, HAM TIEN ICH)
// ============================================================================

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

// Kiem tra nam nhuan va so ngay trong thang de xac thuc ngay thang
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

struct NgayThang {
    int ngay;
    int thang;
    int nam;

    NgayThang(int d = 1, int m = 1, int y = 2026) : ngay(d), thang(m), nam(y) {}

    bool hopLe() const {
        if (nam < 1900 || nam > 2100) return false;
        if (thang < 1 || thang > 12) return false;
        int maxNgay = soNgayTrongThang(thang, nam);
        return ngay >= 1 && ngay <= maxNgay;
    }

    // Tinh ngay ket thuc khi cong them soThang vao ngay bat dau
    NgayThang congThang(int soThang) const {
        int tongThang = (nam * 12 + (thang - 1)) + soThang;
        int namMoi = tongThang / 12;
        int thangMoi = (tongThang % 12) + 1;
        if (tongThang < 0) {
            namMoi -= 1;
            thangMoi += 12;
        }
        int maxNgay = soNgayTrongThang(thangMoi, namMoi);
        int ngayMoi = (ngay < maxNgay) ? ngay : maxNgay;
        return NgayThang(ngayMoi, thangMoi, namMoi);
    }

    std::string toString() const {
        std::ostringstream oss;
        oss << std::setfill('0') << std::setw(2) << ngay << "/"
            << std::setw(2) << thang << "/"
            << std::setw(4) << nam;
        return oss.str();
    }

    bool operator==(const NgayThang& other) const {
        return ngay == other.ngay && thang == other.thang && nam == other.nam;
    }

    bool operator<(const NgayThang& other) const {
        if (nam != other.nam) return nam < other.nam;
        if (thang != other.thang) return thang < other.thang;
        return ngay < other.ngay;
    }

    bool operator<=(const NgayThang& other) const {
        return (*this < other) || (*this == other);
    }

    bool operator>(const NgayThang& other) const {
        return other < *this;
    }

    bool operator>=(const NgayThang& other) const {
        return !(*this < other);
    }
};

// Goi du lieu dau vao cho Strategy tinh phi
struct ThongTinTinhPhi {
    double phiCoBan;
    int tuoiKhachHang;
    int mucRuiRoNgheNghiep; // 1: Thap, 2: Trung binh, 3: Cao
    int thoiHanThang;
    double heSoLoaiHopDong;

    ThongTinTinhPhi()
        : phiCoBan(0.0),
          tuoiKhachHang(30),
          mucRuiRoNgheNghiep(1),
          thoiHanThang(12),
          heSoLoaiHopDong(1.0) {}
};

// Goi du lieu de Factory tao hop dong tuong ung
struct ThongTinTaoHopDong {
    std::string maHopDong;
    LoaiHopDong loai;
    double phiCoBan;
    double soTienBaoHiem;
    NgayThang ngayBatDau;
    int thoiHanThang;

    // Thuoc tinh cho Nhan tho / Suc khoe / Suc khoe cao cap
    std::string nguoiThuHuong;
    double tyLeChiTra;
    bool baoLanhQuocTe;
    double hanMucBoSungNgoaiTru;

    // Thuoc tinh cho Xe co gioi
    std::string bienSoXe;
    std::string loaiXe;
    double giaTriXe;
    double mucKhauTru;

    ThongTinTaoHopDong()
        : loai(LoaiHopDong::NHAN_THO),
          phiCoBan(0.0),
          soTienBaoHiem(0.0),
          thoiHanThang(12),
          tyLeChiTra(0.80),
          baoLanhQuocTe(false),
          hanMucBoSungNgoaiTru(0.0),
          giaTriXe(0.0),
          mucKhauTru(0.0) {}
};

struct ThongKeLoaiHopDong {
    LoaiHopDong loai;
    int soLuong;
    double tongPhi;

    ThongKeLoaiHopDong(LoaiHopDong l = LoaiHopDong::NHAN_THO, int sl = 0, double tp = 0.0)
        : loai(l), soLuong(sl), tongPhi(tp) {}
};

struct ThongKeTaiChinh {
    int tongHopDong;
    int hopDongHieuLuc;
    int hopDongHetHanHoacHuy;
    double tongPhiThu;

    int tongYeuCau;
    int yeuCauChoDuyet;
    int yeuCauDaDuyet;
    int yeuCauTuChoi;
    double tongTienChi;

    double chenhLechThuChi;
    double tyLeBoiThuongPhanTram;
    std::vector<ThongKeLoaiHopDong> theoLoai;

    ThongKeTaiChinh()
        : tongHopDong(0),
          hopDongHieuLuc(0),
          hopDongHetHanHoacHuy(0),
          tongPhiThu(0.0),
          tongYeuCau(0),
          yeuCauChoDuyet(0),
          yeuCauDaDuyet(0),
          yeuCauTuChoi(0),
          tongTienChi(0.0),
          chenhLechThuChi(0.0),
          tyLeBoiThuongPhanTram(0.0) {}
};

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

// Dinh dang so tien co dau phay ngan cach hang nghin (VD: 10,000,000 VND)
std::string dinhDangTien(double soTien) {
    long long lamTron = static_cast<long long>(soTien >= 0.0 ? soTien + 0.5 : soTien - 0.5);
    bool am = lamTron < 0;
    unsigned long long absVal = am ? static_cast<unsigned long long>(-lamTron)
                                   : static_cast<unsigned long long>(lamTron);

    std::ostringstream oss;
    oss << absVal;
    std::string raw = oss.str();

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

// ============================================================================
// PHAN 2: HAM HO TRO NHAP LIEU AN TOAN (XU LY CHU, RONG, NGOAI PHAM VI, EOF)
// ============================================================================

class LoiKetThucNhap : public std::runtime_error {
public:
    LoiKetThucNhap() : std::runtime_error("Ket thuc luong nhap (EOF).") {}
};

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
    for (std::size_t i = 0; i < kq.size(); ++i) {
        kq[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(kq[i])));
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

std::string docDong(const std::string& loiNhac) {
    std::cout << loiNhac;
    std::string dong;
    if (!std::getline(std::cin, dong)) {
        // Neu het luong nhap (EOF), nem ngoai le de thoat an toan, tranh lap vo han
        throw LoiKetThucNhap();
    }
    return xoaKhoangTrang(dong);
}

std::string nhapChuoiKhongRong(const std::string& loiNhac) {
    while (true) {
        std::string s = docDong(loiNhac);
        if (!s.empty()) {
            return s;
        }
        std::cout << "Loi nhap: Khong duoc de trong. Vui long nhap lai.\n";
    }
}

bool docSoNguyenTuChuoi(const std::string& s, int& ketQua) {
    std::istringstream iss(s);
    char kyTuDu;
    if (!(iss >> ketQua) || (iss >> kyTuDu)) {
        return false;
    }
    return true;
}

bool docSoThucTuChuoi(const std::string& s, double& ketQua) {
    std::istringstream iss(s);
    char kyTuDu;
    if (!(iss >> ketQua) || (iss >> kyTuDu)) {
        return false;
    }
    return std::isfinite(ketQua);
}

int nhapSoNguyen(const std::string& loiNhac, int minVal, int maxVal) {
    while (true) {
        std::string s = docDong(loiNhac);
        if (s.empty()) {
            std::cout << "Loi nhap: Khong duoc de trong. Hay nhap so tu "
                      << minVal << " den " << maxVal << ".\n";
            continue;
        }
        int giaTri = 0;
        if (!docSoNguyenTuChuoi(s, giaTri)) {
            std::cout << "Loi nhap: Vui long chi nhap so nguyen hop le (khong nhap chu hoac ky tu la).\n";
            continue;
        }
        if (giaTri < minVal || giaTri > maxVal) {
            std::cout << "Loi nhap: So phai nam trong khoang " << minVal
                      << " den " << maxVal << ". Vui long nhap lai.\n";
            continue;
        }
        return giaTri;
    }
}

double nhapSoThuc(const std::string& loiNhac, double minVal, double maxVal) {
    while (true) {
        std::string s = docDong(loiNhac);
        if (s.empty()) {
            std::cout << "Loi nhap: Khong duoc de trong. Vui long nhap so hop le.\n";
            continue;
        }
        double giaTri = 0.0;
        if (!docSoThucTuChuoi(s, giaTri)) {
            std::cout << "Loi nhap: Vui long chi nhap so hop le (khong nhap chu hoac ky tu la).\n";
            continue;
        }
        if (giaTri < minVal || giaTri > maxVal) {
            std::cout << "Loi nhap: Gia tri ngoai pham vi cho phep [" << minVal
                      << " .. " << maxVal << "]. Vui long nhap lai.\n";
            continue;
        }
        return giaTri;
    }
}

bool nhapCoKhong(const std::string& loiNhac) {
    while (true) {
        std::string s = chuyenChuThuong(docDong(loiNhac));
        if (s == "c" || s == "co" || s == "y" || s == "yes" || s == "1") {
            return true;
        }
        if (s == "k" || s == "khong" || s == "n" || s == "no" || s == "0") {
            return false;
        }
        std::cout << "Loi nhap: Vui long nhap 'c' (Co) hoac 'k' (Khong).\n";
    }
}

NgayThang nhapNgayThang(const std::string& loiNhac) {
    while (true) {
        std::string s = docDong(loiNhac);
        if (s.empty()) {
            std::cout << "Loi nhap: Ngay thang khong duoc de trong (dd/mm/yyyy).\n";
            continue;
        }
        for (std::size_t i = 0; i < s.size(); ++i) {
            if (s[i] == '-') {
                s[i] = '/';
            }
        }
        std::istringstream iss(s);
        std::string p1, p2, p3;
        if (!std::getline(iss, p1, '/') || !std::getline(iss, p2, '/') || !std::getline(iss, p3)) {
            std::cout << "Loi nhap: Sai dinh dang. Hay nhap dd/mm/yyyy (VD: 15/05/2026).\n";
            continue;
        }
        int d = 0, m = 0, y = 0;
        if (!docSoNguyenTuChuoi(xoaKhoangTrang(p1), d) ||
            !docSoNguyenTuChuoi(xoaKhoangTrang(p2), m) ||
            !docSoNguyenTuChuoi(xoaKhoangTrang(p3), y)) {
            std::cout << "Loi nhap: Ngay, thang, nam phai la so nguyen.\n";
            continue;
        }
        NgayThang nt(d, m, y);
        if (!nt.hopLe()) {
            std::cout << "Loi nhap: Ngay thang khong ton tai tren lich. Vui long nhap lai.\n";
            continue;
        }
        return nt;
    }
}

// ============================================================================
// PHAN 3: STRATEGY PATTERN - CONG THUC TINH PHI BAO HIEM
// Cong thuc chung:
//   Phi = PhiCoBan * HeSoLoaiHD * HeSoRuiRoHoacThoiHan * (ThoiHanThang / 12)
// ============================================================================

class CongThucPhi {
public:
    virtual ~CongThucPhi() {}

    virtual double tinhPhi(const ThongTinTinhPhi& thongTin) const = 0;
    virtual LoaiCongThucPhi loaiCongThuc() const = 0;
    virtual std::string tenCongThuc() const = 0;
    virtual std::string moTaCongThuc() const = 0;
    virtual CongThucPhi* clone() const = 0;
};

// 1. Cong thuc theo do tuoi:
//    <18 tuoi: 0.85 | 18-35: 1.00 | 36-50: 1.25 | 51-65: 1.60 | >65: 2.10
class CongThucTheoTuoi : public CongThucPhi {
private:
    double heSoTuoi(int tuoi) const {
        if (tuoi < 18) return 0.85;
        if (tuoi <= 35) return 1.00;
        if (tuoi <= 50) return 1.25;
        if (tuoi <= 65) return 1.60;
        return 2.10;
    }

public:
    double tinhPhi(const ThongTinTinhPhi& thongTin) const override {
        double tyLeThoiHan = static_cast<double>(thongTin.thoiHanThang) / 12.0;
        return thongTin.phiCoBan * thongTin.heSoLoaiHopDong *
               heSoTuoi(thongTin.tuoiKhachHang) * tyLeThoiHan;
    }

    LoaiCongThucPhi loaiCongThuc() const override {
        return LoaiCongThucPhi::THEO_TUOI;
    }

    std::string tenCongThuc() const override {
        return tenLoaiCongThucPhi(LoaiCongThucPhi::THEO_TUOI);
    }

    std::string moTaCongThuc() const override {
        return "Phi = PhiCoBan * HeSoLoaiHD * HeSoTuoi (<18:0.85, 18-35:1.0, 36-50:1.25, 51-65:1.6, >65:2.1) * (ThoiHan/12)";
    }

    CongThucPhi* clone() const override {
        return new CongThucTheoTuoi(*this);
    }
};

// 2. Cong thuc theo muc rui ro nghe nghiep:
//    Muc 1 (Thap): 1.00 | Muc 2 (Trung binh): 1.35 | Muc 3 (Cao): 1.85
class CongThucTheoNgheNghiep : public CongThucPhi {
private:
    double heSoNghe(int muc) const {
        switch (muc) {
            case 1: return 1.00;
            case 2: return 1.35;
            case 3: return 1.85;
            default: return 1.35;
        }
    }

public:
    double tinhPhi(const ThongTinTinhPhi& thongTin) const override {
        double tyLeThoiHan = static_cast<double>(thongTin.thoiHanThang) / 12.0;
        return thongTin.phiCoBan * thongTin.heSoLoaiHopDong *
               heSoNghe(thongTin.mucRuiRoNgheNghiep) * tyLeThoiHan;
    }

    LoaiCongThucPhi loaiCongThuc() const override {
        return LoaiCongThucPhi::THEO_NGHE_NGHIEP;
    }

    std::string tenCongThuc() const override {
        return tenLoaiCongThucPhi(LoaiCongThucPhi::THEO_NGHE_NGHIEP);
    }

    std::string moTaCongThuc() const override {
        return "Phi = PhiCoBan * HeSoLoaiHD * HeSoNghe (Thap:1.0, TB:1.35, Cao:1.85) * (ThoiHan/12)";
    }

    CongThucPhi* clone() const override {
        return new CongThucTheoNgheNghiep(*this);
    }
};

// 3. Cong thuc theo thoi han hop dong (hop dong dai han duoc uu dai he so):
//    <=12 thang: 1.10 | 13-36 thang: 1.00 | 37-60 thang: 0.90 | >60 thang: 0.80
class CongThucTheoThoiHan : public CongThucPhi {
private:
    double heSoThoiHan(int thoiHanThang) const {
        if (thoiHanThang <= 12) return 1.10;
        if (thoiHanThang <= 36) return 1.00;
        if (thoiHanThang <= 60) return 0.90;
        return 0.80;
    }

public:
    double tinhPhi(const ThongTinTinhPhi& thongTin) const override {
        double tyLeThoiHan = static_cast<double>(thongTin.thoiHanThang) / 12.0;
        return thongTin.phiCoBan * thongTin.heSoLoaiHopDong *
               heSoThoiHan(thongTin.thoiHanThang) * tyLeThoiHan;
    }

    LoaiCongThucPhi loaiCongThuc() const override {
        return LoaiCongThucPhi::THEO_THOI_HAN;
    }

    std::string tenCongThuc() const override {
        return tenLoaiCongThucPhi(LoaiCongThucPhi::THEO_THOI_HAN);
    }

    std::string moTaCongThuc() const override {
        return "Phi = PhiCoBan * HeSoLoaiHD * HeSoThoiHan (<=12t:1.1, <=36t:1.0, <=60t:0.9, >60t:0.8) * (ThoiHan/12)";
    }

    CongThucPhi* clone() const override {
        return new CongThucTheoThoiHan(*this);
    }
};

// ============================================================================
// PHAN 4: LOP KHACH HANG (HO SO RUI RO)
// ============================================================================

class KhachHang {
private:
    std::string maKH_;
    std::string hoTen_;
    int tuoi_;
    std::string ngheNghiep_;
    int mucRuiRoNgheNghiep_; // 1: Thap, 2: Trung binh, 3: Cao
    std::string soDienThoai_;
    bool tienSuBenh_;

public:
    KhachHang(const std::string& maKH,
              const std::string& hoTen,
              int tuoi,
              const std::string& ngheNghiep,
              int mucRuiRoNgheNghiep,
              const std::string& soDienThoai,
              bool tienSuBenh = false)
        : maKH_(maKH),
          hoTen_(hoTen),
          tuoi_(tuoi),
          ngheNghiep_(ngheNghiep),
          mucRuiRoNgheNghiep_(mucRuiRoNgheNghiep),
          soDienThoai_(soDienThoai),
          tienSuBenh_(tienSuBenh) {
        if (maKH_.empty() || hoTen_.empty()) {
            throw std::invalid_argument("Ma khach hang va ho ten khong duoc rong.");
        }
        if (tuoi_ < 1 || tuoi_ > 120) {
            throw std::invalid_argument("Tuoi khach hang phai tu 1 den 120.");
        }
        if (mucRuiRoNgheNghiep_ < 1 || mucRuiRoNgheNghiep_ > 3) {
            throw std::invalid_argument("Muc rui ro nghe nghiep phai tu 1 den 3.");
        }
    }

    const std::string& getMaKH() const { return maKH_; }
    const std::string& getHoTen() const { return hoTen_; }
    int getTuoi() const { return tuoi_; }
    const std::string& getNgheNghiep() const { return ngheNghiep_; }
    int getMucRuiRoNgheNghiep() const { return mucRuiRoNgheNghiep_; }
    const std::string& getSoDienThoai() const { return soDienThoai_; }
    bool coTienSuBenh() const { return tienSuBenh_; }

    void setTuoi(int tuoi) {
        if (tuoi < 1 || tuoi > 120) {
            throw std::invalid_argument("Tuoi khach hang phai tu 1 den 120.");
        }
        tuoi_ = tuoi;
    }

    void setNgheNghiep(const std::string& ngheNghiep, int mucRuiRo) {
        if (mucRuiRo < 1 || mucRuiRo > 3) {
            throw std::invalid_argument("Muc rui ro nghe nghiep phai tu 1 den 3.");
        }
        ngheNghiep_ = ngheNghiep;
        mucRuiRoNgheNghiep_ = mucRuiRo;
    }

    void setTienSuBenh(bool tienSu) { tienSuBenh_ = tienSu; }

    std::string moTaTomTat() const {
        std::ostringstream oss;
        oss << maKH_ << " - " << hoTen_
            << " (Tuoi: " << tuoi_
            << ", Nghe: " << ngheNghiep_
            << ", Rui ro nghe: " << tenMucRuiRoNghe(mucRuiRoNgheNghiep_)
            << ", Tien su benh: " << (tienSuBenh_ ? "Co" : "Khong")
            << ", SDT: " << soDienThoai_ << ")";
        return oss.str();
    }
};

// ============================================================================
// PHAN 5: PHAN CAP KE THUA HOP DONG BAO HIEM (TINH KE THUA & DA HINH)
//   HopDongBaoHiem (Truu tuong)
//   ├── BaoHiemNhanTho
//   │   └── BaoHiemSucKhoe
//   │       └── BaoHiemSucKhoeCaoCap
//   └── BaoHiemXeCoGioi
// ============================================================================

bool suKienThuocDanhSach(LoaiSuKien sk, const std::vector<LoaiSuKien>& ds) {
    for (std::size_t i = 0; i < ds.size(); ++i) {
        if (ds[i] == sk) {
            return true;
        }
    }
    return false;
}

std::string noiDanhSachSuKien(const std::vector<LoaiSuKien>& ds) {
    std::ostringstream oss;
    for (std::size_t i = 0; i < ds.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << tenLoaiSuKien(ds[i]);
    }
    return oss.str();
}

class HopDongBaoHiem {
protected:
    std::string maHopDong_;
    KhachHang* khachHang_;       // Tham chieu toi khach hang (do CongTyBaoHiem quan ly)
    CongThucPhi* congThucPhi_;   // Strategy tinh phi rieng cua hop dong nay
    double phiCoBan_;
    double soTienBaoHiem_;
    NgayThang ngayBatDau_;
    int thoiHanThang_;
    TrangThaiHopDong trangThai_;

    ThongTinTinhPhi taoThongTinTinhPhi(double heSoLoaiHopDong) const {
        ThongTinTinhPhi tt;
        tt.phiCoBan = phiCoBan_;
        tt.tuoiKhachHang = khachHang_->getTuoi();
        tt.mucRuiRoNgheNghiep = khachHang_->getMucRuiRoNgheNghiep();
        tt.thoiHanThang = thoiHanThang_;
        tt.heSoLoaiHopDong = heSoLoaiHopDong;
        return tt;
    }

public:
    HopDongBaoHiem(const std::string& maHopDong,
                   KhachHang* khachHang,
                   CongThucPhi* congThucPhi,
                   double phiCoBan,
                   double soTienBaoHiem,
                   const NgayThang& ngayBatDau,
                   int thoiHanThang,
                   TrangThaiHopDong trangThai = TrangThaiHopDong::DANG_HIEU_LUC)
        : maHopDong_(maHopDong),
          khachHang_(khachHang),
          congThucPhi_(congThucPhi),
          phiCoBan_(phiCoBan),
          soTienBaoHiem_(soTienBaoHiem),
          ngayBatDau_(ngayBatDau),
          thoiHanThang_(thoiHanThang),
          trangThai_(trangThai) {
        if (maHopDong_.empty()) {
            throw std::invalid_argument("Ma hop dong khong duoc rong.");
        }
        if (khachHang_ == NULL) {
            throw std::invalid_argument("Hop dong phai gan voi khach hang hop le.");
        }
        if (congThucPhi_ == NULL) {
            throw std::invalid_argument("Hop dong phai co cong thuc tinh phi.");
        }
        if (phiCoBan_ <= 0.0 || soTienBaoHiem_ <= 0.0) {
            throw std::invalid_argument("Phi co ban va so tien bao hiem phai lon hon 0.");
        }
        if (!ngayBatDau_.hopLe()) {
            throw std::invalid_argument("Ngay bat dau hop dong khong hop le.");
        }
        if (thoiHanThang_ <= 0) {
            throw std::invalid_argument("Thoi han hop dong phai lon hon 0 thang.");
        }
    }

    virtual ~HopDongBaoHiem() {
        delete congThucPhi_;
        congThucPhi_ = NULL;
    }

    const std::string& getMaHopDong() const { return maHopDong_; }
    KhachHang* getKhachHang() const { return khachHang_; }
    CongThucPhi* getCongThucPhi() const { return congThucPhi_; }
    double getPhiCoBan() const { return phiCoBan_; }
    double getSoTienBaoHiem() const { return soTienBaoHiem_; }
    const NgayThang& getNgayBatDau() const { return ngayBatDau_; }
    NgayThang getNgayKetThuc() const { return ngayBatDau_.congThang(thoiHanThang_); }
    int getThoiHanThang() const { return thoiHanThang_; }
    TrangThaiHopDong getTrangThai() const { return trangThai_; }

    void setCongThucPhi(CongThucPhi* congThucMoi) {
        if (congThucMoi == NULL) {
            throw std::invalid_argument("Cong thuc tinh phi khong duoc rong.");
        }
        if (congThucPhi_ != congThucMoi) {
            delete congThucPhi_;
            congThucPhi_ = congThucMoi;
        }
    }

    void setTrangThai(TrangThaiHopDong trangThai) {
        trangThai_ = trangThai;
    }

    // Cac phuong thuc ao va thuan ao the hien tinh da hinh
    virtual double tinhPhi() const = 0;
    virtual double mucBoiThuongToiDa() const = 0;

    // Kiem tra dieu kien chung: trang thai hieu luc va thoi gian xay ra su kien
    virtual bool kiemTraDieuKien(LoaiSuKien /*loaiSuKien*/,
                                  const NgayThang& ngaySuKien,
                                  std::string& lyDoTuChoi) const {
        if (trangThai_ != TrangThaiHopDong::DANG_HIEU_LUC) {
            lyDoTuChoi = "Hop dong khong con hieu luc (Trang thai: " +
                         tenTrangThaiHopDong(trangThai_) + ").";
            return false;
        }
        if (!ngaySuKien.hopLe()) {
            lyDoTuChoi = "Ngay xay ra su kien khong hop le.";
            return false;
        }
        NgayThang ngayKetThuc = getNgayKetThuc();
        if (ngaySuKien < ngayBatDau_ || ngaySuKien > ngayKetThuc) {
            lyDoTuChoi = "Ngay su kien (" + ngaySuKien.toString() +
                         ") nam ngoai thoi han hieu luc (" +
                         ngayBatDau_.toString() + " - " + ngayKetThuc.toString() + ").";
            return false;
        }
        lyDoTuChoi.clear();
        return true;
    }

    virtual LoaiHopDong loaiHopDong() const = 0;
    virtual std::vector<LoaiSuKien> suKienDuocBaoHiem() const = 0;

    virtual std::string thongTinChiTiet() const {
        std::ostringstream oss;
        oss << "Ma HD       : " << maHopDong_ << "\n"
            << "Loai HD     : " << tenLoaiHopDong(loaiHopDong()) << "\n"
            << "Trang thai  : " << tenTrangThaiHopDong(trangThai_) << "\n"
            << "Khach hang  : " << khachHang_->moTaTomTat() << "\n"
            << "Hieu luc    : " << ngayBatDau_.toString() << " -> " << getNgayKetThuc().toString()
            << " (" << thoiHanThang_ << " thang)\n"
            << "Cong thuc   : " << congThucPhi_->tenCongThuc() << "\n"
            << "Phi co ban  : " << dinhDangTien(phiCoBan_) << "/nam\n"
            << "Phi thuc thu: " << dinhDangTien(tinhPhi()) << "\n"
            << "So tien BH  : " << dinhDangTien(soTienBaoHiem_) << "\n"
            << "Han muc BT  : " << dinhDangTien(mucBoiThuongToiDa()) << "\n"
            << "Su kien BH  : " << noiDanhSachSuKien(suKienDuocBaoHiem());
        return oss.str();
    }
};

// -------------------- 1. Bao hiem Nhan tho --------------------
class BaoHiemNhanTho : public HopDongBaoHiem {
protected:
    std::string nguoiThuHuong_;

public:
    BaoHiemNhanTho(const std::string& maHopDong,
                   KhachHang* khachHang,
                   CongThucPhi* congThucPhi,
                   double phiCoBan,
                   double soTienBaoHiem,
                   const NgayThang& ngayBatDau,
                   int thoiHanThang,
                   const std::string& nguoiThuHuong)
        : HopDongBaoHiem(maHopDong, khachHang, congThucPhi, phiCoBan,
                         soTienBaoHiem, ngayBatDau, thoiHanThang),
          nguoiThuHuong_(nguoiThuHuong) {
        if (nguoiThuHuong_.empty()) {
            throw std::invalid_argument("Nguoi thu huong khong duoc rong.");
        }
    }

    const std::string& getNguoiThuHuong() const { return nguoiThuHuong_; }

    double tinhPhi() const override {
        // He so loai hop dong Bao hiem Nhan tho = 1.20
        return congThucPhi_->tinhPhi(taoThongTinTinhPhi(1.20));
    }

    double mucBoiThuongToiDa() const override {
        return soTienBaoHiem_;
    }

    bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                          const NgayThang& ngaySuKien,
                          std::string& lyDoTuChoi) const override {
        if (!HopDongBaoHiem::kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi)) {
            return false;
        }
        if (!suKienThuocDanhSach(loaiSuKien, suKienDuocBaoHiem())) {
            lyDoTuChoi = "Su kien '" + tenLoaiSuKien(loaiSuKien) +
                         "' khong thuoc pham vi Bao hiem Nhan tho.";
            return false;
        }
        return true;
    }

    LoaiHopDong loaiHopDong() const override {
        return LoaiHopDong::NHAN_THO;
    }

    std::vector<LoaiSuKien> suKienDuocBaoHiem() const override {
        std::vector<LoaiSuKien> ds;
        ds.push_back(LoaiSuKien::TU_VONG);
        ds.push_back(LoaiSuKien::THUONG_TAT_VINH_VIEN);
        return ds;
    }

    std::string thongTinChiTiet() const override {
        std::ostringstream oss;
        oss << HopDongBaoHiem::thongTinChiTiet() << "\n"
            << "Nguoi thu huong: " << nguoiThuHuong_;
        return oss.str();
    }
};

// -------------------- 2. Bao hiem Suc khoe --------------------
class BaoHiemSucKhoe : public BaoHiemNhanTho {
protected:
    double tyLeChiTra_;

public:
    BaoHiemSucKhoe(const std::string& maHopDong,
                   KhachHang* khachHang,
                   CongThucPhi* congThucPhi,
                   double phiCoBan,
                   double soTienBaoHiem,
                   const NgayThang& ngayBatDau,
                   int thoiHanThang,
                   const std::string& nguoiThuHuong,
                   double tyLeChiTra = 0.80)
        : BaoHiemNhanTho(maHopDong, khachHang, congThucPhi, phiCoBan,
                         soTienBaoHiem, ngayBatDau, thoiHanThang, nguoiThuHuong),
          tyLeChiTra_(tyLeChiTra) {
        if (tyLeChiTra_ <= 0.0 || tyLeChiTra_ > 1.0) {
            throw std::invalid_argument("Ty le chi tra phai trong khoang (0, 1].");
        }
    }

    double getTyLeChiTra() const { return tyLeChiTra_; }

    double tinhPhi() const override {
        // He so loai Bao hiem Suc khoe = 1.35; phu phi +15% neu co tien su benh
        double phi = congThucPhi_->tinhPhi(taoThongTinTinhPhi(1.35));
        if (khachHang_->coTienSuBenh()) {
            phi *= 1.15;
        }
        return phi;
    }

    double mucBoiThuongToiDa() const override {
        return soTienBaoHiem_ * tyLeChiTra_;
    }

    bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                          const NgayThang& ngaySuKien,
                          std::string& lyDoTuChoi) const override {
        if (!HopDongBaoHiem::kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi)) {
            return false;
        }
        if (!suKienThuocDanhSach(loaiSuKien, suKienDuocBaoHiem())) {
            lyDoTuChoi = "Su kien '" + tenLoaiSuKien(loaiSuKien) +
                         "' khong thuoc pham vi Bao hiem Suc khoe.";
            return false;
        }
        return true;
    }

    LoaiHopDong loaiHopDong() const override {
        return LoaiHopDong::SUC_KHOE;
    }

    std::vector<LoaiSuKien> suKienDuocBaoHiem() const override {
        std::vector<LoaiSuKien> ds = BaoHiemNhanTho::suKienDuocBaoHiem();
        ds.push_back(LoaiSuKien::NAM_VIEN);
        ds.push_back(LoaiSuKien::PHAU_THUAT);
        return ds;
    }

    std::string thongTinChiTiet() const override {
        std::ostringstream oss;
        oss << BaoHiemNhanTho::thongTinChiTiet() << "\n"
            << "Ty le chi tra  : " << static_cast<int>(tyLeChiTra_ * 100) << "%";
        return oss.str();
    }
};

// -------------------- 3. Bao hiem Suc khoe Cao cap --------------------
class BaoHiemSucKhoeCaoCap : public BaoHiemSucKhoe {
private:
    bool baoLanhQuocTe_;
    double hanMucBoSungNgoaiTru_;

public:
    BaoHiemSucKhoeCaoCap(const std::string& maHopDong,
                         KhachHang* khachHang,
                         CongThucPhi* congThucPhi,
                         double phiCoBan,
                         double soTienBaoHiem,
                         const NgayThang& ngayBatDau,
                         int thoiHanThang,
                         const std::string& nguoiThuHuong,
                         bool baoLanhQuocTe,
                         double hanMucBoSungNgoaiTru)
        : BaoHiemSucKhoe(maHopDong, khachHang, congThucPhi, phiCoBan,
                         soTienBaoHiem, ngayBatDau, thoiHanThang,
                         nguoiThuHuong, 1.0),
          baoLanhQuocTe_(baoLanhQuocTe),
          hanMucBoSungNgoaiTru_(hanMucBoSungNgoaiTru) {
        if (hanMucBoSungNgoaiTru_ < 0.0) {
            throw std::invalid_argument("Han muc bo sung ngoai tru khong duoc am.");
        }
    }

    bool coBaoLanhQuocTe() const { return baoLanhQuocTe_; }
    double getHanMucBoSungNgoaiTru() const { return hanMucBoSungNgoaiTru_; }

    double tinhPhi() const override {
        // Goi cao cap: he so 1.90 neu co bao lanh quoc te, nguoc lai 1.70;
        // phu phi +10% neu khach hang co tien su benh
        double heSo = baoLanhQuocTe_ ? 1.90 : 1.70;
        double phi = congThucPhi_->tinhPhi(taoThongTinTinhPhi(heSo));
        if (khachHang_->coTienSuBenh()) {
            phi *= 1.10;
        }
        return phi;
    }

    double mucBoiThuongToiDa() const override {
        return BaoHiemSucKhoe::mucBoiThuongToiDa() + hanMucBoSungNgoaiTru_;
    }

    bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                          const NgayThang& ngaySuKien,
                          std::string& lyDoTuChoi) const override {
        if (!HopDongBaoHiem::kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi)) {
            return false;
        }
        if (!suKienThuocDanhSach(loaiSuKien, suKienDuocBaoHiem())) {
            lyDoTuChoi = "Su kien '" + tenLoaiSuKien(loaiSuKien) +
                         "' khong thuoc pham vi Bao hiem Suc khoe Cao cap.";
            return false;
        }
        return true;
    }

    LoaiHopDong loaiHopDong() const override {
        return LoaiHopDong::SUC_KHOE_CAO_CAP;
    }

    std::vector<LoaiSuKien> suKienDuocBaoHiem() const override {
        std::vector<LoaiSuKien> ds = BaoHiemSucKhoe::suKienDuocBaoHiem();
        ds.push_back(LoaiSuKien::DIEU_TRI_NGOAI_TRU);
        return ds;
    }

    std::string thongTinChiTiet() const override {
        std::ostringstream oss;
        oss << BaoHiemSucKhoe::thongTinChiTiet() << "\n"
            << "Bao lanh QT    : " << (baoLanhQuocTe_ ? "Co" : "Khong") << "\n"
            << "Bo sung ngoai tru: " << dinhDangTien(hanMucBoSungNgoaiTru_);
        return oss.str();
    }
};

// -------------------- 4. Bao hiem Xe co gioi --------------------
class BaoHiemXeCoGioi : public HopDongBaoHiem {
private:
    std::string bienSoXe_;
    std::string loaiXe_;
    double giaTriXe_;
    double mucKhauTru_;

    // He so theo loai xe: Xe may 0.80 | O to con 1.20 | Xe tai 1.50 | Khac 1.10
    double heSoLoaiXe() const {
        std::string lower = chuyenChuThuong(loaiXe_);
        if (lower.find("may") != std::string::npos) return 0.80;
        if (lower.find("tai") != std::string::npos) return 1.50;
        if (lower.find("o to") != std::string::npos || lower.find("oto") != std::string::npos) return 1.20;
        return 1.10;
    }

public:
    BaoHiemXeCoGioi(const std::string& maHopDong,
                    KhachHang* khachHang,
                    CongThucPhi* congThucPhi,
                    double phiCoBan,
                    double soTienBaoHiem,
                    const NgayThang& ngayBatDau,
                    int thoiHanThang,
                    const std::string& bienSoXe,
                    const std::string& loaiXe,
                    double giaTriXe,
                    double mucKhauTru)
        : HopDongBaoHiem(maHopDong, khachHang, congThucPhi, phiCoBan,
                         soTienBaoHiem, ngayBatDau, thoiHanThang),
          bienSoXe_(bienSoXe),
          loaiXe_(loaiXe),
          giaTriXe_(giaTriXe),
          mucKhauTru_(mucKhauTru) {
        if (bienSoXe_.empty() || loaiXe_.empty()) {
            throw std::invalid_argument("Bien so xe va loai xe khong duoc rong.");
        }
        if (giaTriXe_ <= 0.0) {
            throw std::invalid_argument("Gia tri xe phai lon hon 0.");
        }
        if (mucKhauTru_ < 0.0) {
            throw std::invalid_argument("Muc khau tru khong duoc am.");
        }
    }

    const std::string& getBienSoXe() const { return bienSoXe_; }
    const std::string& getLoaiXe() const { return loaiXe_; }
    double getGiaTriXe() const { return giaTriXe_; }
    double getMucKhauTru() const { return mucKhauTru_; }

    double tinhPhi() const override {
        // He so xe co gioi = 1.15 * heSoLoaiXe
        return congThucPhi_->tinhPhi(taoThongTinTinhPhi(1.15 * heSoLoaiXe()));
    }

    double mucBoiThuongToiDa() const override {
        double gioiHan = std::min(soTienBaoHiem_, giaTriXe_) - mucKhauTru_;
        return (gioiHan > 0.0) ? gioiHan : 0.0;
    }

    bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                          const NgayThang& ngaySuKien,
                          std::string& lyDoTuChoi) const override {
        if (!HopDongBaoHiem::kiemTraDieuKien(loaiSuKien, ngaySuKien, lyDoTuChoi)) {
            return false;
        }
        if (!suKienThuocDanhSach(loaiSuKien, suKienDuocBaoHiem())) {
            lyDoTuChoi = "Su kien '" + tenLoaiSuKien(loaiSuKien) +
                         "' khong thuoc pham vi Bao hiem Xe co gioi.";
            return false;
        }
        if (mucBoiThuongToiDa() <= 0.0) {
            lyDoTuChoi = "Han muc boi thuong toi da bang 0 (muc khau tru lon hon gia tri bao hiem).";
            return false;
        }
        return true;
    }

    LoaiHopDong loaiHopDong() const override {
        return LoaiHopDong::XE_CO_GIOI;
    }

    std::vector<LoaiSuKien> suKienDuocBaoHiem() const override {
        std::vector<LoaiSuKien> ds;
        ds.push_back(LoaiSuKien::TAI_NAN_GIAO_THONG);
        ds.push_back(LoaiSuKien::MAT_CAP_XE);
        ds.push_back(LoaiSuKien::THIEN_TAI_XE);
        return ds;
    }

    std::string thongTinChiTiet() const override {
        std::ostringstream oss;
        oss << HopDongBaoHiem::thongTinChiTiet() << "\n"
            << "Bien so xe     : " << bienSoXe_ << "\n"
            << "Loai xe        : " << loaiXe_ << "\n"
            << "Gia tri xe     : " << dinhDangTien(giaTriXe_) << "\n"
            << "Muc khau tru   : " << dinhDangTien(mucKhauTru_);
        return oss.str();
    }
};

// ============================================================================
// PHAN 6: LOP YEU CAU BOI THUONG
// ============================================================================

class YeuCauBoiThuong {
private:
    std::string maYeuCau_;
    std::string maHopDong_;
    LoaiSuKien loaiSuKien_;
    NgayThang ngaySuKien_;
    double soTienYeuCau_;
    std::string moTaSuKien_;
    TrangThaiYeuCau trangThai_;
    double soTienDuocDuyet_;
    std::string lyDoKetQua_;

public:
    YeuCauBoiThuong(const std::string& maYeuCau,
                    const std::string& maHopDong,
                    LoaiSuKien loaiSuKien,
                    const NgayThang& ngaySuKien,
                    double soTienYeuCau,
                    const std::string& moTaSuKien)
        : maYeuCau_(maYeuCau),
          maHopDong_(maHopDong),
          loaiSuKien_(loaiSuKien),
          ngaySuKien_(ngaySuKien),
          soTienYeuCau_(soTienYeuCau),
          moTaSuKien_(moTaSuKien),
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

    const std::string& getMaYeuCau() const { return maYeuCau_; }
    const std::string& getMaHopDong() const { return maHopDong_; }
    LoaiSuKien getLoaiSuKien() const { return loaiSuKien_; }
    const NgayThang& getNgaySuKien() const { return ngaySuKien_; }
    double getSoTienYeuCau() const { return soTienYeuCau_; }
    const std::string& getMoTaSuKien() const { return moTaSuKien_; }
    TrangThaiYeuCau getTrangThai() const { return trangThai_; }
    double getSoTienDuocDuyet() const { return soTienDuocDuyet_; }
    const std::string& getLyDoKetQua() const { return lyDoKetQua_; }

    void duyet(double soTienDuyet, const std::string& ghiChu) {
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

    void tuChoi(const std::string& lyDo) {
        if (trangThai_ != TrangThaiYeuCau::CHO_XET_DUYET) {
            throw std::logic_error("Yeu cau nay da duoc xet duyet truoc do.");
        }
        trangThai_ = TrangThaiYeuCau::TU_CHOI;
        soTienDuocDuyet_ = 0.0;
        lyDoKetQua_ = lyDo;
    }

    std::string thongTinChiTiet() const {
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
};

// ============================================================================
// PHAN 7: FACTORY PATTERN - KHOI TAO HOP DONG VA CONG THUC PHI
// ============================================================================

class HopDongFactory {
public:
    static HopDongBaoHiem* taoHopDong(const ThongTinTaoHopDong& info,
                                      KhachHang* khachHang,
                                      CongThucPhi* congThucPhi) {
        switch (info.loai) {
            case LoaiHopDong::NHAN_THO:
                return new BaoHiemNhanTho(
                    info.maHopDong, khachHang, congThucPhi,
                    info.phiCoBan, info.soTienBaoHiem,
                    info.ngayBatDau, info.thoiHanThang,
                    info.nguoiThuHuong);

            case LoaiHopDong::SUC_KHOE:
                return new BaoHiemSucKhoe(
                    info.maHopDong, khachHang, congThucPhi,
                    info.phiCoBan, info.soTienBaoHiem,
                    info.ngayBatDau, info.thoiHanThang,
                    info.nguoiThuHuong, info.tyLeChiTra);

            case LoaiHopDong::SUC_KHOE_CAO_CAP:
                return new BaoHiemSucKhoeCaoCap(
                    info.maHopDong, khachHang, congThucPhi,
                    info.phiCoBan, info.soTienBaoHiem,
                    info.ngayBatDau, info.thoiHanThang,
                    info.nguoiThuHuong, info.baoLanhQuocTe,
                    info.hanMucBoSungNgoaiTru);

            case LoaiHopDong::XE_CO_GIOI:
                return new BaoHiemXeCoGioi(
                    info.maHopDong, khachHang, congThucPhi,
                    info.phiCoBan, info.soTienBaoHiem,
                    info.ngayBatDau, info.thoiHanThang,
                    info.bienSoXe, info.loaiXe,
                    info.giaTriXe, info.mucKhauTru);
        }
        throw std::invalid_argument("Loai hop dong khong hop le.");
    }

    static CongThucPhi* taoCongThucPhi(LoaiCongThucPhi loai) {
        switch (loai) {
            case LoaiCongThucPhi::THEO_TUOI:
                return new CongThucTheoTuoi();
            case LoaiCongThucPhi::THEO_NGHE_NGHIEP:
                return new CongThucTheoNgheNghiep();
            case LoaiCongThucPhi::THEO_THOI_HAN:
                return new CongThucTheoThoiHan();
        }
        throw std::invalid_argument("Loai cong thuc tinh phi khong hop le.");
    }
};

// ============================================================================
// PHAN 8: LOP CONG TY BAO HIEM (DIEU PHOI NGHIEP VU & QUAN LY DANH SACH)
// ============================================================================

class CongTyBaoHiem {
private:
    std::string tenCongTy_;
    std::vector<KhachHang*> danhSachKhachHang_;
    std::vector<HopDongBaoHiem*> danhSachHopDong_;
    std::vector<YeuCauBoiThuong*> danhSachYeuCau_;
    CongThucPhi* congThucMacDinh_;

    int demKhachHang_;
    int demHopDong_;
    int demYeuCau_;

    // Khong cho phep sao chep doi tuong CongTyBaoHiem de tranh loi quan ly con tro
    CongTyBaoHiem(const CongTyBaoHiem&);
    CongTyBaoHiem& operator=(const CongTyBaoHiem&);

    std::string sinhMa(const std::string& tienTo, int& boDem) {
        ++boDem;
        std::ostringstream oss;
        oss << tienTo << std::setfill('0') << std::setw(3) << boDem;
        return oss.str();
    }

public:
    explicit CongTyBaoHiem(const std::string& tenCongTy = "Cong ty Bao hiem Mo phong A3")
        : tenCongTy_(tenCongTy),
          congThucMacDinh_(HopDongFactory::taoCongThucPhi(LoaiCongThucPhi::THEO_TUOI)),
          demKhachHang_(0),
          demHopDong_(0),
          demYeuCau_(0) {}

    ~CongTyBaoHiem() {
        for (std::size_t i = 0; i < danhSachYeuCau_.size(); ++i) {
            delete danhSachYeuCau_[i];
        }
        for (std::size_t i = 0; i < danhSachHopDong_.size(); ++i) {
            delete danhSachHopDong_[i];
        }
        for (std::size_t i = 0; i < danhSachKhachHang_.size(); ++i) {
            delete danhSachKhachHang_[i];
        }
        delete congThucMacDinh_;
    }

    const std::string& getTenCongTy() const { return tenCongTy_; }

    // -------------------- Quan ly khach hang --------------------
    KhachHang* taoKhachHang(const std::string& hoTen,
                            int tuoi,
                            const std::string& ngheNghiep,
                            int mucRuiRoNgheNghiep,
                            const std::string& soDienThoai,
                            bool tienSuBenh) {
        std::string maKH = sinhMa("KH", demKhachHang_);
        KhachHang* kh = new KhachHang(
            maKH, hoTen, tuoi, ngheNghiep, mucRuiRoNgheNghiep, soDienThoai, tienSuBenh);
        danhSachKhachHang_.push_back(kh);
        return kh;
    }

    KhachHang* timKhachHang(const std::string& maKH) const {
        for (std::size_t i = 0; i < danhSachKhachHang_.size(); ++i) {
            if (bangKhongPhanBietHoaThuong(danhSachKhachHang_[i]->getMaKH(), maKH)) {
                return danhSachKhachHang_[i];
            }
        }
        return NULL;
    }

    const std::vector<KhachHang*>& getDanhSachKhachHang() const {
        return danhSachKhachHang_;
    }

    // -------------------- Quan ly hop dong --------------------
    HopDongBaoHiem* lapHopDong(ThongTinTaoHopDong info, KhachHang* khachHang) {
        return lapHopDong(info, khachHang, congThucMacDinh_->loaiCongThuc());
    }

    HopDongBaoHiem* lapHopDong(ThongTinTaoHopDong info,
                               KhachHang* khachHang,
                               LoaiCongThucPhi loaiCongThuc) {
        if (khachHang == NULL) {
            throw std::invalid_argument("Khach hang khong ton tai.");
        }
        if (info.maHopDong.empty()) {
            info.maHopDong = sinhMa("HD", demHopDong_);
        } else if (timHopDongTheoMa(info.maHopDong) != NULL) {
            throw std::runtime_error("Ma hop dong '" + info.maHopDong + "' da ton tai.");
        }

        CongThucPhi* congThuc = HopDongFactory::taoCongThucPhi(loaiCongThuc);
        HopDongBaoHiem* hopDong = NULL;
        try {
            hopDong = HopDongFactory::taoHopDong(info, khachHang, congThuc);
        } catch (...) {
            delete congThuc;
            throw;
        }
        danhSachHopDong_.push_back(hopDong);
        return hopDong;
    }

    HopDongBaoHiem* timHopDongTheoMa(const std::string& maHD) const {
        for (std::size_t i = 0; i < danhSachHopDong_.size(); ++i) {
            if (bangKhongPhanBietHoaThuong(danhSachHopDong_[i]->getMaHopDong(), maHD)) {
                return danhSachHopDong_[i];
            }
        }
        return NULL;
    }

    std::vector<HopDongBaoHiem*> traCuuHopDongTheoKhachHang(const std::string& tuKhoa) const {
        std::vector<HopDongBaoHiem*> ketQua;
        for (std::size_t i = 0; i < danhSachHopDong_.size(); ++i) {
            KhachHang* kh = danhSachHopDong_[i]->getKhachHang();
            if (bangKhongPhanBietHoaThuong(kh->getMaKH(), tuKhoa) ||
                chuaKhongPhanBietHoaThuong(kh->getHoTen(), tuKhoa)) {
                ketQua.push_back(danhSachHopDong_[i]);
            }
        }
        return ketQua;
    }

    const std::vector<HopDongBaoHiem*>& getDanhSachHopDong() const {
        return danhSachHopDong_;
    }

    void capNhatTrangThaiHopDong(const std::string& maHD, TrangThaiHopDong trangThai) {
        HopDongBaoHiem* hd = timHopDongTheoMa(maHD);
        if (hd == NULL) {
            throw std::runtime_error("Khong tim thay hop dong co ma '" + maHD + "'.");
        }
        hd->setTrangThai(trangThai);
    }

    // -------------------- Strategy cong thuc tinh phi --------------------
    CongThucPhi* getCongThucMacDinh() const { return congThucMacDinh_; }

    void doiCongThucMacDinh(LoaiCongThucPhi loai) {
        CongThucPhi* moi = HopDongFactory::taoCongThucPhi(loai);
        delete congThucMacDinh_;
        congThucMacDinh_ = moi;
    }

    double doiCongThucChoHopDong(const std::string& maHD, LoaiCongThucPhi loai) {
        HopDongBaoHiem* hd = timHopDongTheoMa(maHD);
        if (hd == NULL) {
            throw std::runtime_error("Khong tim thay hop dong co ma '" + maHD + "'.");
        }
        if (hd->getTrangThai() == TrangThaiHopDong::DA_HUY) {
            throw std::runtime_error("Khong the doi cong thuc phi cho hop dong da huy.");
        }
        hd->setCongThucPhi(HopDongFactory::taoCongThucPhi(loai));
        return hd->tinhPhi();
    }

    // -------------------- Boi thuong & xet duyet --------------------
    YeuCauBoiThuong* nopYeuCauBoiThuong(const std::string& maHD,
                                         LoaiSuKien loaiSuKien,
                                         const NgayThang& ngaySuKien,
                                         double soTienYeuCau,
                                         const std::string& moTa) {
        HopDongBaoHiem* hd = timHopDongTheoMa(maHD);
        if (hd == NULL) {
            throw std::runtime_error("Khong tim thay hop dong co ma '" + maHD + "'.");
        }
        if (soTienYeuCau <= 0.0) {
            throw std::invalid_argument("So tien yeu cau boi thuong phai lon hon 0.");
        }
        if (!ngaySuKien.hopLe()) {
            throw std::invalid_argument("Ngay xay ra su kien khong hop le.");
        }

        std::string maYC = sinhMa("YC", demYeuCau_);
        YeuCauBoiThuong* yc = new YeuCauBoiThuong(
            maYC, hd->getMaHopDong(), loaiSuKien, ngaySuKien, soTienYeuCau, moTa);
        danhSachYeuCau_.push_back(yc);
        return yc;
    }

    YeuCauBoiThuong* xetDuyetYeuCau(const std::string& maYC) {
        YeuCauBoiThuong* yc = timYeuCauTheoMa(maYC);
        if (yc == NULL) {
            throw std::runtime_error("Khong tim thay yeu cau boi thuong co ma '" + maYC + "'.");
        }
        if (yc->getTrangThai() != TrangThaiYeuCau::CHO_XET_DUYET) {
            throw std::runtime_error("Yeu cau '" + yc->getMaYeuCau() + "' da duoc xet duyet truoc do (" +
                                     tenTrangThaiYeuCau(yc->getTrangThai()) + ").");
        }

        HopDongBaoHiem* hd = timHopDongTheoMa(yc->getMaHopDong());
        if (hd == NULL) {
            yc->tuChoi("Hop dong lien ket khong con ton tai trong he thong.");
            return yc;
        }

        std::string lyDoTuChoi;
        if (!hd->kiemTraDieuKien(yc->getLoaiSuKien(), yc->getNgaySuKien(), lyDoTuChoi)) {
            yc->tuChoi(lyDoTuChoi);
            return yc;
        }

        double hanMucToiDa = hd->mucBoiThuongToiDa();
        double soTienDuyet = std::min(yc->getSoTienYeuCau(), hanMucToiDa);
        std::string ghiChu;
        if (yc->getSoTienYeuCau() > hanMucToiDa) {
            ghiChu = "Duyet chi tra toi da theo han muc hop dong (" +
                     dinhDangTien(hanMucToiDa) + ").";
        } else {
            ghiChu = "Du dieu kien boi thuong; duyet chi tra toan bo so tien yeu cau.";
        }
        yc->duyet(soTienDuyet, ghiChu);
        return yc;
    }

    std::vector<YeuCauBoiThuong*> xetDuyetTatCaChoDuyet() {
        std::vector<YeuCauBoiThuong*> daXuLy;
        for (std::size_t i = 0; i < danhSachYeuCau_.size(); ++i) {
            if (danhSachYeuCau_[i]->getTrangThai() == TrangThaiYeuCau::CHO_XET_DUYET) {
                xetDuyetYeuCau(danhSachYeuCau_[i]->getMaYeuCau());
                daXuLy.push_back(danhSachYeuCau_[i]);
            }
        }
        return daXuLy;
    }

    YeuCauBoiThuong* timYeuCauTheoMa(const std::string& maYC) const {
        for (std::size_t i = 0; i < danhSachYeuCau_.size(); ++i) {
            if (bangKhongPhanBietHoaThuong(danhSachYeuCau_[i]->getMaYeuCau(), maYC)) {
                return danhSachYeuCau_[i];
            }
        }
        return NULL;
    }

    std::vector<YeuCauBoiThuong*> timYeuCauTheoHopDong(const std::string& maHD) const {
        std::vector<YeuCauBoiThuong*> ketQua;
        for (std::size_t i = 0; i < danhSachYeuCau_.size(); ++i) {
            if (bangKhongPhanBietHoaThuong(danhSachYeuCau_[i]->getMaHopDong(), maHD)) {
                ketQua.push_back(danhSachYeuCau_[i]);
            }
        }
        return ketQua;
    }

    std::vector<YeuCauBoiThuong*> getDanhSachYeuCauChoDuyet() const {
        std::vector<YeuCauBoiThuong*> ketQua;
        for (std::size_t i = 0; i < danhSachYeuCau_.size(); ++i) {
            if (danhSachYeuCau_[i]->getTrangThai() == TrangThaiYeuCau::CHO_XET_DUYET) {
                ketQua.push_back(danhSachYeuCau_[i]);
            }
        }
        return ketQua;
    }

    const std::vector<YeuCauBoiThuong*>& getDanhSachYeuCau() const {
        return danhSachYeuCau_;
    }

    // -------------------- Thong ke tai chinh --------------------
    ThongKeTaiChinh thongKeTaiChinh() const {
        ThongKeTaiChinh tk;
        tk.theoLoai.push_back(ThongKeLoaiHopDong(LoaiHopDong::NHAN_THO));
        tk.theoLoai.push_back(ThongKeLoaiHopDong(LoaiHopDong::SUC_KHOE));
        tk.theoLoai.push_back(ThongKeLoaiHopDong(LoaiHopDong::SUC_KHOE_CAO_CAP));
        tk.theoLoai.push_back(ThongKeLoaiHopDong(LoaiHopDong::XE_CO_GIOI));

        for (std::size_t i = 0; i < danhSachHopDong_.size(); ++i) {
            HopDongBaoHiem* hd = danhSachHopDong_[i];
            ++tk.tongHopDong;
            if (hd->getTrangThai() == TrangThaiHopDong::DANG_HIEU_LUC) {
                ++tk.hopDongHieuLuc;
            } else {
                ++tk.hopDongHetHanHoacHuy;
            }

            if (hd->getTrangThai() != TrangThaiHopDong::DA_HUY) {
                double phi = hd->tinhPhi();
                tk.tongPhiThu += phi;
                for (std::size_t j = 0; j < tk.theoLoai.size(); ++j) {
                    if (tk.theoLoai[j].loai == hd->loaiHopDong()) {
                        ++tk.theoLoai[j].soLuong;
                        tk.theoLoai[j].tongPhi += phi;
                        break;
                    }
                }
            }
        }

        for (std::size_t i = 0; i < danhSachYeuCau_.size(); ++i) {
            YeuCauBoiThuong* yc = danhSachYeuCau_[i];
            ++tk.tongYeuCau;
            switch (yc->getTrangThai()) {
                case TrangThaiYeuCau::CHO_XET_DUYET:
                    ++tk.yeuCauChoDuyet;
                    break;
                case TrangThaiYeuCau::DA_DUYET:
                    ++tk.yeuCauDaDuyet;
                    tk.tongTienChi += yc->getSoTienDuocDuyet();
                    break;
                case TrangThaiYeuCau::TU_CHOI:
                    ++tk.yeuCauTuChoi;
                    break;
            }
        }

        tk.chenhLechThuChi = tk.tongPhiThu - tk.tongTienChi;
        tk.tyLeBoiThuongPhanTram =
            (tk.tongPhiThu > 0.0) ? (tk.tongTienChi / tk.tongPhiThu) * 100.0 : 0.0;

        return tk;
    }
};

// ============================================================================
// PHAN 9: CAC HAM HIEN THI VA XU LY TUNG CHUC NANG MENU
// ============================================================================

void inDuongKe(char kyTu = '-', int doDai = 64) {
    std::cout << std::string(static_cast<std::size_t>(doDai), kyTu) << "\n";
}

LoaiCongThucPhi chonLoaiCongThuc() {
    std::cout << "\nChon cong thuc tinh phi:\n"
              << "  1. Theo tuoi\n"
              << "  2. Theo muc rui ro nghe nghiep\n"
              << "  3. Theo thoi han hop dong\n";
    int chon = nhapSoNguyen("Lua chon (1-3): ", 1, 3);
    return static_cast<LoaiCongThucPhi>(chon);
}

LoaiSuKien chonLoaiSuKien() {
    std::cout << "\nChon loai su kien bao hiem:\n"
              << "  1. Tu vong\n"
              << "  2. Thuong tat vinh vien\n"
              << "  3. Nam vien dieu tri noi tru\n"
              << "  4. Phau thuat\n"
              << "  5. Dieu tri ngoai tru\n"
              << "  6. Tai nan giao thong\n"
              << "  7. Mat cap xe\n"
              << "  8. Thien tai gay hu hong xe\n";
    int chon = nhapSoNguyen("Lua chon su kien (1-8): ", 1, 8);
    return static_cast<LoaiSuKien>(chon);
}

KhachHang* taoKhachHangMoiQuaInput(CongTyBaoHiem& congTy) {
    std::cout << "\n--- Nhap thong tin khach hang moi ---\n";
    std::string hoTen = nhapChuoiKhongRong("Ho ten khach hang: ");
    int tuoi = nhapSoNguyen("Tuoi (1-100): ", 1, 100);
    std::string ngheNghiep = nhapChuoiKhongRong("Nghe nghiep: ");
    std::cout << "Muc rui ro nghe nghiep:\n"
              << "  1. Thap (Van phong / Giao duc)\n"
              << "  2. Trung binh (Ky thuat / Dich vu)\n"
              << "  3. Cao (Xay dung / Ham mo / Van tai nang)\n";
    int mucRuiRo = nhapSoNguyen("Chon muc rui ro (1-3): ", 1, 3);
    std::string sdt = nhapChuoiKhongRong("So dien thoai: ");
    bool tienSuBenh = nhapCoKhong("Co tien su benh ly khong? (c/k): ");

    KhachHang* kh = congTy.taoKhachHang(hoTen, tuoi, ngheNghiep, mucRuiRo, sdt, tienSuBenh);
    std::cout << "-> Da tao khach hang: " << kh->moTaTomTat() << "\n";
    return kh;
}

KhachHang* chonHoacTaoKhachHang(CongTyBaoHiem& congTy) {
    const std::vector<KhachHang*>& dsKH = congTy.getDanhSachKhachHang();
    if (dsKH.empty()) {
        return taoKhachHangMoiQuaInput(congTy);
    }

    std::cout << "\nChon khach hang:\n"
              << "  1. Tao khach hang moi\n"
              << "  2. Chon tu danh sach khach hang hien co (" << dsKH.size() << ")\n";
    int chon = nhapSoNguyen("Lua chon (1-2): ", 1, 2);
    if (chon == 1) {
        return taoKhachHangMoiQuaInput(congTy);
    }

    std::cout << "\nDanh sach khach hang:\n";
    for (std::size_t i = 0; i < dsKH.size(); ++i) {
        std::cout << "  - " << dsKH[i]->moTaTomTat() << "\n";
    }
    while (true) {
        std::string maKH = nhapChuoiKhongRong("Nhap ma khach hang (hoac '0' de huy): ");
        if (maKH == "0") {
            return NULL;
        }
        KhachHang* kh = congTy.timKhachHang(maKH);
        if (kh != NULL) {
            return kh;
        }
        std::cout << "Loi nghiep vu: Khong tim thay khach hang co ma '" << maKH << "'. Vui long thu lai.\n";
    }
}

void inDanhSachHopDongTomTat(const std::vector<HopDongBaoHiem*>& ds) {
    std::cout << "\nDanh sach hop dong hien co:\n";
    for (std::size_t i = 0; i < ds.size(); ++i) {
        HopDongBaoHiem* hd = ds[i];
        std::cout << "  - " << hd->getMaHopDong()
                  << " | " << tenLoaiHopDong(hd->loaiHopDong())
                  << " | KH: " << hd->getKhachHang()->getHoTen()
                  << " | Trang thai: " << tenTrangThaiHopDong(hd->getTrangThai())
                  << " | Phi: " << dinhDangTien(hd->tinhPhi()) << "\n";
    }
}

void inChiTietHopDongKemYeuCau(const CongTyBaoHiem& congTy, const HopDongBaoHiem* hd) {
    inDuongKe();
    std::cout << hd->thongTinChiTiet() << "\n";
    std::vector<YeuCauBoiThuong*> dsYC = congTy.timYeuCauTheoHopDong(hd->getMaHopDong());
    if (!dsYC.empty()) {
        std::cout << "Cac yeu cau boi thuong lien quan (" << dsYC.size() << "):\n";
        for (std::size_t i = 0; i < dsYC.size(); ++i) {
            YeuCauBoiThuong* yc = dsYC[i];
            std::cout << "  * [" << yc->getMaYeuCau() << "] "
                      << tenLoaiSuKien(yc->getLoaiSuKien())
                      << " (" << yc->getNgaySuKien().toString() << ") - YC: "
                      << dinhDangTien(yc->getSoTienYeuCau())
                      << " -> " << tenTrangThaiYeuCau(yc->getTrangThai());
            if (yc->getTrangThai() == TrangThaiYeuCau::DA_DUYET) {
                std::cout << " (" << dinhDangTien(yc->getSoTienDuocDuyet()) << ")";
            } else if (yc->getTrangThai() == TrangThaiYeuCau::TU_CHOI) {
                std::cout << " (" << yc->getLyDoKetQua() << ")";
            }
            std::cout << "\n";
        }
    }
    inDuongKe();
}

void hienThiMenuChinh(const CongTyBaoHiem& congTy) {
    std::cout << "\n";
    inDuongKe('=');
    std::cout << "  " << congTy.getTenCongTy() << "\n"
              << "  (Mo phong hoc tap - he so mang tinh minh hoa)\n"
              << "  Cong thuc mac dinh: " << congTy.getCongThucMacDinh()->tenCongThuc() << "\n";
    inDuongKe('=');
    std::cout << "  1. Lap hop dong bao hiem\n"
              << "  2. Chon cong thuc tinh phi\n"
              << "  3. Nop yeu cau boi thuong\n"
              << "  4. Xet duyet yeu cau boi thuong\n"
              << "  5. Tra cuu hop dong\n"
              << "  6. Thong ke phi thu, tien chi\n"
              << "  0. Thoat\n";
    inDuongKe('-');
}

// Chuc nang 1: Lap hop dong bao hiem
void xuLyLapHopDong(CongTyBaoHiem& congTy) {
    std::cout << "\n=== 1. LAP HOP DONG BAO HIEM ===\n";
    std::cout << "Chon loai bao hiem:\n"
              << "  1. Bao hiem Nhan tho\n"
              << "  2. Bao hiem Suc khoe\n"
              << "  3. Bao hiem Suc khoe Cao cap\n"
              << "  4. Bao hiem Xe co gioi\n"
              << "  0. Quay lai menu chinh\n";
    int chonLoai = nhapSoNguyen("Lua chon (0-4): ", 0, 4);
    if (chonLoai == 0) {
        return;
    }

    KhachHang* kh = chonHoacTaoKhachHang(congTy);
    if (kh == NULL) {
        std::cout << "Da huy lap hop dong.\n";
        return;
    }

    ThongTinTaoHopDong info;
    info.loai = static_cast<LoaiHopDong>(chonLoai);
    info.phiCoBan = nhapSoThuc("Nhap phi co ban hang nam (VND, > 0): ", 1000.0, 1e11);
    info.soTienBaoHiem = nhapSoThuc("Nhap so tien bao hiem / han muc goc (VND, > 0): ", 10000.0, 1e13);
    info.ngayBatDau = nhapNgayThang("Nhap ngay bat dau hieu luc (dd/mm/yyyy): ");
    info.thoiHanThang = nhapSoNguyen("Nhap thoi han hop dong (so thang, 1-360): ", 1, 360);

    if (info.loai == LoaiHopDong::XE_CO_GIOI) {
        info.bienSoXe = nhapChuoiKhongRong("Nhap bien so xe (VD: 51A-12345): ");
        std::cout << "Chon loai xe:\n"
                  << "  1. Xe may\n"
                  << "  2. O to con\n"
                  << "  3. Xe tai\n";
        int loaiXeIdx = nhapSoNguyen("Lua chon loai xe (1-3): ", 1, 3);
        if (loaiXeIdx == 1) info.loaiXe = "Xe may";
        else if (loaiXeIdx == 2) info.loaiXe = "O to con";
        else info.loaiXe = "Xe tai";

        info.giaTriXe = nhapSoThuc("Nhap gia tri xe (VND): ", 100000.0, 1e13);
        info.mucKhauTru = nhapSoThuc("Nhap muc khau tru moi vu (VND, >= 0): ", 0.0, info.giaTriXe);
    } else {
        info.nguoiThuHuong = nhapChuoiKhongRong("Nhap ho ten nguoi thu huong: ");
        if (info.loai == LoaiHopDong::SUC_KHOE) {
            int phanTram = nhapSoNguyen("Nhap ty le chi tra y te (%, 10-100, mac dinh 80): ", 10, 100);
            info.tyLeChiTra = static_cast<double>(phanTram) / 100.0;
        } else if (info.loai == LoaiHopDong::SUC_KHOE_CAO_CAP) {
            info.baoLanhQuocTe = nhapCoKhong("Dang ky bao lanh vien phi quoc te? (c/k): ");
            info.hanMucBoSungNgoaiTru = nhapSoThuc("Nhap han muc bo sung ngoai tru (VND, >= 0): ", 0.0, 1e12);
        }
    }

    LoaiCongThucPhi loaiCongThuc = congTy.getCongThucMacDinh()->loaiCongThuc();
    std::cout << "Cong thuc tinh phi hien tai: " << congTy.getCongThucMacDinh()->tenCongThuc() << "\n";
    if (nhapCoKhong("Ban co muon chon cong thuc tinh phi khac cho hop dong nay? (c/k): ")) {
        loaiCongThuc = chonLoaiCongThuc();
    }

    try {
        HopDongBaoHiem* hd = congTy.lapHopDong(info, kh, loaiCongThuc);
        std::cout << "\n-> Lap hop dong thanh cong!\n";
        inDuongKe();
        std::cout << hd->thongTinChiTiet() << "\n";
        inDuongKe();
    } catch (const std::exception& ex) {
        std::cout << "Loi nghiep vu khi lap hop dong: " << ex.what() << "\n";
    }
}

// Chuc nang 2: Chon cong thuc tinh phi (mac dinh hoac cho 1 hop dong cu the)
void xuLyChonCongThucPhi(CongTyBaoHiem& congTy) {
    std::cout << "\n=== 2. CHON CONG THUC TINH PHI ===\n";
    std::cout << "Cong thuc mac dinh hien tai: " << congTy.getCongThucMacDinh()->tenCongThuc() << "\n"
              << "Mo ta: " << congTy.getCongThucMacDinh()->moTaCongThuc() << "\n\n"
              << "  1. Doi cong thuc mac dinh cho hop dong moi\n"
              << "  2. Doi cong thuc va tinh lai phi cho mot hop dong hien co\n"
              << "  0. Quay lai menu chinh\n";

    int chon = nhapSoNguyen("Lua chon (0-2): ", 0, 2);
    if (chon == 0) {
        return;
    }

    if (chon == 1) {
        LoaiCongThucPhi loai = chonLoaiCongThuc();
        congTy.doiCongThucMacDinh(loai);
        std::cout << "-> Da cap nhat cong thuc mac dinh: "
                  << congTy.getCongThucMacDinh()->tenCongThuc() << "\n"
                  << "   " << congTy.getCongThucMacDinh()->moTaCongThuc() << "\n";
        return;
    }

    const std::vector<HopDongBaoHiem*>& dsHD = congTy.getDanhSachHopDong();
    if (dsHD.empty()) {
        std::cout << "Loi nghiep vu: Chua co hop dong nao trong he thong.\n";
        return;
    }
    inDanhSachHopDongTomTat(dsHD);

    std::string maHD = nhapChuoiKhongRong("Nhap ma hop dong can doi cong thuc: ");
    HopDongBaoHiem* hd = congTy.timHopDongTheoMa(maHD);
    if (hd == NULL) {
        std::cout << "Loi nghiep vu: Khong tim thay hop dong co ma '" << maHD << "'.\n";
        return;
    }

    double phiCu = hd->tinhPhi();
    LoaiCongThucPhi loai = chonLoaiCongThuc();
    try {
        double phiMoi = congTy.doiCongThucChoHopDong(maHD, loai);
        std::cout << "-> Da doi cong thuc cho hop dong " << hd->getMaHopDong() << "!\n"
                  << "   Cong thuc moi: " << hd->getCongThucPhi()->tenCongThuc() << "\n"
                  << "   Phi cu       : " << dinhDangTien(phiCu) << "\n"
                  << "   Phi moi      : " << dinhDangTien(phiMoi) << "\n";
    } catch (const std::exception& ex) {
        std::cout << "Loi nghiep vu: " << ex.what() << "\n";
    }
}

// Chuc nang 3: Nop yeu cau boi thuong
void xuLyNopYeuCauBoiThuong(CongTyBaoHiem& congTy) {
    std::cout << "\n=== 3. NOP YEU CAU BOI THUONG ===\n";
    const std::vector<HopDongBaoHiem*>& dsHD = congTy.getDanhSachHopDong();
    if (dsHD.empty()) {
        std::cout << "Loi nghiep vu: Chua co hop dong nao trong he thong de nop yeu cau.\n";
        return;
    }
    inDanhSachHopDongTomTat(dsHD);

    std::string maHD = nhapChuoiKhongRong("Nhap ma hop dong (hoac '0' de quay lai): ");
    if (maHD == "0") {
        return;
    }

    HopDongBaoHiem* hd = congTy.timHopDongTheoMa(maHD);
    if (hd == NULL) {
        std::cout << "Loi nghiep vu: Khong tim thay hop dong co ma '" << maHD << "'.\n";
        return;
    }

    LoaiSuKien suKien = chonLoaiSuKien();
    NgayThang ngaySuKien = nhapNgayThang("Nhap ngay xay ra su kien (dd/mm/yyyy): ");
    double soTienYC = nhapSoThuc("Nhap so tien yeu cau boi thuong (VND, > 0): ", 1000.0, 1e13);
    std::string moTa = docDong("Nhap mo ta ngan ve su kien (co the bo trong): ");

    try {
        YeuCauBoiThuong* yc = congTy.nopYeuCauBoiThuong(
            hd->getMaHopDong(), suKien, ngaySuKien, soTienYC, moTa);
        std::cout << "\n-> Da tiep nhan yeu cau boi thuong (cho xet duyet)!\n";
        inDuongKe();
        std::cout << yc->thongTinChiTiet() << "\n";
        inDuongKe();
    } catch (const std::exception& ex) {
        std::cout << "Loi nghiep vu: " << ex.what() << "\n";
    }
}

// Chuc nang 4: Xet duyet yeu cau boi thuong
void xuLyXetDuyet(CongTyBaoHiem& congTy) {
    std::cout << "\n=== 4. XET DUYET YEU CAU BOI THUONG ===\n";
    std::vector<YeuCauBoiThuong*> dsCho = congTy.getDanhSachYeuCauChoDuyet();
    if (dsCho.empty()) {
        std::cout << "Thong bao: Hien khong co yeu cau boi thuong nao dang cho xet duyet.\n";
        return;
    }

    std::cout << "Danh sach yeu cau cho xet duyet (" << dsCho.size() << "):\n";
    for (std::size_t i = 0; i < dsCho.size(); ++i) {
        YeuCauBoiThuong* yc = dsCho[i];
        std::cout << "  - " << yc->getMaYeuCau()
                  << " | HD: " << yc->getMaHopDong()
                  << " | Su kien: " << tenLoaiSuKien(yc->getLoaiSuKien())
                  << " | Ngay: " << yc->getNgaySuKien().toString()
                  << " | Tien YC: " << dinhDangTien(yc->getSoTienYeuCau()) << "\n";
    }

    std::cout << "\nChon thao tac:\n"
              << "  1. Xet duyet mot yeu cau theo ma\n"
              << "  2. Xet duyet tat ca yeu cau dang cho\n"
              << "  0. Quay lai menu chinh\n";
    int chon = nhapSoNguyen("Lua chon (0-2): ", 0, 2);
    if (chon == 0) {
        return;
    }

    if (chon == 1) {
        std::string maYC = nhapChuoiKhongRong("Nhap ma yeu cau can xet duyet: ");
        try {
            YeuCauBoiThuong* yc = congTy.xetDuyetYeuCau(maYC);
            std::cout << "\n-> Ket qua xet duyet:\n";
            inDuongKe();
            std::cout << yc->thongTinChiTiet() << "\n";
            inDuongKe();
        } catch (const std::exception& ex) {
            std::cout << "Loi nghiep vu: " << ex.what() << "\n";
        }
        return;
    }

    std::vector<YeuCauBoiThuong*> daXuLy = congTy.xetDuyetTatCaChoDuyet();
    std::cout << "\n-> Da xet duyet " << daXuLy.size() << " yeu cau:\n";
    for (std::size_t i = 0; i < daXuLy.size(); ++i) {
        inDuongKe();
        std::cout << daXuLy[i]->thongTinChiTiet() << "\n";
    }
    inDuongKe();
}

// Chuc nang 5: Tra cuu hop dong (va cap nhat trang thai hop dong)
void xuLyTraCuuHopDong(CongTyBaoHiem& congTy) {
    std::cout << "\n=== 5. TRA CUU HOP DONG ===\n";
    const std::vector<HopDongBaoHiem*>& dsHD = congTy.getDanhSachHopDong();
    if (dsHD.empty()) {
        std::cout << "Thong bao: Chua co hop dong nao trong he thong.\n";
        return;
    }

    std::cout << "Chon hinh thuc tra cuu:\n"
              << "  1. Tra cuu theo ma hop dong\n"
              << "  2. Tra cuu theo ma hoac ten khach hang\n"
              << "  3. Hien thi tat ca hop dong\n"
              << "  4. Cap nhat trang thai hop dong (Hieu luc / Het han / Da huy)\n"
              << "  0. Quay lai menu chinh\n";
    int chon = nhapSoNguyen("Lua chon (0-4): ", 0, 4);
    if (chon == 0) {
        return;
    }

    if (chon == 1) {
        std::string maHD = nhapChuoiKhongRong("Nhap ma hop dong can tim: ");
        HopDongBaoHiem* hd = congTy.timHopDongTheoMa(maHD);
        if (hd == NULL) {
            std::cout << "Thong bao: Khong tim thay hop dong co ma '" << maHD << "'.\n";
            return;
        }
        inChiTietHopDongKemYeuCau(congTy, hd);
        return;
    }

    if (chon == 2) {
        std::string tuKhoa = nhapChuoiKhongRong("Nhap ma KH hoac ten khach hang: ");
        std::vector<HopDongBaoHiem*> ketQua = congTy.traCuuHopDongTheoKhachHang(tuKhoa);
        if (ketQua.empty()) {
            std::cout << "Thong bao: Khong tim thay hop dong phu hop voi '" << tuKhoa << "'.\n";
            return;
        }
        std::cout << "Tim thay " << ketQua.size() << " hop dong:\n";
        for (std::size_t i = 0; i < ketQua.size(); ++i) {
            inChiTietHopDongKemYeuCau(congTy, ketQua[i]);
        }
        return;
    }

    if (chon == 3) {
        std::cout << "Tong so hop dong: " << dsHD.size() << "\n";
        for (std::size_t i = 0; i < dsHD.size(); ++i) {
            inChiTietHopDongKemYeuCau(congTy, dsHD[i]);
        }
        return;
    }

    // Cap nhat trang thai hop dong
    inDanhSachHopDongTomTat(dsHD);
    std::string maHD = nhapChuoiKhongRong("Nhap ma hop dong can cap nhat trang thai: ");
    std::cout << "Chon trang thai moi:\n"
              << "  1. Dang hieu luc\n"
              << "  2. Het han\n"
              << "  3. Da huy\n";
    int ttIdx = nhapSoNguyen("Lua chon (1-3): ", 1, 3);
    try {
        TrangThaiHopDong ttMoi = static_cast<TrangThaiHopDong>(ttIdx);
        congTy.capNhatTrangThaiHopDong(maHD, ttMoi);
        std::cout << "-> Da cap nhat trang thai hop dong " << maHD
                  << " thanh: " << tenTrangThaiHopDong(ttMoi) << "\n";
    } catch (const std::exception& ex) {
        std::cout << "Loi nghiep vu: " << ex.what() << "\n";
    }
}

// Chuc nang 6: Thong ke phi thu, tien chi
void xuLyThongKe(const CongTyBaoHiem& congTy) {
    std::cout << "\n=== 6. THONG KE PHI THU & TIEN CHI ===\n";
    ThongKeTaiChinh tk = congTy.thongKeTaiChinh();

    inDuongKe();
    std::cout << "Tong so hop dong         : " << tk.tongHopDong
              << " (Hieu luc: " << tk.hopDongHieuLuc
              << ", Het han/Huy: " << tk.hopDongHetHanHoacHuy << ")\n";
    std::cout << "Chi tiet theo loai bao hiem:\n";
    for (std::size_t i = 0; i < tk.theoLoai.size(); ++i) {
        const ThongKeLoaiHopDong& muc = tk.theoLoai[i];
        std::cout << "  - " << std::left << std::setw(26) << tenLoaiHopDong(muc.loai)
                  << ": " << std::right << std::setw(3) << muc.soLuong << " HD"
                  << " | Phi thu: " << dinhDangTien(muc.tongPhi) << "\n";
    }
    inDuongKe();
    std::cout << "Tong yeu cau boi thuong  : " << tk.tongYeuCau
              << " (Cho duyet: " << tk.yeuCauChoDuyet
              << ", Da duyet: " << tk.yeuCauDaDuyet
              << ", Tu choi: " << tk.yeuCauTuChoi << ")\n";
    std::cout << "Tong phi bao hiem thu    : " << dinhDangTien(tk.tongPhiThu) << "\n";
    std::cout << "Tong tien boi thuong chi : " << dinhDangTien(tk.tongTienChi) << "\n";
    std::cout << "Chenh lech (Thu - Chi)   : " << dinhDangTien(tk.chenhLechThuChi) << "\n";
    std::cout << std::fixed << std::setprecision(2)
              << "Ty le boi thuong (Chi/Thu): " << tk.tyLeBoiThuongPhanTram << "%\n";
    inDuongKe();
    std::cout << "Luu y: Day la mo phong hoc tap, khong phai tu van bao hiem.\n";
}

// ============================================================================
// PHAN 10: HAM MAIN - DIEU KHIEN MENU CHINH
// ============================================================================

int main() {
    CongTyBaoHiem congTy("Cong ty Bao hiem Mo phong A3");

    try {
        while (true) {
            hienThiMenuChinh(congTy);
            int luaChon = nhapSoNguyen("Nhap lua chon cua ban (0-6): ", 0, 6);

            switch (luaChon) {
                case 1:
                    xuLyLapHopDong(congTy);
                    break;
                case 2:
                    xuLyChonCongThucPhi(congTy);
                    break;
                case 3:
                    xuLyNopYeuCauBoiThuong(congTy);
                    break;
                case 4:
                    xuLyXetDuyet(congTy);
                    break;
                case 5:
                    xuLyTraCuuHopDong(congTy);
                    break;
                case 6:
                    xuLyThongKe(congTy);
                    break;
                case 0:
                    std::cout << "Cam on ban da su dung chuong trinh. Tam biet!\n";
                    return 0;
            }
        }
    } catch (const LoiKetThucNhap&) {
        std::cout << "\nKet thuc nhap lieu. Thoat chuong trinh an toan.\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Loi he thong khong mong muon: " << ex.what() << "\n";
        return 1;
    }
}
