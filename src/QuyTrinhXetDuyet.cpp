#include "QuyTrinhXetDuyet.h"
#include "KiemTraDieuKienHopDong.h"
#include "KiemTraYeuCau.h"

#include <algorithm>
#include <cmath>
#include <sstream>

std::string KetQuaXetDuyet::tomTat() const {
    std::ostringstream oss;
    oss << "[" << maYeuCau << " | HD: " << maHopDong << "] "
        << QuyTrinhXetDuyet::tenHanhDong(hanhDong)
        << " | YC: " << dinhDangTien(soTienYeuCau)
        << " | Duyet: " << dinhDangTien(soTienDuocDuyet);
    if (!ghiChu.empty()) {
        oss << " | " << ghiChu;
    }
    return oss.str();
}

std::string QuyTrinhXetDuyet::tenHanhDong(HanhDongXetDuyet hanhDong) {
    switch (hanhDong) {
        case CHAP_THUAN_TOAN_BO: return "Chap thuan toan bo";
        case CHAP_THUAN_MOT_PHAN: return "Chap thuan mot phan";
        case TU_CHOI_YEU_CAU: return "Tu choi yeu cau";
        case KHONG_XU_LY: return "Khong xu ly";
    }
    return "Khong xac dinh";
}

double QuyTrinhXetDuyet::tinhTongDaDuyetCuaHopDong(const CongTyBaoHiem& congTy,
                                                   const std::string& maHD) {
    double tong = 0.0;
    std::vector<YeuCauBoiThuong*> ds = congTy.timYeuCauTheoHopDong(maHD);
    for (const YeuCauBoiThuong* yc : ds) {
        if (yc != nullptr && yc->getTrangThai() == DA_DUYET) {
            tong += lamTronTien(yc->getSoTienDuocDuyet());
        }
    }
    return lamTronTien(tong);
}

KetQuaXetDuyet QuyTrinhXetDuyet::danhGiaNoiBo(const CongTyBaoHiem& congTy,
                                              const YeuCauBoiThuong* yc) {
    KetQuaXetDuyet kq;
    if (yc == nullptr) {
        kq.ghiChu = "Khong tim thay yeu cau boi thuong.";
        return kq;
    }

    kq.maYeuCau = yc->getMaYeuCau();
    kq.maHopDong = yc->getMaHopDong();
    kq.soTienYeuCau = lamTronTien(yc->getSoTienYeuCau());

    if (yc->getTrangThai() != CHO_XET_DUYET) {
        kq.hanhDong = KHONG_XU_LY;
        kq.ghiChu = "Yeu cau da duoc xu ly truoc do (" +
                    tenTrangThaiYeuCau(yc->getTrangThai()) + ").";
        return kq;
    }

    KetQuaKiemTraYeuCau kqYC = KiemTraYeuCau::kiemTraDoiTuong(*yc);
    if (!kqYC.hopLe) {
        kq.thanhCong = true;
        kq.hanhDong = TU_CHOI_YEU_CAU;
        kq.ghiChu = kqYC.tomTat();
        return kq;
    }

    const HopDongBaoHiem* hd = congTy.timHopDongTheoMa(yc->getMaHopDong());
    KetQuaKiemTraHopDong kqHD = KiemTraDieuKienHopDong::kiemTra(
        hd, yc->getLoaiSuKien(), yc->getNgaySuKien());
    if (!kqHD.duDieuKien) {
        kq.thanhCong = true;
        kq.hanhDong = TU_CHOI_YEU_CAU;
        kq.ghiChu = kqHD.tomTat();
        return kq;
    }

    double hanMucHopDong = lamTronTien(hd->mucBoiThuongToiDa());
    double daChiTra = tinhTongDaDuyetCuaHopDong(congTy, hd->getMaHopDong());
    double hanMucConLai = std::max(0.0, lamTronTien(hanMucHopDong - daChiTra));
    kq.hanMucConLaiTruocDuyet = hanMucConLai;

    if (hanMucConLai <= 0.0) {
        kq.thanhCong = true;
        kq.hanhDong = TU_CHOI_YEU_CAU;
        kq.ghiChu = "Hop dong da su dung het han muc boi thuong (" +
                    dinhDangTien(hanMucHopDong) + ").";
        return kq;
    }

    double soTienDuyet = std::min(kq.soTienYeuCau, hanMucConLai);
    kq.thanhCong = true;
    kq.soTienDuocDuyet = lamTronTien(soTienDuyet);
    if (kq.soTienDuocDuyet < kq.soTienYeuCau) {
        kq.hanhDong = CHAP_THUAN_MOT_PHAN;
        kq.ghiChu = "Chap thuan mot phan theo han muc con lai cua hop dong (" +
                    dinhDangTien(hanMucConLai) + ").";
    } else {
        kq.hanhDong = CHAP_THUAN_TOAN_BO;
        kq.ghiChu = "Du dieu kien boi thuong; chap thuan toan bo so tien yeu cau.";
    }
    return kq;
}

