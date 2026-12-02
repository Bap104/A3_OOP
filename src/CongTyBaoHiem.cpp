#include "CongTyBaoHiem.h"
#include "InputUtils.h"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
bool bangKhongPhanBietHoaThuong(const std::string& a, const std::string& b) {
    return InputUtils::toLowerAscii(InputUtils::trim(a)) ==
           InputUtils::toLowerAscii(InputUtils::trim(b));
}

bool chuaKhongPhanBietHoaThuong(const std::string& chuoi, const std::string& tuKhoa) {
    std::string c = InputUtils::toLowerAscii(chuoi);
    std::string k = InputUtils::toLowerAscii(InputUtils::trim(tuKhoa));
    if (k.empty()) {
        return false;
    }
    return c.find(k) != std::string::npos;
}
} // namespace

CongTyBaoHiem::CongTyBaoHiem(std::string tenCongTy)
    : tenCongTy_(std::move(tenCongTy)),
      congThucMacDinh_(HopDongFactory::taoCongThucPhi(LoaiCongThucPhi::THEO_TUOI)) {}

std::string CongTyBaoHiem::sinhMa(const std::string& tienTo, int& boDem) {
    ++boDem;
    std::ostringstream oss;
    oss << tienTo << std::setfill('0') << std::setw(3) << boDem;
    return oss.str();
}

const std::string& CongTyBaoHiem::getTenCongTy() const {
    return tenCongTy_;
}

std::shared_ptr<KhachHang> CongTyBaoHiem::taoKhachHang(const std::string& hoTen,
                                                       int tuoi,
                                                       const std::string& ngheNghiep,
                                                       int mucRuiRoNgheNghiep,
                                                       const std::string& soDienThoai,
                                                       bool tienSuBenh) {
    std::string maKH = sinhMa("KH", demKhachHang_);
    auto kh = std::make_shared<KhachHang>(
        maKH, hoTen, tuoi, ngheNghiep, mucRuiRoNgheNghiep, soDienThoai, tienSuBenh);
    danhSachKhachHang_.push_back(kh);
    return kh;
}

std::shared_ptr<KhachHang> CongTyBaoHiem::timKhachHang(const std::string& maKH) const {
    for (const auto& kh : danhSachKhachHang_) {
        if (bangKhongPhanBietHoaThuong(kh->getMaKH(), maKH)) {
            return kh;
        }
    }
    return nullptr;
}

const std::vector<std::shared_ptr<KhachHang>>& CongTyBaoHiem::getDanhSachKhachHang() const {
    return danhSachKhachHang_;
}

std::shared_ptr<HopDongBaoHiem> CongTyBaoHiem::lapHopDong(
    ThongTinTaoHopDong info,
    const std::shared_ptr<KhachHang>& khachHang) {
    return lapHopDong(std::move(info), khachHang, congThucMacDinh_->loaiCongThuc());
}

std::shared_ptr<HopDongBaoHiem> CongTyBaoHiem::lapHopDong(
    ThongTinTaoHopDong info,
    const std::shared_ptr<KhachHang>& khachHang,
    LoaiCongThucPhi loaiCongThuc) {
    if (!khachHang) {
        throw std::invalid_argument("Khach hang khong ton tai.");
    }
    if (info.maHopDong.empty()) {
        info.maHopDong = sinhMa("HD", demHopDong_);
    } else if (timHopDongTheoMa(info.maHopDong) != nullptr) {
        throw std::runtime_error("Ma hop dong '" + info.maHopDong + "' da ton tai.");
    }
    auto congThuc = HopDongFactory::taoCongThucPhi(loaiCongThuc);
    auto hopDong = HopDongFactory::taoHopDong(info, khachHang, congThuc);
    danhSachHopDong_.push_back(hopDong);
    return hopDong;
}

std::shared_ptr<HopDongBaoHiem> CongTyBaoHiem::timHopDongTheoMa(const std::string& maHD) const {
    for (const auto& hd : danhSachHopDong_) {
        if (bangKhongPhanBietHoaThuong(hd->getMaHopDong(), maHD)) {
            return hd;
        }
    }
    return nullptr;
}

std::vector<std::shared_ptr<HopDongBaoHiem>> CongTyBaoHiem::traCuuHopDongTheoKhachHang(
    const std::string& tuKhoa) const {
    std::vector<std::shared_ptr<HopDongBaoHiem>> ketQua;
    for (const auto& hd : danhSachHopDong_) {
        const auto& kh = hd->getKhachHang();
        if (bangKhongPhanBietHoaThuong(kh->getMaKH(), tuKhoa) ||
            chuaKhongPhanBietHoaThuong(kh->getHoTen(), tuKhoa)) {
            ketQua.push_back(hd);
        }
    }
    return ketQua;
}

const std::vector<std::shared_ptr<HopDongBaoHiem>>& CongTyBaoHiem::getDanhSachHopDong() const {
    return danhSachHopDong_;
}

void CongTyBaoHiem::capNhatTrangThaiHopDong(const std::string& maHD, TrangThaiHopDong trangThai) {
    auto hd = timHopDongTheoMa(maHD);
    if (!hd) {
        throw std::runtime_error("Khong tim thay hop dong co ma '" + maHD + "'.");
    }
    hd->setTrangThai(trangThai);
}

std::shared_ptr<CongThucPhi> CongTyBaoHiem::getCongThucMacDinh() const {
    return congThucMacDinh_;
}

void CongTyBaoHiem::doiCongThucMacDinh(LoaiCongThucPhi loai) {
    congThucMacDinh_ = HopDongFactory::taoCongThucPhi(loai);
}

