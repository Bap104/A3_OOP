#include "LichSuBoiThuong.h"

#include <sstream>
#include <stdexcept>
#include <utility>

std::string BanGhiLichSuBoiThuong::tomTat() const {
    std::ostringstream oss;
    oss << "#" << soThuTu
        << " [" << ngayGhiNhan.toString() << "] "
        << LichSuBoiThuong::tenLoaiHanhDong(loaiHanhDong)
        << " | YC: " << (maYeuCau.empty() ? "(Chua cap ma)" : maYeuCau)
        << " | HD: " << maHopDong
        << " | TT: " << tenTrangThaiYeuCau(trangThaiSauXuLy)
        << " | YC tien: " << dinhDangTien(soTienYeuCau)
        << " | Duyet: " << dinhDangTien(soTienDuocDuyet)
        << " | Nguoi XL: " << nguoiThucHien;
    if (!ghiChu.empty()) {
        oss << " | " << ghiChu;
    }
    return oss.str();
}

LichSuBoiThuong::LichSuBoiThuong() : boDemSoThuTu_(0) {}

std::string LichSuBoiThuong::tenLoaiHanhDong(LoaiHanhDongLichSu loai) {
    switch (loai) {
        case TIEP_NHAN_YEU_CAU: return "Tiep nhan yeu cau";
        case KIEM_TRA_KHONG_HOP_LE: return "Kiem tra khong hop le";
        case XET_DUYET_CHAP_THUAN: return "Xet duyet chap thuan toan bo";
        case XET_DUYET_MOT_PHAN: return "Xet duyet chap thuan mot phan";
        case XET_DUYET_TU_CHOI: return "Xet duyet tu choi";
        case DUYET_THU_CONG: return "Duyet thu cong";
        case TU_CHOI_THU_CONG: return "Tu choi thu cong";
        case CAP_NHAT_GHI_CHU: return "Cap nhat ghi chu";
    }
    return "Khong xac dinh";
}

BanGhiLichSuBoiThuong& LichSuBoiThuong::themBanGhi(BanGhiLichSuBoiThuong banGhi) {
    if (!banGhi.ngayGhiNhan.hopLe()) {
        throw std::invalid_argument("Ngay ghi nhan lich su boi thuong khong hop le.");
    }
    if (xoaKhoangTrang(banGhi.maHopDong).empty()) {
        throw std::invalid_argument("Ma hop dong trong ban ghi lich su khong duoc rong.");
    }
    banGhi.soThuTu = ++boDemSoThuTu_;
    banGhi.soTienYeuCau = lamTronTien(banGhi.soTienYeuCau);
    banGhi.soTienDuocDuyet = lamTronTien(banGhi.soTienDuocDuyet);
    if (xoaKhoangTrang(banGhi.nguoiThucHien).empty()) {
        banGhi.nguoiThucHien = "He thong";
    }
    danhSachBanGhi_.push_back(std::move(banGhi));
    return danhSachBanGhi_.back();
}

const BanGhiLichSuBoiThuong& LichSuBoiThuong::ghiNhanTiepNhan(
    const YeuCauBoiThuong& yc,
    const NgayThang& ngayGhiNhan,
    const std::string& nguoiThucHien) {
    BanGhiLichSuBoiThuong bg;
    bg.maYeuCau = yc.getMaYeuCau();
    bg.maHopDong = yc.getMaHopDong();
    bg.loaiSuKien = yc.getLoaiSuKien();
    bg.loaiHanhDong = TIEP_NHAN_YEU_CAU;
    bg.ngayGhiNhan = ngayGhiNhan;
    bg.trangThaiSauXuLy = CHO_XET_DUYET;
    bg.soTienYeuCau = yc.getSoTienYeuCau();
    bg.soTienDuocDuyet = 0.0;
    bg.nguoiThucHien = nguoiThucHien;
    bg.ghiChu = yc.getMoTaSuKien().empty() ? "Tiep nhan yeu cau boi thuong." : yc.getMoTaSuKien();
    return themBanGhi(std::move(bg));
}

