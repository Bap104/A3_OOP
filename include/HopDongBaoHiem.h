#ifndef HOP_DONG_BAO_HIEM_H
#define HOP_DONG_BAO_HIEM_H

#include "Common.h"
#include "CongThucPhi.h"
#include "KhachHang.h"
#include "NgayThang.h"

#include <memory>
#include <string>
#include <vector>

// Lop co so truu tuong cho cay ke thua hop dong bao hiem
class HopDongBaoHiem {
protected:
    std::string maHopDong_;
    const KhachHang* khachHang_; // Khong so huu (do CongTyBaoHiem quan ly)
    std::unique_ptr<CongThucPhi> congThucPhi_;
    double phiCoBan_;
    double soTienBaoHiem_;
    NgayThang ngayBatDau_;
    int thoiHanThang_;
    TrangThaiHopDong trangThai_;

    ThongTinTinhPhi taoThongTinTinhPhi(double heSoLoaiHopDong) const;

public:
    HopDongBaoHiem(const std::string& maHopDong,
                   const KhachHang* khachHang,
                   std::unique_ptr<CongThucPhi> congThucPhi,
                   double phiCoBan,
                   double soTienBaoHiem,
                   const NgayThang& ngayBatDau,
                   int thoiHanThang,
                   TrangThaiHopDong trangThai = DANG_HIEU_LUC);

    HopDongBaoHiem(const HopDongBaoHiem&) = delete;
    HopDongBaoHiem& operator=(const HopDongBaoHiem&) = delete;
    virtual ~HopDongBaoHiem() = default;

    const std::string& getMaHopDong() const { return maHopDong_; }
    const KhachHang* getKhachHang() const { return khachHang_; }
    const CongThucPhi* getCongThucPhi() const { return congThucPhi_.get(); }
    double getPhiCoBan() const { return phiCoBan_; }
    double getSoTienBaoHiem() const { return soTienBaoHiem_; }
    const NgayThang& getNgayBatDau() const { return ngayBatDau_; }
    NgayThang getNgayKetThuc() const { return ngayBatDau_.congThang(thoiHanThang_); }
    int getThoiHanThang() const { return thoiHanThang_; }
    int soNgayHieuLuc() const { return getNgayKetThuc() - ngayBatDau_; }
    TrangThaiHopDong getTrangThai() const { return trangThai_; }

    void setCongThucPhi(std::unique_ptr<CongThucPhi> congThucMoi);
    bool coTheChuyenTrangThai(TrangThaiHopDong trangThaiMoi) const;
    void chuyenTrangThai(TrangThaiHopDong trangThaiMoi);

    // Cac phuong thuc ao va thuan ao the hien tinh da hinh
    virtual double tinhPhi() const = 0;
    virtual double mucBoiThuongToiDa() const = 0;
    virtual LoaiHopDong loaiHopDong() const = 0;
    virtual std::vector<LoaiSuKien> suKienDuocBaoHiem() const = 0;

    virtual bool kiemTraDieuKien(LoaiSuKien loaiSuKien,
                                  const NgayThang& ngaySuKien,
                                  std::string& lyDoTuChoi) const;
    virtual std::string thongTinChiTiet() const;
};

#endif // HOP_DONG_BAO_HIEM_H
