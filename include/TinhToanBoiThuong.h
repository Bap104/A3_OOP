#ifndef TINH_TOAN_BOI_THUONG_H
#define TINH_TOAN_BOI_THUONG_H

#include "Common.h"
#include "CongTyBaoHiem.h"
#include "HopDongBaoHiem.h"
#include "YeuCauBoiThuong.h"

#include <string>
#include <vector>

struct KetQuaTinhBoiThuong {
    std::string maHopDong;
    LoaiHopDong loaiHopDong = NHAN_THO;
    double soTienYeuCau = 0.0;
    double hanMucHopDong = 0.0;
    double daBoiThuongTruocDo = 0.0;
    double hanMucConLai = 0.0;
    double tyLeChiTra = 1.0;
    double mucKhauTruHopDong = 0.0;
    double soTienKhauTru = 0.0;
    double soTienSauKhauTru = 0.0;
    double soTienBiCatDoHanMuc = 0.0;
    double soTienDuocChiTra = 0.0;
    double soTienKhachTuChiTra = 0.0;
    bool duocPhepChiTra = false;
    std::string ghiChu;

    std::string tomTat() const;
};

// Lop tinh toan chi tiet so tien boi thuong, han muc con lai va muc khau tru
// Khong thay doi cong thuc tinh phi hay giao dien cua HopDongBaoHiem hien co.
class TinhToanBoiThuong {
public:
    static double mucKhauTruCuaHopDong(const HopDongBaoHiem* hopDong);
    static double tyLeChiTraCuaHopDong(const HopDongBaoHiem* hopDong);

    static double tongTienDaDuyetCuaHopDong(
        const std::vector<const YeuCauBoiThuong*>& danhSachYeuCau,
        const std::string& maHopDong);

    static double hanMucConLaiCuaHopDong(
        const HopDongBaoHiem* hopDong,
        const std::vector<const YeuCauBoiThuong*>& danhSachYeuCau);

    // Tinh chi tiet tien boi thuong cho mot yeu cau tren mot hop dong cu the
    static KetQuaTinhBoiThuong tinhToan(const HopDongBaoHiem* hopDong,
                                        double soTienYeuCau,
                                        double daBoiThuongTruocDo = 0.0,
                                        bool apDungKhauTruTrenYeuCau = true);

    // Tinh chi tiet tien boi thuong dua tren du lieu da duyet trong CongTyBaoHiem
    static KetQuaTinhBoiThuong tinhToanTheoCongTy(const CongTyBaoHiem& congTy,
                                                  const std::string& maHopDong,
                                                  double soTienYeuCau,
                                                  bool apDungKhauTruTrenYeuCau = true);

    // Kiem tra bat bien so hoc: chiTra + tuChi == yeuCau, tuChi == khauTru + catHanMuc
    static bool kiemTraNhatQuan(const KetQuaTinhBoiThuong& kq);
};

#endif // TINH_TOAN_BOI_THUONG_H
