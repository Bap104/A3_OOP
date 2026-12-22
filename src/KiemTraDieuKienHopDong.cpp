#include "KiemTraDieuKienHopDong.h"
#include "KiemTraYeuCau.h"

#include <algorithm>
#include <sstream>

void KetQuaKiemTraHopDong::themLoi(MaLyDoKhongDuDieuKien ma, const std::string& moTa) {
    duDieuKien = false;
    danhSachMaLoi.push_back(ma);
    chiTietLoi.push_back(moTa);
}

bool KetQuaKiemTraHopDong::coMaLoi(MaLyDoKhongDuDieuKien ma) const {
    return std::find(danhSachMaLoi.begin(), danhSachMaLoi.end(), ma) != danhSachMaLoi.end();
}

std::string KetQuaKiemTraHopDong::lyDoChinh() const {
    return chiTietLoi.empty() ? "" : chiTietLoi.front();
}

std::string KetQuaKiemTraHopDong::tomTat() const {
    if (duDieuKien) {
        return "Hop dong " + maHopDong + " du dieu kien va pham vi bao hiem.";
    }
    std::ostringstream oss;
    oss << "Hop dong ";
    if (!maHopDong.empty()) {
        oss << maHopDong << " ";
    }
    oss << "khong du dieu kien (" << chiTietLoi.size() << " van de): ";
    for (std::size_t i = 0; i < chiTietLoi.size(); ++i) {
        if (i > 0) {
            oss << "; ";
        }
        oss << chiTietLoi[i];
    }
    return oss.str();
}

std::string KiemTraDieuKienHopDong::tenMaLyDo(MaLyDoKhongDuDieuKien ma) {
    switch (ma) {
        case HOP_DONG_KHONG_TON_TAI: return "Hop dong khong ton tai";
        case KHACH_HANG_KHONG_HOP_LE: return "Khach hang khong hop le";
        case HOP_DONG_KHONG_HIEU_LUC: return "Hop dong khong con hieu luc";
        case NGAY_SU_KIEN_KHONG_HOP_LE: return "Ngay su kien khong hop le";
        case NGOAI_THOI_HAN_HIEU_LUC: return "Su kien ngoai thoi han hieu luc";
        case SU_KIEN_KHONG_HOP_LE: return "Loai su kien khong hop le";
        case SU_KIEN_NGOAI_PHAM_VI: return "Su kien ngoai pham vi bao hiem";
        case HAN_MUC_KHONG_KHA_DUNG: return "Han muc boi thuong khong kha dung";
    }
    return "Khong xac dinh";
}

bool KiemTraDieuKienHopDong::laSuKienThuocPhamVi(const HopDongBaoHiem* hopDong,
                                                  LoaiSuKien loaiSuKien) {
    if (hopDong == nullptr || !KiemTraYeuCau::laLoaiSuKienHopLe(loaiSuKien)) {
        return false;
    }
    return suKienThuocDanhSach(loaiSuKien, hopDong->suKienDuocBaoHiem());
}

bool KiemTraDieuKienHopDong::namTrongThoiHanHieuLuc(const HopDongBaoHiem* hopDong,
                                                     const NgayThang& ngaySuKien) {
    if (hopDong == nullptr || !ngaySuKien.hopLe()) {
        return false;
    }
    return ngaySuKien >= hopDong->getNgayBatDau() &&
           ngaySuKien <= hopDong->getNgayKetThuc();
}

int KiemTraDieuKienHopDong::soNgayConLaiDenHetHan(const HopDongBaoHiem* hopDong,
                                                   const NgayThang& ngaySuKien) {
    if (hopDong == nullptr || !ngaySuKien.hopLe()) {
        return 0;
    }
    return hopDong->getNgayKetThuc() - ngaySuKien;
}

KetQuaKiemTraHopDong KiemTraDieuKienHopDong::kiemTra(const HopDongBaoHiem* hopDong,
                                                     LoaiSuKien loaiSuKien,
                                                     const NgayThang& ngaySuKien) {
    KetQuaKiemTraHopDong kq;
    if (hopDong == nullptr) {
        kq.themLoi(HOP_DONG_KHONG_TON_TAI,
                   "Hop dong bao hiem lien ket khong ton tai.");
        return kq;
    }

    kq.coThongTinHopDong = true;
    kq.maHopDong = hopDong->getMaHopDong();
    kq.loaiHopDong = hopDong->loaiHopDong();
    kq.ngayBatDau = hopDong->getNgayBatDau();
    kq.ngayKetThuc = hopDong->getNgayKetThuc();

    if (hopDong->getKhachHang() == nullptr) {
        kq.themLoi(KHACH_HANG_KHONG_HOP_LE,
                   "Hop dong khong gan voi khach hang hop le.");
    }

    if (hopDong->getTrangThai() != DANG_HIEU_LUC) {
        kq.themLoi(HOP_DONG_KHONG_HIEU_LUC,
                   "Hop dong khong con hieu luc (Trang thai: " +
                       tenTrangThaiHopDong(hopDong->getTrangThai()) + ").");
    }

    if (!ngaySuKien.hopLe()) {
        kq.themLoi(NGAY_SU_KIEN_KHONG_HOP_LE,
                   "Ngay xay ra su kien (" + ngaySuKien.toString() + ") khong hop le.");
    } else {
        kq.soNgayConLai = kq.ngayKetThuc - ngaySuKien;
        if (ngaySuKien < kq.ngayBatDau || ngaySuKien > kq.ngayKetThuc) {
            kq.themLoi(NGOAI_THOI_HAN_HIEU_LUC,
                       "Ngay su kien (" + ngaySuKien.toString() +
                           ") nam ngoai thoi han hieu luc (" +
                           kq.ngayBatDau.toString() + " - " +
                           kq.ngayKetThuc.toString() + ").");
        }
    }

    if (!KiemTraYeuCau::laLoaiSuKienHopLe(loaiSuKien)) {
        kq.themLoi(SU_KIEN_KHONG_HOP_LE,
                   "Loai su kien bao hiem khong hop le.");
    } else if (!suKienThuocDanhSach(loaiSuKien, hopDong->suKienDuocBaoHiem())) {
        kq.themLoi(SU_KIEN_NGOAI_PHAM_VI,
                   "Su kien '" + tenLoaiSuKien(loaiSuKien) +
                       "' khong thuoc pham vi " +
                       tenLoaiHopDong(hopDong->loaiHopDong()) + ".");
    }

    if (hopDong->mucBoiThuongToiDa() <= 0.0) {
        kq.themLoi(HAN_MUC_KHONG_KHA_DUNG,
                   "Han muc boi thuong toi da cua hop dong bang 0 hoac khong kha dung.");
    }

    return kq;
}

std::string KiemTraDieuKienHopDong::moTaPhamViBaoHiem(const HopDongBaoHiem* hopDong) {
    if (hopDong == nullptr) {
        return "Khong co thong tin hop dong.";
    }
    std::ostringstream oss;
    oss << "Hop dong " << hopDong->getMaHopDong()
        << " [" << tenLoaiHopDong(hopDong->loaiHopDong()) << "]"
        << " | Trang thai: " << tenTrangThaiHopDong(hopDong->getTrangThai())
        << " | Hieu luc: " << hopDong->getNgayBatDau().toString()
        << " - " << hopDong->getNgayKetThuc().toString()
        << " | Han muc toi da: " << dinhDangTien(hopDong->mucBoiThuongToiDa())
        << " | Pham vi: " << noiDanhSachSuKien(hopDong->suKienDuocBaoHiem());
    return oss.str();
}
