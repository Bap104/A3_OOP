#include "CongTyBaoHiem.h"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

CongTyBaoHiem::CongTyBaoHiem(const std::string& tenCongTy)
    : tenCongTy_(tenCongTy),
      congThucMacDinh_(HopDongFactory::taoCongThucPhi(THEO_TUOI)),
      demKhachHang_(0),
      demHopDong_(0),
      demYeuCau_(0) {}

std::string CongTyBaoHiem::sinhMa(const std::string& tienTo, int& boDem) {
    ++boDem;
    std::ostringstream oss;
    oss << tienTo << std::setfill('0') << std::setw(3) << boDem;
    return oss.str();
}

KhachHang* CongTyBaoHiem::taoKhachHang(const std::string& hoTen,
                                       int tuoi,
                                       const std::string& ngheNghiep,
                                       int mucRuiRoNgheNghiep,
                                       const std::string& soDienThoai,
                                       bool tienSuBenh) {
    std::string maKH = sinhMa("KH", demKhachHang_);
    auto kh = std::make_unique<KhachHang>(
        maKH, hoTen, tuoi, ngheNghiep, mucRuiRoNgheNghiep, soDienThoai, tienSuBenh);
    KhachHang* ptr = kh.get();
    danhSachKhachHang_.push_back(std::move(kh));
    return ptr;
}

KhachHang* CongTyBaoHiem::timKhachHang(const std::string& maKH) const {
    for (const auto& kh : danhSachKhachHang_) {
        if (bangKhongPhanBietHoaThuong(kh->getMaKH(), maKH)) {
            return kh.get();
        }
    }
    return nullptr;
}

HopDongBaoHiem* CongTyBaoHiem::lapHopDong(ThongTinTaoHopDong info, const KhachHang* khachHang) {
    return lapHopDong(std::move(info), khachHang, congThucMacDinh_->loaiCongThuc());
}

HopDongBaoHiem* CongTyBaoHiem::lapHopDong(ThongTinTaoHopDong info,
                                          const KhachHang* khachHang,
                                          LoaiCongThucPhi loaiCongThuc) {
    if (khachHang == nullptr) {
        throw std::invalid_argument("Khach hang khong ton tai.");
    }
    if (info.maHopDong.empty()) {
        info.maHopDong = sinhMa("HD", demHopDong_);
    } else if (timHopDongTheoMa(info.maHopDong) != nullptr) {
        throw std::runtime_error("Ma hop dong '" + info.maHopDong + "' da ton tai.");
    }

    auto congThuc = HopDongFactory::taoCongThucPhi(loaiCongThuc);
    auto hopDong = HopDongFactory::taoHopDong(info, khachHang, std::move(congThuc));
    HopDongBaoHiem* ptr = hopDong.get();
    danhSachHopDong_.push_back(std::move(hopDong));
    return ptr;
}

HopDongBaoHiem* CongTyBaoHiem::timHopDongTheoMa(const std::string& maHD) const {
    for (const auto& hd : danhSachHopDong_) {
        if (bangKhongPhanBietHoaThuong(hd->getMaHopDong(), maHD)) {
            return hd.get();
        }
    }
    return nullptr;
}

std::vector<HopDongBaoHiem*> CongTyBaoHiem::traCuuHopDongTheoKhachHang(const std::string& tuKhoa) const {
    std::vector<HopDongBaoHiem*> ketQua;
    for (const auto& hd : danhSachHopDong_) {
        const KhachHang* kh = hd->getKhachHang();
        if (bangKhongPhanBietHoaThuong(kh->getMaKH(), tuKhoa) ||
            chuaKhongPhanBietHoaThuong(kh->getHoTen(), tuKhoa)) {
            ketQua.push_back(hd.get());
        }
    }
    return ketQua;
}

void CongTyBaoHiem::capNhatTrangThaiHopDong(const std::string& maHD, TrangThaiHopDong trangThaiMoi) {
    HopDongBaoHiem* hd = timHopDongTheoMa(maHD);
    if (hd == nullptr) {
        throw std::runtime_error("Khong tim thay hop dong co ma '" + maHD + "'.");
    }
    hd->chuyenTrangThai(trangThaiMoi);
}

void CongTyBaoHiem::doiCongThucMacDinh(LoaiCongThucPhi loai) {
    congThucMacDinh_ = HopDongFactory::taoCongThucPhi(loai);
}

double CongTyBaoHiem::doiCongThucChoHopDong(const std::string& maHD, LoaiCongThucPhi loai) {
    HopDongBaoHiem* hd = timHopDongTheoMa(maHD);
    if (hd == nullptr) {
        throw std::runtime_error("Khong tim thay hop dong co ma '" + maHD + "'.");
    }
    hd->setCongThucPhi(HopDongFactory::taoCongThucPhi(loai));
    return hd->tinhPhi();
}

