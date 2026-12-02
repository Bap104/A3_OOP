#ifndef CONG_TY_BAO_HIEM_H
#define CONG_TY_BAO_HIEM_H

#include "CongThucPhi.h"
#include "HopDongBaoHiem.h"
#include "HopDongFactory.h"
#include "KhachHang.h"
#include "Types.h"
#include "YeuCauBoiThuong.h"

#include <memory>
#include <string>
#include <vector>

class CongTyBaoHiem {
private:
    std::string tenCongTy_;
    std::vector<std::shared_ptr<KhachHang>> danhSachKhachHang_;
    std::vector<std::shared_ptr<HopDongBaoHiem>> danhSachHopDong_;
    std::vector<std::shared_ptr<YeuCauBoiThuong>> danhSachYeuCau_;
    std::shared_ptr<CongThucPhi> congThucMacDinh_;

    int demKhachHang_ = 0;
    int demHopDong_ = 0;
    int demYeuCau_ = 0;

    std::string sinhMa(const std::string& tienTo, int& boDem);

public:
    explicit CongTyBaoHiem(std::string tenCongTy = "Cong ty Bao hiem Mo phong A3");

    const std::string& getTenCongTy() const;

    // Khach hang
    std::shared_ptr<KhachHang> taoKhachHang(const std::string& hoTen,
                                            int tuoi,
                                            const std::string& ngheNghiep,
                                            int mucRuiRoNgheNghiep,
                                            const std::string& soDienThoai,
                                            bool tienSuBenh);
    std::shared_ptr<KhachHang> timKhachHang(const std::string& maKH) const;
    const std::vector<std::shared_ptr<KhachHang>>& getDanhSachKhachHang() const;

    // Hop dong
    std::shared_ptr<HopDongBaoHiem> lapHopDong(ThongTinTaoHopDong info,
                                               const std::shared_ptr<KhachHang>& khachHang);
    std::shared_ptr<HopDongBaoHiem> lapHopDong(ThongTinTaoHopDong info,
                                               const std::shared_ptr<KhachHang>& khachHang,
                                               LoaiCongThucPhi loaiCongThuc);
    std::shared_ptr<HopDongBaoHiem> timHopDongTheoMa(const std::string& maHD) const;
    std::vector<std::shared_ptr<HopDongBaoHiem>> traCuuHopDongTheoKhachHang(const std::string& tuKhoa) const;
    const std::vector<std::shared_ptr<HopDongBaoHiem>>& getDanhSachHopDong() const;
    void capNhatTrangThaiHopDong(const std::string& maHD, TrangThaiHopDong trangThai);

    // Cong thuc tinh phi (Strategy)
    std::shared_ptr<CongThucPhi> getCongThucMacDinh() const;
    void doiCongThucMacDinh(LoaiCongThucPhi loai);
    double doiCongThucChoHopDong(const std::string& maHD, LoaiCongThucPhi loai);

    // Boi thuong
    std::shared_ptr<YeuCauBoiThuong> nopYeuCauBoiThuong(const std::string& maHD,
                                                        LoaiSuKien loaiSuKien,
                                                        const NgayThang& ngaySuKien,
                                                        double soTienYeuCau,
                                                        const std::string& moTa);
    std::shared_ptr<YeuCauBoiThuong> xetDuyetYeuCau(const std::string& maYC);
    std::vector<std::shared_ptr<YeuCauBoiThuong>> xetDuyetTatCaChoDuyet();
    std::shared_ptr<YeuCauBoiThuong> timYeuCauTheoMa(const std::string& maYC) const;
    std::vector<std::shared_ptr<YeuCauBoiThuong>> timYeuCauTheoHopDong(const std::string& maHD) const;
    std::vector<std::shared_ptr<YeuCauBoiThuong>> getDanhSachYeuCauChoDuyet() const;
    const std::vector<std::shared_ptr<YeuCauBoiThuong>>& getDanhSachYeuCau() const;

    // Thong ke
    ThongKeTaiChinh thongKeTaiChinh() const;
};

#endif // CONG_TY_BAO_HIEM_H