const BanGhiLichSuBoiThuong& LichSuBoiThuong::ghiNhanKetQuaXetDuyet(
    const KetQuaXetDuyet& kq,
    LoaiSuKien loaiSuKien,
    const NgayThang& ngayGhiNhan,
    bool laThuCong,
    const std::string& nguoiThucHien) {
    BanGhiLichSuBoiThuong bg;
    bg.maYeuCau = kq.maYeuCau;
    bg.maHopDong = kq.maHopDong;
    bg.loaiSuKien = loaiSuKien;
    bg.ngayGhiNhan = ngayGhiNhan;
    bg.soTienYeuCau = kq.soTienYeuCau;
    bg.soTienDuocDuyet = kq.soTienDuocDuyet;
    bg.nguoiThucHien = nguoiThucHien;
    bg.ghiChu = kq.ghiChu;

    if (kq.hanhDong == TU_CHOI_YEU_CAU) {
        bg.loaiHanhDong = laThuCong ? TU_CHOI_THU_CONG : XET_DUYET_TU_CHOI;
        bg.trangThaiSauXuLy = TU_CHOI;
    } else if (kq.hanhDong == CHAP_THUAN_MOT_PHAN) {
        bg.loaiHanhDong = laThuCong ? DUYET_THU_CONG : XET_DUYET_MOT_PHAN;
        bg.trangThaiSauXuLy = DA_DUYET;
    } else if (kq.hanhDong == CHAP_THUAN_TOAN_BO) {
        bg.loaiHanhDong = laThuCong ? DUYET_THU_CONG : XET_DUYET_CHAP_THUAN;
        bg.trangThaiSauXuLy = DA_DUYET;
    } else {
        bg.loaiHanhDong = CAP_NHAT_GHI_CHU;
        bg.trangThaiSauXuLy = CHO_XET_DUYET;
    }
    return themBanGhi(std::move(bg));
}

const BanGhiLichSuBoiThuong& LichSuBoiThuong::ghiNhanLoiKiemTra(
    const std::string& maHopDong,
    LoaiSuKien loaiSuKien,
    const NgayThang& ngayGhiNhan,
    double soTienYeuCau,
    const std::string& lyDoLoi,
    const std::string& nguoiThucHien) {
    BanGhiLichSuBoiThuong bg;
    bg.maHopDong = maHopDong;
    bg.loaiSuKien = loaiSuKien;
    bg.loaiHanhDong = KIEM_TRA_KHONG_HOP_LE;
    bg.ngayGhiNhan = ngayGhiNhan;
    bg.trangThaiSauXuLy = TU_CHOI;
    bg.soTienYeuCau = soTienYeuCau;
    bg.soTienDuocDuyet = 0.0;
    bg.nguoiThucHien = nguoiThucHien;
    bg.ghiChu = lyDoLoi;
    return themBanGhi(std::move(bg));
}

const BanGhiLichSuBoiThuong& LichSuBoiThuong::ghiNhanTuyChinh(BanGhiLichSuBoiThuong banGhi) {
    return themBanGhi(std::move(banGhi));
}

int LichSuBoiThuong::dongBoTuCongTy(const CongTyBaoHiem& congTy,
                                    const NgayThang& ngayGhiNhan,
                                    const std::string& nguoiThucHien) {
    int soBanGhiMoi = 0;
    for (const auto& yc : congTy.getDanhSachYeuCau()) {
        if (!yc) {
            continue;
        }
        const BanGhiLichSuBoiThuong* moiNhat = timMoiNhatCuaYeuCau(yc->getMaYeuCau());
        if (moiNhat != nullptr && moiNhat->trangThaiSauXuLy == yc->getTrangThai()) {
            continue;
        }

        BanGhiLichSuBoiThuong bg;
        bg.maYeuCau = yc->getMaYeuCau();
        bg.maHopDong = yc->getMaHopDong();
        bg.loaiSuKien = yc->getLoaiSuKien();
        bg.ngayGhiNhan = ngayGhiNhan;
        bg.trangThaiSauXuLy = yc->getTrangThai();
        bg.soTienYeuCau = yc->getSoTienYeuCau();
        bg.soTienDuocDuyet = yc->getSoTienDuocDuyet();
        bg.nguoiThucHien = nguoiThucHien;

        if (yc->getTrangThai() == CHO_XET_DUYET) {
            bg.loaiHanhDong = TIEP_NHAN_YEU_CAU;
            bg.ghiChu = yc->getMoTaSuKien().empty() ? "Dong bo yeu cau cho xet duyet." : yc->getMoTaSuKien();
        } else if (yc->getTrangThai() == DA_DUYET) {
            bool motPhan = lamTronTien(yc->getSoTienDuocDuyet()) <
                           lamTronTien(yc->getSoTienYeuCau());
            bg.loaiHanhDong = motPhan ? XET_DUYET_MOT_PHAN : XET_DUYET_CHAP_THUAN;
            bg.ghiChu = yc->getLyDoKetQua();
        } else {
            bg.loaiHanhDong = XET_DUYET_TU_CHOI;
            bg.ghiChu = yc->getLyDoKetQua();
        }

        themBanGhi(std::move(bg));
        ++soBanGhiMoi;
    }
    return soBanGhiMoi;
}

std::vector<BanGhiLichSuBoiThuong> LichSuBoiThuong::timTheoMaYeuCau(
    const std::string& maYC) const {
    std::vector<BanGhiLichSuBoiThuong> kq;
    for (const auto& bg : danhSachBanGhi_) {
        if (!bg.maYeuCau.empty() && bangKhongPhanBietHoaThuong(bg.maYeuCau, maYC)) {
            kq.push_back(bg);
        }
    }
    return kq;
}

