#include "HopDongBaoHiem.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
bool suKienThuocDanhSach(LoaiSuKien sk, const std::vector<LoaiSuKien>& ds) {
    return std::find(ds.begin(), ds.end(), sk) != ds.end();
}

std::string noiDanhSachSuKien(const std::vector<LoaiSuKien>& ds) {
    std::ostringstream oss;
    for (std::size_t i = 0; i < ds.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << tenLoaiSuKien(ds[i]);
    }
    return oss.str();
}

std::string toLowerCopy(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}
} // namespace

// ==================== HopDongBaoHiem ====================

HopDongBaoHiem::HopDongBaoHiem(std::string maHopDong,
                               std::shared_ptr<KhachHang> khachHang,
                               std::shared_ptr<CongThucPhi> congThucPhi,
                               double phiCoBan,
                               double soTienBaoHiem,
                               NgayThang ngayBatDau,
                               int thoiHanThang,
                               TrangThaiHopDong trangThai)
    : maHopDong_(std::move(maHopDong)),
      khachHang_(std::move(khachHang)),
      congThucPhi_(std::move(congThucPhi)),
      phiCoBan_(phiCoBan),
      soTienBaoHiem_(soTienBaoHiem),
      ngayBatDau_(ngayBatDau),
      thoiHanThang_(thoiHanThang),
      trangThai_(trangThai) {
    if (maHopDong_.empty()) {
        throw std::invalid_argument("Ma hop dong khong duoc rong.");
    }
    if (!khachHang_) {
        throw std::invalid_argument("Hop dong phai gan voi khach hang hop le.");
    }
    if (!congThucPhi_) {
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

ThongTinTinhPhi HopDongBaoHiem::taoThongTinTinhPhi(double heSoLoaiHopDong) const {
    ThongTinTinhPhi tt;
    tt.phiCoBan = phiCoBan_;
    tt.tuoiKhachHang = khachHang_->getTuoi();
    tt.mucRuiRoNgheNghiep = khachHang_->getMucRuiRoNgheNghiep();
    tt.thoiHanThang = thoiHanThang_;
    tt.heSoLoaiHopDong = heSoLoaiHopDong;
    return tt;
}

const std::string& HopDongBaoHiem::getMaHopDong() const { return maHopDong_; }
std::shared_ptr<KhachHang> HopDongBaoHiem::getKhachHang() const { return khachHang_; }
std::shared_ptr<CongThucPhi> HopDongBaoHiem::getCongThucPhi() const { return congThucPhi_; }
double HopDongBaoHiem::getPhiCoBan() const { return phiCoBan_; }
double HopDongBaoHiem::getSoTienBaoHiem() const { return soTienBaoHiem_; }
const NgayThang& HopDongBaoHiem::getNgayBatDau() const { return ngayBatDau_; }
NgayThang HopDongBaoHiem::getNgayKetThuc() const { return ngayBatDau_.congThang(thoiHanThang_); }
int HopDongBaoHiem::getThoiHanThang() const { return thoiHanThang_; }
TrangThaiHopDong HopDongBaoHiem::getTrangThai() const { return trangThai_; }

void HopDongBaoHiem::setCongThucPhi(std::shared_ptr<CongThucPhi> congThuc) {
    if (!congThuc) {
        throw std::invalid_argument("Cong thuc tinh phi khong duoc rong.");
    }
    congThucPhi_ = std::move(congThuc);
}

void HopDongBaoHiem::setTrangThai(TrangThaiHopDong trangThai) {
    trangThai_ = trangThai;
}

bool HopDongBaoHiem::kiemTraDieuKien(LoaiSuKien /*loaiSuKien*/,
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

std::string HopDongBaoHiem::thongTinChiTiet() const {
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

// ==================== BaoHiemNhanTho ====================

BaoHiemNhanTho::BaoHiemNhanTho(std::string maHopDong,
                               std::shared_ptr<KhachHang> khachHang,
                               std::shared_ptr<CongThucPhi> congThucPhi,
                               double phiCoBan,
                               double soTienBaoHiem,
                               NgayThang ngayBatDau,
                               int thoiHanThang,
                               std::string nguoiThuHuong)
    : HopDongBaoHiem(std::move(maHopDong),
                     std::move(khachHang),
                     std::move(congThucPhi),
                     phiCoBan,
                     soTienBaoHiem,
                     ngayBatDau,
                     thoiHanThang),
      nguoiThuHuong_(std::move(nguoiThuHuong)) {
    if (nguoiThuHuong_.empty()) {
        throw std::invalid_argument("Nguoi thu huong khong duoc rong.");
    }
}

const std::string& BaoHiemNhanTho::getNguoiThuHuong() const {
    return nguoiThuHuong_;
}

double BaoHiemNhanTho::tinhPhi() const {
    // He so dac thu bao hiem nhan tho = 1.20
    return congThucPhi_->tinhPhi(taoThongTinTinhPhi(1.20));
}

double BaoHiemNhanTho::mucBoiThuongToiDa() const {
    return soTienBaoHiem_;
}

bool BaoHiemNhanTho::kiemTraDieuKien(LoaiSuKien loaiSuKien,
                                     const NgayThang& ngaySuKien,
                                     std::string& lyDoTuChoi) const {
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

LoaiHopDong BaoHiemNhanTho::loaiHopDong() const {
    return LoaiHopDong::NHAN_THO;
}

std::vector<LoaiSuKien> BaoHiemNhanTho::suKienDuocBaoHiem() const {
    return {LoaiSuKien::TU_VONG, LoaiSuKien::THUONG_TAT_VINH_VIEN};
}

std::string BaoHiemNhanTho::thongTinChiTiet() const {
    std::ostringstream oss;
    oss << HopDongBaoHiem::thongTinChiTiet() << "\n"
        << "Nguoi thu huong: " << nguoiThuHuong_;
    return oss.str();
}

// ==================== BaoHiemSucKhoe ====================

BaoHiemSucKhoe::BaoHiemSucKhoe(std::string maHopDong,
                               std::shared_ptr<KhachHang> khachHang,
                               std::shared_ptr<CongThucPhi> congThucPhi,
                               double phiCoBan,
                               double soTienBaoHiem,
                               NgayThang ngayBatDau,
                               int thoiHanThang,
                               std::string nguoiThuHuong,
                               double tyLeChiTra)
    : BaoHiemNhanTho(std::move(maHopDong),
                     std::move(khachHang),
                     std::move(congThucPhi),
                     phiCoBan,
                     soTienBaoHiem,
                     ngayBatDau,
                     thoiHanThang,
                     std::move(nguoiThuHuong)),
      tyLeChiTra_(tyLeChiTra) {
    if (tyLeChiTra_ <= 0.0 || tyLeChiTra_ > 1.0) {
        throw std::invalid_argument("Ty le chi tra phai trong khoang (0, 1].");
    }
}

double BaoHiemSucKhoe::getTyLeChiTra() const {
    return tyLeChiTra_;
}

double BaoHiemSucKhoe::tinhPhi() const {
    // He so dac thu bao hiem suc khoe = 1.35; phu phi 15% neu co tien su benh
    double phi = congThucPhi_->tinhPhi(taoThongTinTinhPhi(1.35));
    if (khachHang_->coTienSuBenh()) {
        phi *= 1.15;
    }
    return phi;
}

double BaoHiemSucKhoe::mucBoiThuongToiDa() const {
    return soTienBaoHiem_ * tyLeChiTra_;
}

bool BaoHiemSucKhoe::kiemTraDieuKien(LoaiSuKien loaiSuKien,
                                     const NgayThang& ngaySuKien,
                                     std::string& lyDoTuChoi) const {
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

LoaiHopDong BaoHiemSucKhoe::loaiHopDong() const {
    return LoaiHopDong::SUC_KHOE;
}

std::vector<LoaiSuKien> BaoHiemSucKhoe::suKienDuocBaoHiem() const {
    std::vector<LoaiSuKien> ds = BaoHiemNhanTho::suKienDuocBaoHiem();
    ds.push_back(LoaiSuKien::NAM_VIEN);
    ds.push_back(LoaiSuKien::PHAU_THUAT);
    return ds;
}

std::string BaoHiemSucKhoe::thongTinChiTiet() const {
    std::ostringstream oss;
    oss << BaoHiemNhanTho::thongTinChiTiet() << "\n"
        << "Ty le chi tra  : " << static_cast<int>(tyLeChiTra_ * 100) << "%";
    return oss.str();
}

// ==================== BaoHiemSucKhoeCaoCap ====================

BaoHiemSucKhoeCaoCap::BaoHiemSucKhoeCaoCap(std::string maHopDong,
                                           std::shared_ptr<KhachHang> khachHang,
                                           std::shared_ptr<CongThucPhi> congThucPhi,
                                           double phiCoBan,
                                           double soTienBaoHiem,
                                           NgayThang ngayBatDau,
                                           int thoiHanThang,
                                           std::string nguoiThuHuong,
                                           bool baoLanhQuocTe,
                                           double hanMucBoSungNgoaiTru)
    : BaoHiemSucKhoe(std::move(maHopDong),
                     std::move(khachHang),
                     std::move(congThucPhi),
                     phiCoBan,
                     soTienBaoHiem,
                     ngayBatDau,
                     thoiHanThang,
                     std::move(nguoiThuHuong),
                     1.0),
      baoLanhQuocTe_(baoLanhQuocTe),
      hanMucBoSungNgoaiTru_(hanMucBoSungNgoaiTru) {
    if (hanMucBoSungNgoaiTru_ < 0.0) {
        throw std::invalid_argument("Han muc bo sung ngoai tru khong duoc am.");
    }
}

bool BaoHiemSucKhoeCaoCap::coBaoLanhQuocTe() const {
    return baoLanhQuocTe_;
}

double BaoHiemSucKhoeCaoCap::getHanMucBoSungNgoaiTru() const {
    return hanMucBoSungNgoaiTru_;
}

double BaoHiemSucKhoeCaoCap::tinhPhi() const {
    // He so dac thu goi cao cap = 1.90 (co bao lanh quoc te) hoac 1.70; phu phi tien su benh 10%
    double heSo = baoLanhQuocTe_ ? 1.90 : 1.70;
    double phi = congThucPhi_->tinhPhi(taoThongTinTinhPhi(heSo));
    if (khachHang_->coTienSuBenh()) {
        phi *= 1.10;
    }
    return phi;
}

double BaoHiemSucKhoeCaoCap::mucBoiThuongToiDa() const {
    return BaoHiemSucKhoe::mucBoiThuongToiDa() + hanMucBoSungNgoaiTru_;
}

bool BaoHiemSucKhoeCaoCap::kiemTraDieuKien(LoaiSuKien loaiSuKien,
                                           const NgayThang& ngaySuKien,
                                           std::string& lyDoTuChoi) const {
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

LoaiHopDong BaoHiemSucKhoeCaoCap::loaiHopDong() const {
    return LoaiHopDong::SUC_KHOE_CAO_CAP;
}

std::vector<LoaiSuKien> BaoHiemSucKhoeCaoCap::suKienDuocBaoHiem() const {
    std::vector<LoaiSuKien> ds = BaoHiemSucKhoe::suKienDuocBaoHiem();
    ds.push_back(LoaiSuKien::DIEU_TRI_NGOAI_TRU);
    return ds;
}

std::string BaoHiemSucKhoeCaoCap::thongTinChiTiet() const {
    std::ostringstream oss;
    oss << BaoHiemSucKhoe::thongTinChiTiet() << "\n"
        << "Bao lanh QT    : " << (baoLanhQuocTe_ ? "Co" : "Khong") << "\n"
        << "Bo sung ngoai tru: " << dinhDangTien(hanMucBoSungNgoaiTru_);
    return oss.str();
}

// ==================== BaoHiemXeCoGioi ====================

BaoHiemXeCoGioi::BaoHiemXeCoGioi(std::string maHopDong,
                                 std::shared_ptr<KhachHang> khachHang,
                                 std::shared_ptr<CongThucPhi> congThucPhi,
                                 double phiCoBan,
                                 double soTienBaoHiem,
                                 NgayThang ngayBatDau,
                                 int thoiHanThang,
                                 std::string bienSoXe,
                                 std::string loaiXe,
                                 double giaTriXe,
                                 double mucKhauTru)
    : HopDongBaoHiem(std::move(maHopDong),
                     std::move(khachHang),
                     std::move(congThucPhi),
                     phiCoBan,
                     soTienBaoHiem,
                     ngayBatDau,
                     thoiHanThang),
      bienSoXe_(std::move(bienSoXe)),
      loaiXe_(std::move(loaiXe)),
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

double BaoHiemXeCoGioi::heSoLoaiXe() const {
    std::string lower = toLowerCopy(loaiXe_);
    if (lower.find("may") != std::string::npos) return 0.80;
    if (lower.find("tai") != std::string::npos) return 1.50;
    if (lower.find("o to") != std::string::npos || lower.find("oto") != std::string::npos) return 1.20;
    return 1.10;
}

const std::string& BaoHiemXeCoGioi::getBienSoXe() const { return bienSoXe_; }
const std::string& BaoHiemXeCoGioi::getLoaiXe() const { return loaiXe_; }
double BaoHiemXeCoGioi::getGiaTriXe() const { return giaTriXe_; }
double BaoHiemXeCoGioi::getMucKhauTru() const { return mucKhauTru_; }

double BaoHiemXeCoGioi::tinhPhi() const {
    // He so xe co gioi = 1.15 * heSoLoaiXe
    return congThucPhi_->tinhPhi(taoThongTinTinhPhi(1.15 * heSoLoaiXe()));
}

double BaoHiemXeCoGioi::mucBoiThuongToiDa() const {
    double gioiHan = std::min(soTienBaoHiem_, giaTriXe_) - mucKhauTru_;
    return std::max(0.0, gioiHan);
}

bool BaoHiemXeCoGioi::kiemTraDieuKien(LoaiSuKien loaiSuKien,
                                      const NgayThang& ngaySuKien,
                                      std::string& lyDoTuChoi) const {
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

LoaiHopDong BaoHiemXeCoGioi::loaiHopDong() const {
    return LoaiHopDong::XE_CO_GIOI;
}

std::vector<LoaiSuKien> BaoHiemXeCoGioi::suKienDuocBaoHiem() const {
    return {
        LoaiSuKien::TAI_NAN_GIAO_THONG,
        LoaiSuKien::MAT_CAP_XE,
        LoaiSuKien::THIEN_TAI_XE
    };
}

std::string BaoHiemXeCoGioi::thongTinChiTiet() const {
    std::ostringstream oss;
    oss << HopDongBaoHiem::thongTinChiTiet() << "\n"
        << "Bien so xe     : " << bienSoXe_ << "\n"
        << "Loai xe        : " << loaiXe_ << "\n"
        << "Gia tri xe     : " << dinhDangTien(giaTriXe_) << "\n"
        << "Muc khau tru   : " << dinhDangTien(mucKhauTru_);
    return oss.str();
}
