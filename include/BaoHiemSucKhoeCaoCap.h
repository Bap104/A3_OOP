#ifndef BAO_HIEM_SUC_KHOE_CAO_CAP_H
#define BAO_HIEM_SUC_KHOE_CAO_CAP_H

#include "BaoHiemSucKhoe.h"

class BaoHiemSucKhoeCaoCap : public BaoHiemSucKhoe {
private:
    bool baoLanhQuocTe_;
    double hanMucBoSungNgoaiTru_;

public:
    BaoHiemSucKhoeCaoCap(const std::string& maHopDong,
                         const KhachHang* khachHang,
                         std::unique_ptr<CongThucPhi> congThucPhi,
                         double phiCoBan,
                         double soTienBaoHiem,
                         const NgayThang& ngayBatDau,
                         int thoiHanThang,
                         const std::string& nguoiThuHuong,
                         bool baoLanhQuocTe,
                         double hanMucBoSungNgoaiTru);

    bool coBaoLanhQuocTe() const { return baoLanhQuocTe_; }
    double getHanMucBoSungNgoaiTru() const { return hanMucBoSungNgoaiTru_; }

    double tinhPhi() const override;
    double mucBoiThuongToiDa() const override;
    LoaiHopDong loaiHopDong() const override;
    std::vector<LoaiSuKien> suKienDuocBaoHiem() const override;

    bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                          const NgayThang& ngaySuKien,
                          std::string& lyDoTuChoi) const override;
    std::string thongTinChiTiet() const override;
};

#endif // BAO_HIEM_SUC_KHOE_CAO_CAP_H
