#ifndef HOP_DONG_FACTORY_H
#define HOP_DONG_FACTORY_H

#include "CongThucPhi.h"
#include "HopDongBaoHiem.h"
#include "KhachHang.h"
#include "Types.h"

#include <memory>
#include <string>

struct ThongTinTaoHopDong {
    std::string maHopDong;
    LoaiHopDong loai = LoaiHopDong::NHAN_THO;
    double phiCoBan = 0.0;
    double soTienBaoHiem = 0.0;
    NgayThang ngayBatDau;
    int thoiHanThang = 12;

    // Thuoc tinh cho Nhan tho / Suc khoe / Suc khoe cao cap
    std::string nguoiThuHuong;
    double tyLeChiTra = 0.80;
    bool baoLanhQuocTe = false;
    double hanMucBoSungNgoaiTru = 0.0;

    // Thuoc tinh cho Xe co gioi
    std::string bienSoXe;
    std::string loaiXe;
    double giaTriXe = 0.0;
    double mucKhauTru = 0.0;
};

class HopDongFactory {
public:
    static std::shared_ptr<HopDongBaoHiem> taoHopDong(
        const ThongTinTaoHopDong& thongTin,
        const std::shared_ptr<KhachHang>& khachHang,
        const std::shared_ptr<CongThucPhi>& congThucPhi);

    static std::shared_ptr<CongThucPhi> taoCongThucPhi(LoaiCongThucPhi loai);
};

#endif // HOP_DONG_FACTORY_H
