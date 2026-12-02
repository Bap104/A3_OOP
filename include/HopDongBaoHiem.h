#ifndef HOP_DONG_BAO_HIEM_H
#define HOP_DONG_BAO_HIEM_H

#include "CongThucPhi.h"
#include "KhachHang.h"
#include "Types.h"

#include <memory>
#include <string>
#include <vector>

class HopDongBaoHiem {
protected:
    std::string maHopDong_;
    std::shared_ptr<KhachHang> khachHang_;
    std::shared_ptr<CongThucPhi> congThucPhi_;
    double phiCoBan_;
    double soTienBaoHiem_;
    NgayThang ngayBatDau_;
    int thoiHanThang_;
    TrangThaiHopDong trangThai_;

    ThongTinTinhPhi taoThongTinTinhPhi(double heSoLoaiHopDong) const;

public:
    HopDongBaoHiem(std::string maHopDong,
                   std::shared_ptr<KhachHang> khachHang,
                   std::shared_ptr<CongThucPhi> congThucPhi,
                   double phiCoBan,
                   double soTienBaoHiem,
                   NgayThang ngayBatDau,
                   int thoiHanThang,
                   TrangThaiHopDong trangThai = TrangThaiHopDong::DANG_HIEU_LUC);

    virtual ~HopDongBaoHiem() = default;

    const std::string& getMaHopDong() const;
    std::shared_ptr<KhachHang> getKhachHang() const;
    std::shared_ptr<CongThucPhi> getCongThucPhi() const;
    double getPhiCoBan() const;
    double getSoTienBaoHiem() const;
    const NgayThang& getNgayBatDau() const;
    NgayThang getNgayKetThuc() const;
    int getThoiHanThang() const;
    TrangThaiHopDong getTrangThai() const;

    void setCongThucPhi(std::shared_ptr<CongThucPhi> congThuc);
    void setTrangThai(TrangThaiHopDong trangThai);

    virtual double tinhPhi() const = 0;
    virtual double mucBoiThuongToiDa() const = 0;
    virtual bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                                  const NgayThang& ngaySuKien,
                                  std::string& lyDoTuChoi) const;

    virtual LoaiHopDong loaiHopDong() const = 0;
    virtual std::vector<LoaiSuKien> suKienDuocBaoHiem() const = 0;
    virtual std::string thongTinChiTiet() const;
};

class BaoHiemNhanTho : public HopDongBaoHiem {
protected:
    std::string nguoiThuHuong_;

public:
    BaoHiemNhanTho(std::string maHopDong,
                   std::shared_ptr<KhachHang> khachHang,
                   std::shared_ptr<CongThucPhi> congThucPhi,
                   double phiCoBan,
                   double soTienBaoHiem,
                   NgayThang ngayBatDau,
                   int thoiHanThang,
                   std::string nguoiThuHuong);

    const std::string& getNguoiThuHuong() const;

    double tinhPhi() const override;
    double mucBoiThuongToiDa() const override;
    bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                          const NgayThang& ngaySuKien,
                          std::string& lyDoTuChoi) const override;

    LoaiHopDong loaiHopDong() const override;
    std::vector<LoaiSuKien> suKienDuocBaoHiem() const override;
    std::string thongTinChiTiet() const override;
};

class BaoHiemSucKhoe : public BaoHiemNhanTho {
protected:
    double tyLeChiTra_;

public:
    BaoHiemSucKhoe(std::string maHopDong,
                   std::shared_ptr<KhachHang> khachHang,
                   std::shared_ptr<CongThucPhi> congThucPhi,
                   double phiCoBan,
                   double soTienBaoHiem,
                   NgayThang ngayBatDau,
                   int thoiHanThang,
                   std::string nguoiThuHuong,
                   double tyLeChiTra = 0.80);

    double getTyLeChiTra() const;

    double tinhPhi() const override;
    double mucBoiThuongToiDa() const override;
    bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                          const NgayThang& ngaySuKien,
                          std::string& lyDoTuChoi) const override;

    LoaiHopDong loaiHopDong() const override;
    std::vector<LoaiSuKien> suKienDuocBaoHiem() const override;
    std::string thongTinChiTiet() const override;
};

class BaoHiemSucKhoeCaoCap : public BaoHiemSucKhoe {
private:
    bool baoLanhQuocTe_;
    double hanMucBoSungNgoaiTru_;

public:
    BaoHiemSucKhoeCaoCap(std::string maHopDong,
                         std::shared_ptr<KhachHang> khachHang,
                         std::shared_ptr<CongThucPhi> congThucPhi,
                         double phiCoBan,
                         double soTienBaoHiem,
                         NgayThang ngayBatDau,
                         int thoiHanThang,
                         std::string nguoiThuHuong,
                         bool baoLanhQuocTe,
                         double hanMucBoSungNgoaiTru);

    bool coBaoLanhQuocTe() const;
    double getHanMucBoSungNgoaiTru() const;

    double tinhPhi() const override;
    double mucBoiThuongToiDa() const override;
    bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                          const NgayThang& ngaySuKien,
                          std::string& lyDoTuChoi) const override;

    LoaiHopDong loaiHopDong() const override;
    std::vector<LoaiSuKien> suKienDuocBaoHiem() const override;
    std::string thongTinChiTiet() const override;
};

class BaoHiemXeCoGioi : public HopDongBaoHiem {
private:
    std::string bienSoXe_;
    std::string loaiXe_;
    double giaTriXe_;
    double mucKhauTru_;

    double heSoLoaiXe() const;

public:
    BaoHiemXeCoGioi(std::string maHopDong,
                    std::shared_ptr<KhachHang> khachHang,
                    std::shared_ptr<CongThucPhi> congThucPhi,
                    double phiCoBan,
                    double soTienBaoHiem,
                    NgayThang ngayBatDau,
                    int thoiHanThang,
                    std::string bienSoXe,
                    std::string loaiXe,
                    double giaTriXe,
                    double mucKhauTru);

    const std::string& getBienSoXe() const;
    const std::string& getLoaiXe() const;
    double getGiaTriXe() const;
    double getMucKhauTru() const;

    double tinhPhi() const override;
    double mucBoiThuongToiDa() const override;
    bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                          const NgayThang& ngaySuKien,
                          std::string& lyDoTuChoi) const override;

    LoaiHopDong loaiHopDong() const override;
    std::vector<LoaiSuKien> suKienDuocBaoHiem() const override;
    std::string thongTinChiTiet() const override;
};

#endif // HOP_DONG_BAO_HIEM_H
