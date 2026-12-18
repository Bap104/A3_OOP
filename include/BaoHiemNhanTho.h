#ifndef BAO_HIEM_NHAN_THO_H
#define BAO_HIEM_NHAN_THO_H

#include "HopDongBaoHiem.h"

#include <string>

class BaoHiemNhanTho : public HopDongBaoHiem {
protected:
    std::string nguoiThuHuong_;

public:
    BaoHiemNhanTho(const std::string& maHopDong,
                    const KhachHang* khachHang,
                    std::unique_ptr<CongThucPhi> congThucPhi,
                    double phiCoBan,
                    double soTienBaoHiem,
                    const NgayThang& ngayBatDau,
                    int thoiHanThang,
                    const std::string& nguoiThuHuong);

    const std::string& getNguoiThuHuong() const { return nguoiThuHuong_; }

    double tinhPhi() const override;
    double mucBoiThuongToiDa() const override;
    LoaiHopDong loaiHopDong() const override;
    std::vector<LoaiSuKien> suKienDuocBaoHiem() const override;

    bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                          const NgayThang& ngaySuKien,
                          std::string& lyDoTuChoi) const override;
    std::string thongTinChiTiet() const override;
};

#endif // BAO_HIEM_NHAN_THO_H