KetQuaXetDuyet QuyTrinhXetDuyet::danhGiaTruocXetDuyet(const CongTyBaoHiem& congTy,
                                                      const std::string& maYC) {
    const YeuCauBoiThuong* yc = congTy.timYeuCauTheoMa(maYC);
    if (yc == nullptr) {
        KetQuaXetDuyet kq;
        kq.maYeuCau = maYC;
        kq.ghiChu = "Khong tim thay yeu cau boi thuong co ma '" + maYC + "'.";
        return kq;
    }
    return danhGiaNoiBo(congTy, yc);
}

KetQuaXetDuyet QuyTrinhXetDuyet::xetDuyetTuDong(CongTyBaoHiem& congTy,
                                                const std::string& maYC) {
    YeuCauBoiThuong* yc = congTy.timYeuCauTheoMa(maYC);
    if (yc == nullptr) {
        KetQuaXetDuyet kq;
        kq.maYeuCau = maYC;
        kq.ghiChu = "Khong tim thay yeu cau boi thuong co ma '" + maYC + "'.";
        return kq;
    }

    KetQuaXetDuyet kq = danhGiaNoiBo(congTy, yc);
    if (!kq.thanhCong) {
        return kq;
    }

    if (kq.hanhDong == TU_CHOI_YEU_CAU) {
        yc->tuChoi(kq.ghiChu);
        kq.daCapNhatTrangThai = true;
    } else if (kq.hanhDong == CHAP_THUAN_TOAN_BO ||
               kq.hanhDong == CHAP_THUAN_MOT_PHAN) {
        yc->duyet(kq.soTienDuocDuyet, kq.ghiChu);
        kq.daCapNhatTrangThai = true;
    }
    return kq;
}

KetQuaXetDuyet QuyTrinhXetDuyet::chapThuanThuCong(CongTyBaoHiem& congTy,
                                                  const std::string& maYC,
                                                  double soTienDeXuat,
                                                  const std::string& ghiChu) {
    KetQuaXetDuyet kq;
    kq.maYeuCau = maYC;

    YeuCauBoiThuong* yc = congTy.timYeuCauTheoMa(maYC);
    if (yc == nullptr) {
        kq.ghiChu = "Khong tim thay yeu cau boi thuong co ma '" + maYC + "'.";
        return kq;
    }

    kq.maHopDong = yc->getMaHopDong();
    kq.soTienYeuCau = lamTronTien(yc->getSoTienYeuCau());

    if (yc->getTrangThai() != CHO_XET_DUYET) {
        kq.ghiChu = "Yeu cau da duoc xu ly truoc do (" +
                    tenTrangThaiYeuCau(yc->getTrangThai()) + ").";
        return kq;
    }

    if (!std::isfinite(soTienDeXuat) || lamTronTien(soTienDeXuat) <= 0.0) {
        kq.ghiChu = "So tien chap thuan thu cong phai la so huu han lon hon 0.";
        return kq;
    }

    const HopDongBaoHiem* hd = congTy.timHopDongTheoMa(yc->getMaHopDong());
    KetQuaKiemTraHopDong kqHD = KiemTraDieuKienHopDong::kiemTra(
        hd, yc->getLoaiSuKien(), yc->getNgaySuKien());
    if (!kqHD.duDieuKien) {
        kq.ghiChu = "Khong the chap thuan thu cong: " + kqHD.tomTat();
        return kq;
    }

    double tienDeXuat = lamTronTien(soTienDeXuat);
    if (tienDeXuat > kq.soTienYeuCau) {
        kq.ghiChu = "So tien chap thuan (" + dinhDangTien(tienDeXuat) +
                    ") khong duoc vuot qua so tien yeu cau (" +
                    dinhDangTien(kq.soTienYeuCau) + ").";
        return kq;
    }

    double hanMucHopDong = lamTronTien(hd->mucBoiThuongToiDa());
    double daChiTra = tinhTongDaDuyetCuaHopDong(congTy, hd->getMaHopDong());
    double hanMucConLai = std::max(0.0, lamTronTien(hanMucHopDong - daChiTra));
    kq.hanMucConLaiTruocDuyet = hanMucConLai;

    if (tienDeXuat > hanMucConLai) {
        kq.ghiChu = "So tien chap thuan (" + dinhDangTien(tienDeXuat) +
                    ") vuot qua han muc con lai (" +
                    dinhDangTien(hanMucConLai) + ").";
        return kq;
    }

    std::string noiDungGhiChu = xoaKhoangTrang(ghiChu);
    if (noiDungGhiChu.empty()) {
        noiDungGhiChu = (tienDeXuat < kq.soTienYeuCau)
                            ? "Chap thuan mot phan thu cong."
                            : "Chap thuan toan bo thu cong.";
    }

    yc->duyet(tienDeXuat, noiDungGhiChu);
    kq.thanhCong = true;
    kq.daCapNhatTrangThai = true;
    kq.soTienDuocDuyet = tienDeXuat;
    kq.hanhDong = (tienDeXuat < kq.soTienYeuCau)
                      ? CHAP_THUAN_MOT_PHAN
                      : CHAP_THUAN_TOAN_BO;
    kq.ghiChu = noiDungGhiChu;
    return kq;
}

