#include "TinhToanBoiThuong.h"
#include "BaoHiemSucKhoe.h"
#include "BaoHiemXeCoGioi.h"

#include <algorithm>
#include <cmath>
#include <sstream>

std::string KetQuaTinhBoiThuong::tomTat() const {
    std::ostringstream oss;
    oss << "HD " << maHopDong << " (" << tenLoaiHopDong(loaiHopDong) << ")"
        << " | YC: " << dinhDangTien(soTienYeuCau)
        << " | Khau tru: " << dinhDangTien(soTienKhauTru)
        << " | Han muc con lai: " << dinhDangTien(hanMucConLai)
        << " | Bi cat han muc: " << dinhDangTien(soTienBiCatDoHanMuc)
        << " | Thuc chi: " << dinhDangTien(soTienDuocChiTra)
        << " | Khach tu chi: " << dinhDangTien(soTienKhachTuChiTra);
    if (!ghiChu.empty()) {
        oss << " | " << ghiChu;
    }
    return oss.str();
}

double TinhToanBoiThuong::mucKhauTruCuaHopDong(const HopDongBaoHiem* hopDong) {
    if (hopDong == nullptr) {
        return 0.0;
    }
    const auto* xe = dynamic_cast<const BaoHiemXeCoGioi*>(hopDong);
    if (xe != nullptr) {
        return std::max(0.0, lamTronTien(xe->getMucKhauTru()));
    }
    return 0.0;
}

double TinhToanBoiThuong::tyLeChiTraCuaHopDong(const HopDongBaoHiem* hopDong) {
    if (hopDong == nullptr) {
        return 1.0;
    }
    const auto* sk = dynamic_cast<const BaoHiemSucKhoe*>(hopDong);
    if (sk != nullptr) {
        return sk->getTyLeChiTra();
    }
    return 1.0;
}

double TinhToanBoiThuong::tongTienDaDuyetCuaHopDong(
    const std::vector<const YeuCauBoiThuong*>& danhSachYeuCau,
    const std::string& maHopDong) {
    double tong = 0.0;
    for (const YeuCauBoiThuong* yc : danhSachYeuCau) {
        if (yc == nullptr) {
            continue;
        }
        if (yc->getTrangThai() == DA_DUYET &&
            bangKhongPhanBietHoaThuong(yc->getMaHopDong(), maHopDong)) {
            tong += lamTronTien(yc->getSoTienDuocDuyet());
        }
    }
    return lamTronTien(tong);
}

double TinhToanBoiThuong::hanMucConLaiCuaHopDong(
    const HopDongBaoHiem* hopDong,
    const std::vector<const YeuCauBoiThuong*>& danhSachYeuCau) {
    if (hopDong == nullptr) {
        return 0.0;
    }
    double hanMuc = std::max(0.0, lamTronTien(hopDong->mucBoiThuongToiDa()));
    double daDuyet = tongTienDaDuyetCuaHopDong(danhSachYeuCau, hopDong->getMaHopDong());
    return std::max(0.0, lamTronTien(hanMuc - daDuyet));
}