double CongTyBaoHiem::doiCongThucChoHopDong(const std::string& maHD, LoaiCongThucPhi loai) {
    auto hd = timHopDongTheoMa(maHD);
    if (!hd) {
        throw std::runtime_error("Khong tim thay hop dong co ma '" + maHD + "'.");
    }
    if (hd->getTrangThai() == TrangThaiHopDong::DA_HUY) {
        throw std::runtime_error("Khong the doi cong thuc phi cho hop dong da huy.");
    }
    hd->setCongThucPhi(HopDongFactory::taoCongThucPhi(loai));
    return hd->tinhPhi();
}

std::shared_ptr<YeuCauBoiThuong> CongTyBaoHiem::nopYeuCauBoiThuong(
    const std::string& maHD,
    LoaiSuKien loaiSuKien,
    const NgayThang& ngaySuKien,
    double soTienYeuCau,
    const std::string& moTa) {
    auto hd = timHopDongTheoMa(maHD);
    if (!hd) {
        throw std::runtime_error("Khong tim thay hop dong co ma '" + maHD + "'.");
    }
    if (soTienYeuCau <= 0.0) {
        throw std::invalid_argument("So tien yeu cau boi thuong phai lon hon 0.");
    }
    if (!ngaySuKien.hopLe()) {
        throw std::invalid_argument("Ngay xay ra su kien khong hop le.");
    }
    std::string maYC = sinhMa("YC", demYeuCau_);
    auto yc = std::make_shared<YeuCauBoiThuong>(
        maYC, hd->getMaHopDong(), loaiSuKien, ngaySuKien, soTienYeuCau, moTa);
    danhSachYeuCau_.push_back(yc);
    return yc;
}

std::shared_ptr<YeuCauBoiThuong> CongTyBaoHiem::xetDuyetYeuCau(const std::string& maYC) {
    auto yc = timYeuCauTheoMa(maYC);
    if (!yc) {
        throw std::runtime_error("Khong tim thay yeu cau boi thuong co ma '" + maYC + "'.");
    }
    if (yc->getTrangThai() != TrangThaiYeuCau::CHO_XET_DUYET) {
        throw std::runtime_error("Yeu cau '" + yc->getMaYeuCau() + "' da duoc xet duyet truoc do (" +
                                 tenTrangThaiYeuCau(yc->getTrangThai()) + ").");
    }

    auto hd = timHopDongTheoMa(yc->getMaHopDong());
    if (!hd) {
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

std::vector<std::shared_ptr<YeuCauBoiThuong>> CongTyBaoHiem::xetDuyetTatCaChoDuyet() {
    std::vector<std::shared_ptr<YeuCauBoiThuong>> daXuLy;
    for (const auto& yc : danhSachYeuCau_) {
        if (yc->getTrangThai() == TrangThaiYeuCau::CHO_XET_DUYET) {
            xetDuyetYeuCau(yc->getMaYeuCau());
            daXuLy.push_back(yc);
        }
    }
    return daXuLy;
}

std::shared_ptr<YeuCauBoiThuong> CongTyBaoHiem::timYeuCauTheoMa(const std::string& maYC) const {
    for (const auto& yc : danhSachYeuCau_) {
        if (bangKhongPhanBietHoaThuong(yc->getMaYeuCau(), maYC)) {
            return yc;
        }
    }
    return nullptr;
}

std::vector<std::shared_ptr<YeuCauBoiThuong>> CongTyBaoHiem::timYeuCauTheoHopDong(
    const std::string& maHD) const {
    std::vector<std::shared_ptr<YeuCauBoiThuong>> ketQua;
    for (const auto& yc : danhSachYeuCau_) {
        if (bangKhongPhanBietHoaThuong(yc->getMaHopDong(), maHD)) {
            ketQua.push_back(yc);
        }
    }
    return ketQua;
}

std::vector<std::shared_ptr<YeuCauBoiThuong>> CongTyBaoHiem::getDanhSachYeuCauChoDuyet() const {
    std::vector<std::shared_ptr<YeuCauBoiThuong>> ketQua;
    for (const auto& yc : danhSachYeuCau_) {
        if (yc->getTrangThai() == TrangThaiYeuCau::CHO_XET_DUYET) {
            ketQua.push_back(yc);
        }
    }
    return ketQua;
}

const std::vector<std::shared_ptr<YeuCauBoiThuong>>& CongTyBaoHiem::getDanhSachYeuCau() const {
    return danhSachYeuCau_;
}

ThongKeTaiChinh CongTyBaoHiem::thongKeTaiChinh() const {
    ThongKeTaiChinh tk;
    tk.theoLoai = {
        {LoaiHopDong::NHAN_THO, 0, 0.0},
        {LoaiHopDong::SUC_KHOE, 0, 0.0},
        {LoaiHopDong::SUC_KHOE_CAO_CAP, 0, 0.0},
        {LoaiHopDong::XE_CO_GIOI, 0, 0.0}
    };

    for (const auto& hd : danhSachHopDong_) {
        ++tk.tongHopDong;
        if (hd->getTrangThai() == TrangThaiHopDong::DANG_HIEU_LUC) {
            ++tk.hopDongHieuLuc;
        } else {
            ++tk.hopDongHetHanHoacHuy;
        }

        if (hd->getTrangThai() != TrangThaiHopDong::DA_HUY) {
            double phi = hd->tinhPhi();
            tk.tongPhiThu += phi;
            for (auto& muc : tk.theoLoai) {
                if (muc.loai == hd->loaiHopDong()) {
                    ++muc.soLuong;
                    muc.tongPhi += phi;
                    break;
                }
            }
        }
    }

    for (const auto& yc : danhSachYeuCau_) {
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