KetQuaXetDuyet QuyTrinhXetDuyet::tuChoiThuCong(CongTyBaoHiem& congTy,
                                               const std::string& maYC,
                                               const std::string& lyDo) {
    KetQuaXetDuyet kq;
    kq.maYeuCau = maYC;

    YeuCauBoiThuong* yc = congTy.timYeuCauTheoMa(maYC);
    if (yc == nullptr) {
        kq.ghiChu = "Khong tim thay yeu cau boi thuong co ma '" + maYC + "'.";
        return kq;
    }

    kq.maHopDong = yc->getMaHopDong();
    kq.soTienYeuCau = lamTronTien(yc->getSoTienYeuCau());

    if (yc->getTrangThai() != CHO_XET_DUYET) {
        kq.ghiChu = "Yeu cau da duoc xu ly truoc do (" +
                    tenTrangThaiYeuCau(yc->getTrangThai()) + ").";
        return kq;
    }

    std::string lyDoLoi;
    if (!KiemTraYeuCau::kiemTraLyDoTuChoi(lyDo, lyDoLoi)) {
        kq.ghiChu = lyDoLoi;
        return kq;
    }

    std::string lyDoSach = xoaKhoangTrang(lyDo);
    yc->tuChoi(lyDoSach);
    kq.thanhCong = true;
    kq.daCapNhatTrangThai = true;
    kq.hanhDong = TU_CHOI_YEU_CAU;
    kq.soTienDuocDuyet = 0.0;
    kq.ghiChu = lyDoSach;
    return kq;
}

TongKetXetDuyetLo QuyTrinhXetDuyet::xetDuyetLoChoDuyet(CongTyBaoHiem& congTy) {
    TongKetXetDuyetLo tk;
    std::vector<YeuCauBoiThuong*> dsCho = congTy.getDanhSachYeuCauChoDuyet();
    for (const YeuCauBoiThuong* yc : dsCho) {
        if (yc == nullptr) {
            continue;
        }
        ++tk.tongXemXet;
        KetQuaXetDuyet kq = xetDuyetTuDong(congTy, yc->getMaYeuCau());
        if (!kq.thanhCong || kq.hanhDong == KHONG_XU_LY) {
            ++tk.soBoQua;
        } else if (kq.hanhDong == CHAP_THUAN_TOAN_BO) {
            ++tk.soChapThuanToanBo;
            tk.tongTienDaDuyet += kq.soTienDuocDuyet;
        } else if (kq.hanhDong == CHAP_THUAN_MOT_PHAN) {
            ++tk.soChapThuanMotPhan;
            tk.tongTienDaDuyet += kq.soTienDuocDuyet;
        } else if (kq.hanhDong == TU_CHOI_YEU_CAU) {
            ++tk.soTuChoi;
        }
        tk.chiTiet.push_back(kq);
    }
    tk.tongTienDaDuyet = lamTronTien(tk.tongTienDaDuyet);
    return tk;
}