std::vector<BanGhiLichSuBoiThuong> LichSuBoiThuong::timTheoMaHopDong(
    const std::string& maHD) const {
    std::vector<BanGhiLichSuBoiThuong> kq;
    for (const auto& bg : danhSachBanGhi_) {
        if (bangKhongPhanBietHoaThuong(bg.maHopDong, maHD)) {
            kq.push_back(bg);
        }
    }
    return kq;
}

std::vector<BanGhiLichSuBoiThuong> LichSuBoiThuong::timTheoLoaiHanhDong(
    LoaiHanhDongLichSu loai) const {
    std::vector<BanGhiLichSuBoiThuong> kq;
    for (const auto& bg : danhSachBanGhi_) {
        if (bg.loaiHanhDong == loai) {
            kq.push_back(bg);
        }
    }
    return kq;
}

std::vector<BanGhiLichSuBoiThuong> LichSuBoiThuong::timTheoTrangThai(
    TrangThaiYeuCau trangThai) const {
    std::vector<BanGhiLichSuBoiThuong> kq;
    for (const auto& bg : danhSachBanGhi_) {
        if (bg.trangThaiSauXuLy == trangThai) {
            kq.push_back(bg);
        }
    }
    return kq;
}

std::vector<BanGhiLichSuBoiThuong> LichSuBoiThuong::timTheoKhoangNgay(
    const NgayThang& tuNgay,
    const NgayThang& denNgay) const {
    std::vector<BanGhiLichSuBoiThuong> kq;
    if (!tuNgay.hopLe() || !denNgay.hopLe() || tuNgay > denNgay) {
        return kq;
    }
    for (const auto& bg : danhSachBanGhi_) {
        if (bg.ngayGhiNhan >= tuNgay && bg.ngayGhiNhan <= denNgay) {
            kq.push_back(bg);
        }
    }
    return kq;
}

std::vector<BanGhiLichSuBoiThuong> LichSuBoiThuong::timKiemTuKhoa(
    const std::string& tuKhoa) const {
    std::vector<BanGhiLichSuBoiThuong> kq;
    if (xoaKhoangTrang(tuKhoa).empty()) {
        return kq;
    }
    for (const auto& bg : danhSachBanGhi_) {
        if (chuaKhongPhanBietHoaThuong(bg.maYeuCau, tuKhoa) ||
            chuaKhongPhanBietHoaThuong(bg.maHopDong, tuKhoa) ||
            chuaKhongPhanBietHoaThuong(bg.nguoiThucHien, tuKhoa) ||
            chuaKhongPhanBietHoaThuong(bg.ghiChu, tuKhoa)) {
            kq.push_back(bg);
        }
    }
    return kq;
}

const BanGhiLichSuBoiThuong* LichSuBoiThuong::timMoiNhatCuaYeuCau(
    const std::string& maYC) const {
    for (std::size_t i = danhSachBanGhi_.size(); i > 0; --i) {
        const auto& bg = danhSachBanGhi_[i - 1];
        if (!bg.maYeuCau.empty() && bangKhongPhanBietHoaThuong(bg.maYeuCau, maYC)) {
            return &bg;
        }
    }
    return nullptr;
}

ThongKeLichSuBoiThuong LichSuBoiThuong::thongKe() const {
    ThongKeLichSuBoiThuong tk;
    tk.tongBanGhi = static_cast<int>(danhSachBanGhi_.size());
    for (const auto& bg : danhSachBanGhi_) {
        switch (bg.loaiHanhDong) {
            case TIEP_NHAN_YEU_CAU:
                ++tk.soTiepNhan;
                break;
            case KIEM_TRA_KHONG_HOP_LE:
                ++tk.soLoiKiemTra;
                break;
            case XET_DUYET_CHAP_THUAN:
                ++tk.soChapThuanToanBo;
                tk.tongTienDaDuyet += bg.soTienDuocDuyet;
                break;
            case XET_DUYET_MOT_PHAN:
                ++tk.soChapThuanMotPhan;
                tk.tongTienDaDuyet += bg.soTienDuocDuyet;
                break;
            case DUYET_THU_CONG:
                if (bg.soTienDuocDuyet < bg.soTienYeuCau) {
                    ++tk.soChapThuanMotPhan;
                } else {
                    ++tk.soChapThuanToanBo;
                }
                tk.tongTienDaDuyet += bg.soTienDuocDuyet;
                break;
            case XET_DUYET_TU_CHOI:
            case TU_CHOI_THU_CONG:
                ++tk.soTuChoi;
                break;
            case CAP_NHAT_GHI_CHU:
                break;
        }
    }
    tk.tongTienDaDuyet = lamTronTien(tk.tongTienDaDuyet);
    return tk;
}

void LichSuBoiThuong::xoaLichSu() {
    danhSachBanGhi_.clear();
    boDemSoThuTu_ = 0;
}