KetQuaTinhBoiThuong TinhToanBoiThuong::tinhToan(const HopDongBaoHiem* hopDong,
                                                double soTienYeuCau,
                                                double daBoiThuongTruocDo,
                                                bool apDungKhauTruTrenYeuCau) {
    KetQuaTinhBoiThuong kq;
    if (hopDong == nullptr) {
        kq.ghiChu = "Hop dong khong ton tai.";
        return kq;
    }

    kq.maHopDong = hopDong->getMaHopDong();
    kq.loaiHopDong = hopDong->loaiHopDong();
    kq.tyLeChiTra = tyLeChiTraCuaHopDong(hopDong);
    kq.mucKhauTruHopDong = mucKhauTruCuaHopDong(hopDong);
    kq.hanMucHopDong = std::max(0.0, lamTronTien(hopDong->mucBoiThuongToiDa()));

    if (!std::isfinite(soTienYeuCau) || lamTronTien(soTienYeuCau) <= 0.0) {
        kq.ghiChu = "So tien yeu cau khong hop le (phai la so huu han lon hon 0).";
        return kq;
    }
    if (!std::isfinite(daBoiThuongTruocDo) || daBoiThuongTruocDo < 0.0) {
        kq.ghiChu = "So tien da boi thuong truoc do khong hop le.";
        return kq;
    }

    kq.soTienYeuCau = lamTronTien(soTienYeuCau);
    kq.daBoiThuongTruocDo = lamTronTien(daBoiThuongTruocDo);
    kq.hanMucConLai = std::max(0.0, lamTronTien(kq.hanMucHopDong - kq.daBoiThuongTruocDo));

    if (kq.hanMucHopDong <= 0.0) {
        kq.soTienKhachTuChiTra = kq.soTienYeuCau;
        kq.soTienBiCatDoHanMuc = kq.soTienYeuCau;
        kq.ghiChu = "Han muc boi thuong cua hop dong bang 0.";
        return kq;
    }

    if (apDungKhauTruTrenYeuCau && kq.mucKhauTruHopDong > 0.0) {
        kq.soTienKhauTru = std::min(kq.soTienYeuCau, kq.mucKhauTruHopDong);
    } else {
        kq.soTienKhauTru = 0.0;
    }
    kq.soTienSauKhauTru = std::max(0.0, lamTronTien(kq.soTienYeuCau - kq.soTienKhauTru));

    if (kq.soTienSauKhauTru <= 0.0) {
        kq.soTienKhachTuChiTra = kq.soTienYeuCau;
        kq.duocPhepChiTra = false;
        kq.ghiChu = "So tien yeu cau khong vuot qua muc khau tru moi vu (" +
                    dinhDangTien(kq.mucKhauTruHopDong) + ").";
        return kq;
    }

    if (kq.hanMucConLai <= 0.0) {
        kq.soTienBiCatDoHanMuc = kq.soTienSauKhauTru;
        kq.soTienKhachTuChiTra = kq.soTienYeuCau;
        kq.duocPhepChiTra = false;
        kq.ghiChu = "Hop dong da het han muc boi thuong con lai.";
        return kq;
    }

    kq.soTienDuocChiTra = lamTronTien(std::min(kq.soTienSauKhauTru, kq.hanMucConLai));
    kq.soTienBiCatDoHanMuc = std::max(0.0, lamTronTien(kq.soTienSauKhauTru - kq.soTienDuocChiTra));
    kq.soTienKhachTuChiTra = lamTronTien(kq.soTienYeuCau - kq.soTienDuocChiTra);
    kq.duocPhepChiTra = (kq.soTienDuocChiTra > 0.0);

    if (kq.soTienBiCatDoHanMuc > 0.0 && kq.soTienKhauTru > 0.0) {
        kq.ghiChu = "Da tru muc khau tru va gioi han theo han muc con lai.";
    } else if (kq.soTienBiCatDoHanMuc > 0.0) {
        kq.ghiChu = "Gioi han chi tra theo han muc con lai cua hop dong.";
    } else if (kq.soTienKhauTru > 0.0) {
        kq.ghiChu = "Da tru muc khau tru moi vu cua hop dong xe co gioi.";
    } else {
        kq.ghiChu = "Du han muc chi tra toan bo so tien yeu cau.";
    }

    return kq;
}

KetQuaTinhBoiThuong TinhToanBoiThuong::tinhToanTheoCongTy(const CongTyBaoHiem& congTy,
                                                          const std::string& maHopDong,
                                                          double soTienYeuCau,
                                                          bool apDungKhauTruTrenYeuCau) {
    const HopDongBaoHiem* hd = congTy.timHopDongTheoMa(maHopDong);
    if (hd == nullptr) {
        KetQuaTinhBoiThuong kq;
        kq.maHopDong = maHopDong;
        kq.ghiChu = "Khong tim thay hop dong co ma '" + maHopDong + "'.";
        return kq;
    }

    std::vector<YeuCauBoiThuong*> dsRaw = congTy.timYeuCauTheoHopDong(hd->getMaHopDong());
    std::vector<const YeuCauBoiThuong*> dsConst(dsRaw.begin(), dsRaw.end());
    double daDuyet = tongTienDaDuyetCuaHopDong(dsConst, hd->getMaHopDong());
    return tinhToan(hd, soTienYeuCau, daDuyet, apDungKhauTruTrenYeuCau);
}

bool TinhToanBoiThuong::kiemTraNhatQuan(const KetQuaTinhBoiThuong& kq) {
    if (kq.soTienYeuCau < 0.0 || kq.soTienKhauTru < 0.0 ||
        kq.soTienSauKhauTru < 0.0 || kq.soTienBiCatDoHanMuc < 0.0 ||
        kq.soTienDuocChiTra < 0.0 || kq.soTienKhachTuChiTra < 0.0) {
        return false;
    }
    if (kq.soTienDuocChiTra > kq.hanMucConLai && kq.hanMucConLai >= 0.0) {
        return false;
    }
    double tongChiVaTuChi = lamTronTien(kq.soTienDuocChiTra + kq.soTienKhachTuChiTra);
    double tongKhauTruVaCat = lamTronTien(kq.soTienKhauTru + kq.soTienBiCatDoHanMuc);
    return tongChiVaTuChi == lamTronTien(kq.soTienYeuCau) &&
           tongKhauTruVaCat == lamTronTien(kq.soTienKhachTuChiTra);
}
