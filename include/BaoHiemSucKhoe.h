#ifndef BAO_HIEM_SUC_KHOE_H
#define BAO_HIEM_SUC_KHOE_H

#include "BaoHiemNhanTho.h"

class BaoHiemSucKhoe : public BaoHiemNhanTho {
protected:
    double tyLeChiTra_;

public:
    BaoHiemSucKhoe(const std::string& maHopDong,
                    const KhachHang* khachHang,
                    std::unique_ptr<CongThucPhi> congThucPhi,
                    double phiCoBan,
                    double soTienBaoHiem,
                    const NgayThang& ngayBatDau,
                    int thoiHanThang,
                    const std::string& nguoiThuHuong,
                    double tyLeChiTra = 0.80);

    double getTyLeChiTra() const { return tyLeChiTra_; }

    double tinhPhi() const override;
    double mucBoiThuongToiDa() const override;
    LoaiHopDong loaiHopDong() const override;
    std::vector<LoaiSuKien> suKienDuocBaoHiem() const override;

    bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                          const NgayThang& ngaySuKien,
                          std::string& lyDoTuChoi) const override;
    std::string thongTinChiTiet() const override;
};

#endif // BAO_HIEM_SUC_KHOE_H
