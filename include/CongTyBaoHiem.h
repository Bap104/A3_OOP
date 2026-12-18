#ifndef CONG_TY_BAO_HIEM_H
#define CONG_TY_BAO_HIEM_H

#include "Common.h"
#include "CongThucPhi.h"
#include "HopDongBaoHiem.h"
#include "HopDongFactory.h"
#include "KhachHang.h"
#include "NgayThang.h"
#include "YeuCauBoiThuong.h"

#include <memory>
#include <string>
#include <vector>

class CongTyBaoHiem {
private:
    std::string tenCongTy_;
    std::vector<std::unique_ptr<KhachHang>> danhSachKhachHang_;
    std::vector<std::unique_ptr<HopDongBaoHiem>> danhSachHopDong_;
    std::vector<std::unique_ptr<YeuCauBoiThuong>> danhSachYeuCau_;
    std::unique_ptr<CongThucPhi> congThucMacDinh_;

    int demKhachHang_;
    int demHopDong_;
    int demYeuCau_;

    std::string sinhMa(const std::string& tienTo, int& boDem);

public:
    explicit CongTyBaoHiem(const std::string& tenCongTy = "Cong ty Bao hiem Mo phong A3");

    // Khong cho phep sao chep de bao toan quyen so huu unique_ptr
    CongTyBaoHiem(const CongTyBaoHiem&) = delete;
    CongTyBaoHiem& operator=(const CongTyBaoHiem&) = delete;
    ~CongTyBaoHiem() = default;

    const std::string& getTenCongTy() const { return tenCongTy_; }

    // Quan ly khach hang
    KhachHang* taoKhachHang(const std::string& hoTen,
                            int tuoi,
                            const std::string& ngheNghiep,
                            int mucRuiRoNgheNghiep,
                            const std::string& soDienThoai,
                            bool tienSuBenh);
    KhachHang* timKhachHang(const std::string& maKH) const;
    const std::vector<std::unique_ptr<KhachHang>>& getDanhSachKhachHang() const {
        return danhSachKhachHang_;
    }

    // Quan ly hop dong
    HopDongBaoHiem* lapHopDong(ThongTinTaoHopDong info, const KhachHang* khachHang);
    HopDongBaoHiem* lapHopDong(ThongTinTaoHopDong info,
                               const KhachHang* khachHang,
                               LoaiCongThucPhi loaiCongThuc);
    HopDongBaoHiem* timHopDongTheoMa(const std::string& maHD) const;
    std::vector<HopDongBaoHiem*> traCuuHopDongTheoKhachHang(const std::string& tuKhoa) const;
    const std::vector<std::unique_ptr<HopDongBaoHiem>>& getDanhSachHopDong() const {
        return danhSachHopDong_;
    }
    void capNhatTrangThaiHopDong(const std::string& maHD, TrangThaiHopDong trangThaiMoi);

    // Strategy cong thuc tinh phi
    const CongThucPhi* getCongThucMacDinh() const { return congThucMacDinh_.get(); }
    void doiCongThucMacDinh(LoaiCongThucPhi loai);
    double doiCongThucChoHopDong(const std::string& maHD, LoaiCongThucPhi loai);

    // Boi thuong & xet duyet
    YeuCauBoiThuong* nopYeuCauBoiThuong(const std::string& maHD,
                                         LoaiSuKien loaiSuKien,
                                         const NgayThang& ngaySuKien,
                                         double soTienYeuCau,
                                         const std::string& moTa);
    YeuCauBoiThuong* xetDuyetYeuCau(const std::string& maYC);
    std::vector<YeuCauBoiThuong*> xetDuyetTatCaChoDuyet();

    YeuCauBoiThuong* timYeuCauTheoMa(const std::string& maYC) const;
    std::vector<YeuCauBoiThuong*> timYeuCauTheoHopDong(const std::string& maHD) const;
    std::vector<YeuCauBoiThuong*> getDanhSachYeuCauChoDuyet() const;
    const std::vector<std::unique_ptr<YeuCauBoiThuong>>& getDanhSachYeuCau() const {
        return danhSachYeuCau_;
    }

    // Thong ke tai chinh
    ThongKeTaiChinh thongKeTaiChinh() const;
};

#endif // CONG_TY_BAO_HIEM_H
