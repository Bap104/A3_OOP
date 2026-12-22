#ifndef LICH_SU_BOI_THUONG_H
#define LICH_SU_BOI_THUONG_H

#include "Common.h"
#include "CongTyBaoHiem.h"
#include "NgayThang.h"
#include "QuyTrinhXetDuyet.h"
#include "YeuCauBoiThuong.h"

#include <cstddef>
#include <string>
#include <vector>

enum LoaiHanhDongLichSu {
    TIEP_NHAN_YEU_CAU = 1,
    KIEM_TRA_KHONG_HOP_LE = 2,
    XET_DUYET_CHAP_THUAN = 3,
    XET_DUYET_MOT_PHAN = 4,
    XET_DUYET_TU_CHOI = 5,
    DUYET_THU_CONG = 6,
    TU_CHOI_THU_CONG = 7,
    CAP_NHAT_GHI_CHU = 8
};

struct BanGhiLichSuBoiThuong {
    int soThuTu = 0;
    std::string maYeuCau;
    std::string maHopDong;
    LoaiSuKien loaiSuKien = TU_VONG;
    LoaiHanhDongLichSu loaiHanhDong = TIEP_NHAN_YEU_CAU;
    NgayThang ngayGhiNhan;
    TrangThaiYeuCau trangThaiSauXuLy = CHO_XET_DUYET;
    double soTienYeuCau = 0.0;
    double soTienDuocDuyet = 0.0;
    std::string nguoiThucHien;
    std::string ghiChu;

    std::string tomTat() const;
};

struct ThongKeLichSuBoiThuong {
    int tongBanGhi = 0;
    int soTiepNhan = 0;
    int soLoiKiemTra = 0;
    int soChapThuanToanBo = 0;
    int soChapThuanMotPhan = 0;
    int soTuChoi = 0;
    double tongTienDaDuyet = 0.0;
};

// Quan ly, luu tru va tra cuu lich su xet duyet, boi thuong bao hiem
class LichSuBoiThuong {
private:
    std::vector<BanGhiLichSuBoiThuong> danhSachBanGhi_;
    int boDemSoThuTu_;

    BanGhiLichSuBoiThuong& themBanGhi(BanGhiLichSuBoiThuong banGhi);

public:
    LichSuBoiThuong();

    static std::string tenLoaiHanhDong(LoaiHanhDongLichSu loai);

    // Ghi nhan su kien lich su
    const BanGhiLichSuBoiThuong& ghiNhanTiepNhan(const YeuCauBoiThuong& yc,
                                                 const NgayThang& ngayGhiNhan,
                                                 const std::string& nguoiThucHien = "He thong");

    const BanGhiLichSuBoiThuong& ghiNhanKetQuaXetDuyet(
        const KetQuaXetDuyet& kq,
        LoaiSuKien loaiSuKien,
        const NgayThang& ngayGhiNhan,
        bool laThuCong = false,
        const std::string& nguoiThucHien = "He thong");

    const BanGhiLichSuBoiThuong& ghiNhanLoiKiemTra(const std::string& maHopDong,
                                                   LoaiSuKien loaiSuKien,
                                                   const NgayThang& ngayGhiNhan,
                                                   double soTienYeuCau,
                                                   const std::string& lyDoLoi,
                                                   const std::string& nguoiThucHien = "He thong");

    const BanGhiLichSuBoiThuong& ghiNhanTuyChinh(BanGhiLichSuBoiThuong banGhi);

    // Dong bo trang thai moi nhat tu CongTyBaoHiem (bo qua ban ghi trung trang thai)
    int dongBoTuCongTy(const CongTyBaoHiem& congTy,
                       const NgayThang& ngayGhiNhan,
                       const std::string& nguoiThucHien = "He thong");

    // Tra cuu
    const std::vector<BanGhiLichSuBoiThuong>& tatCa() const { return danhSachBanGhi_; }
    std::vector<BanGhiLichSuBoiThuong> timTheoMaYeuCau(const std::string& maYC) const;
    std::vector<BanGhiLichSuBoiThuong> timTheoMaHopDong(const std::string& maHD) const;
    std::vector<BanGhiLichSuBoiThuong> timTheoLoaiHanhDong(LoaiHanhDongLichSu loai) const;
    std::vector<BanGhiLichSuBoiThuong> timTheoTrangThai(TrangThaiYeuCau trangThai) const;
    std::vector<BanGhiLichSuBoiThuong> timTheoKhoangNgay(const NgayThang& tuNgay,
                                                         const NgayThang& denNgay) const;
    std::vector<BanGhiLichSuBoiThuong> timKiemTuKhoa(const std::string& tuKhoa) const;
    const BanGhiLichSuBoiThuong* timMoiNhatCuaYeuCau(const std::string& maYC) const;

    // Thong ke & tien ich
    ThongKeLichSuBoiThuong thongKe() const;
    std::size_t soLuong() const { return danhSachBanGhi_.size(); }
    bool rong() const { return danhSachBanGhi_.empty(); }
    void xoaLichSu();
};

#endif // LICH_SU_BOI_THUONG_H