YeuCauBoiThuong* CongTyBaoHiem::nopYeuCauBoiThuong(const std::string& maHD,
                                                    LoaiSuKien loaiSuKien,
                                                    const NgayThang& ngaySuKien,
                                                    double soTienYeuCau,
                                                    const std::string& moTa) {
    HopDongBaoHiem* hd = timHopDongTheoMa(maHD);
    if (hd == nullptr) {
        throw std::runtime_error("Khong tim thay hop dong co ma '" + maHD + "'.");
    }
    if (soTienYeuCau <= 0.0) {
        throw std::invalid_argument("So tien yeu cau boi thuong phai lon hon 0.");
    }
    if (!ngaySuKien.hopLe()) {
        throw std::invalid_argument("Ngay xay ra su kien khong hop le.");
    }

    std::string maYC = sinhMa("YC", demYeuCau_);
    auto yc = std::make_unique<YeuCauBoiThuong>(
        maYC, hd->getMaHopDong(), loaiSuKien, ngaySuKien, soTienYeuCau, moTa);
    YeuCauBoiThuong* ptr = yc.get();
    danhSachYeuCau_.push_back(std::move(yc));
    return ptr;
}

YeuCauBoiThuong* CongTyBaoHiem::xetDuyetYeuCau(const std::string& maYC) {
    YeuCauBoiThuong* yc = timYeuCauTheoMa(maYC);
    if (yc == nullptr) {
        throw std::runtime_error("Khong tim thay yeu cau boi thuong co ma '" + maYC + "'.");
    }
    if (yc->getTrangThai() != CHO_XET_DUYET) {
        throw std::runtime_error("Yeu cau '" + yc->getMaYeuCau() + "' da duoc xet duyet truoc do (" +
                                 tenTrangThaiYeuCau(yc->getTrangThai()) + ").");
    }

    HopDongBaoHiem* hd = timHopDongTheoMa(yc->getMaHopDong());
    if (hd == nullptr) {
        yc->tuChoi("Hop dong lien ket khong con ton tai trong he thong.");
        return yc;
    }

    // Goi da hinh kiemTraDieuKien() va mucBoiThuongToiDa() thay cho if/switch do kieu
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

std::vector<YeuCauBoiThuong*> CongTyBaoHiem::xetDuyetTatCaChoDuyet() {
    std::vector<YeuCauBoiThuong*> daXuLy;
    for (const auto& yc : danhSachYeuCau_) {
        if (yc->getTrangThai() == CHO_XET_DUYET) {
            xetDuyetYeuCau(yc->getMaYeuCau());
            daXuLy.push_back(yc.get());
        }
    }
    return daXuLy;
}

YeuCauBoiThuong* CongTyBaoHiem::timYeuCauTheoMa(const std::string& maYC) const {
    for (const auto& yc : danhSachYeuCau_) {
        if (bangKhongPhanBietHoaThuong(yc->getMaYeuCau(), maYC)) {
            return yc.get();
        }
    }
    return nullptr;
}

std::vector<YeuCauBoiThuong*> CongTyBaoHiem::timYeuCauTheoHopDong(const std::string& maHD) const {
    std::vector<YeuCauBoiThuong*> ketQua;
    for (const auto& yc : danhSachYeuCau_) {
        if (bangKhongPhanBietHoaThuong(yc->getMaHopDong(), maHD)) {
            ketQua.push_back(yc.get());
        }
    }
    return ketQua;
}

std::vector<YeuCauBoiThuong*> CongTyBaoHiem::getDanhSachYeuCauChoDuyet() const {
    std::vector<YeuCauBoiThuong*> ketQua;
    for (const auto& yc : danhSachYeuCau_) {
        if (yc->getTrangThai() == CHO_XET_DUYET) {
            ketQua.push_back(yc.get());
        }
    }
    return ketQua;
}

ThongKeTaiChinh CongTyBaoHiem::thongKeTaiChinh() const {
    ThongKeTaiChinh tk;
    tk.theoLoai.emplace_back(NHAN_THO);
    tk.theoLoai.emplace_back(SUC_KHOE);
    tk.theoLoai.emplace_back(SUC_KHOE_CAO_CAP);
    tk.theoLoai.emplace_back(XE_CO_GIOI);

    for (const auto& hd : danhSachHopDong_) {
        ++tk.tongHopDong;
        if (hd->getTrangThai() == DANG_HIEU_LUC) {
            ++tk.hopDongHieuLuc;
        } else {
            ++tk.hopDongHetHanHoacHuy;
        }

        if (hd->getTrangThai() != DA_HUY) {
            // Goi da hinh tinhPhi() khong can if/switch do kieu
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
            case CHO_XET_DUYET:
                ++tk.yeuCauChoDuyet;
                break;
            case DA_DUYET:
                ++tk.yeuCauDaDuyet;
                tk.tongTienChi += yc->getSoTienDuocDuyet();
                break;
            case TU_CHOI:
                ++tk.yeuCauTuChoi;
                break;
        }
    }

    tk.chenhLechThuChi = tk.tongPhiThu - tk.tongTienChi;
    tk.tyLeBoiThuongPhanTram =
        (tk.tongPhiThu > 0.0) ? (tk.tongTienChi / tk.tongPhiThu) * 100.0 : 0.0;

    return tk;
}
