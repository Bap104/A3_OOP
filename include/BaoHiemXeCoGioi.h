#ifndef BAO_HIEM_XE_CO_GIOI_H
#define BAO_HIEM_XE_CO_GIOI_H

#include "HopDongBaoHiem.h"

#include <string>

class BaoHiemXeCoGioi : public HopDongBaoHiem {
private:
    std::string bienSoXe_;
    std::string loaiXe_;
    double giaTriXe_;
    double mucKhauTru_;

    double heSoLoaiXe() const;

public:
    BaoHiemXeCoGioi(const std::string& maHopDong,
                    const KhachHang* khachHang,
                    std::unique_ptr<CongThucPhi> congThucPhi,
                    double phiCoBan,
                    double soTienBaoHiem,
                    const NgayThang& ngayBatDau,
                    int thoiHanThang,
                    const std::string& bienSoXe,
                    const std::string& loaiXe,
                    double giaTriXe,
                    double mucKhauTru);

    const std::string& getBienSoXe() const { return bienSoXe_; }
    const std::string& getLoaiXe() const { return loaiXe_; }
    double getGiaTriXe() const { return giaTriXe_; }
    double getMucKhauTru() const { return mucKhauTru_; }

    double tinhPhi() const override;
    double mucBoiThuongToiDa() const override;
    LoaiHopDong loaiHopDong() const override;
    std::vector<LoaiSuKien> suKienDuocBaoHiem() const override;

    bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                          const NgayThang& ngaySuKien,
                          std::string& lyDoTuChoi) const override;
    std::string thongTinChiTiet() const override;
};

#endif // BAO_HIEM_XE_CO_GIOI_H
