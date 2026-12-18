#ifndef HOP_DONG_FACTORY_H
#define HOP_DONG_FACTORY_H

#include "Common.h"
#include "CongThucPhi.h"
#include "HopDongBaoHiem.h"
#include "KhachHang.h"
#include "NgayThang.h"

#include <memory>
#include <string>

// Goi du lieu de Factory tao hop dong tuong ung
struct ThongTinTaoHopDong {
    std::string maHopDong;
    LoaiHopDong loai = NHAN_THO;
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

// Factory Pattern: dong goi viec khoi tao cac loai hop dong va cong thuc phi
class HopDongFactory {
public:
    static std::unique_ptr<HopDongBaoHiem> taoHopDong(const ThongTinTaoHopDong& info,
                                                      const KhachHang* khachHang,
                                                      std::unique_ptr<CongThucPhi> congThucPhi);

    static std::unique_ptr<CongThucPhi> taoCongThucPhi(LoaiCongThucPhi loai);
};

#endif // HOP_DONG_FACTORY_H
