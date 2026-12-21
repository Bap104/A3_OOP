#ifndef KIEM_TRA_YEU_CAU_H
#define KIEM_TRA_YEU_CAU_H

#include "Common.h"
#include "NgayThang.h"
#include "YeuCauBoiThuong.h"

#include <cstddef>
#include <string>
#include <vector>

struct DuLieuYeuCauBoiThuong {
    std::string maHopDong;
    LoaiSuKien loaiSuKien = TU_VONG;
    NgayThang ngaySuKien;
    double soTienYeuCau = 0.0;
    std::string moTaSuKien;
};

struct KetQuaKiemTraYeuCau {
    bool hopLe = true;
    std::vector<std::string> danhSachLoi;

    void themLoi(const std::string& thongBao);
    std::string loiDauTien() const;
    std::string tomTat() const;
};

// Lop tien ich kiem tra tinh hop le du lieu yeu cau boi thuong truoc khi tiep nhan/xet duyet
class KiemTraYeuCau {
public:
    static constexpr double SO_TIEN_TOI_DA_MAC_DINH = 1e13;
    static constexpr std::size_t DO_DAI_MO_TA_TOI_DA = 500;

    static bool laLoaiSuKienHopLe(LoaiSuKien loai);
    static bool coKyTuDieuKhien(const std::string& chuoi);

    static bool kiemTraMaHopDong(const std::string& maHopDong, std::string& lyDoLoi);
    static bool kiemTraSoTien(double soTien,
                              std::string& lyDoLoi,
                              double toiThieu = 1.0,
                              double toiDa = SO_TIEN_TOI_DA_MAC_DINH);
    static bool kiemTraNgaySuKien(const NgayThang& ngaySuKien, std::string& lyDoLoi);
    static bool kiemTraMoTa(const std::string& moTa,
                            std::string& lyDoLoi,
                            std::size_t doDaiToiDa = DO_DAI_MO_TA_TOI_DA);
    static bool kiemTraLyDoTuChoi(const std::string& lyDo, std::string& lyDoLoi);

    // Kiem tra toan bo du lieu dau vao (gom tat ca loi thay vi dung o loi dau tien)
    static KetQuaKiemTraYeuCau kiemTraDuLieu(
        const DuLieuYeuCauBoiThuong& duLieu,
        double soTienToiThieu = 1.0,
        double soTienToiDa = SO_TIEN_TOI_DA_MAC_DINH);

    // Kiem tra tinh hop le cua mot doi tuong YeuCauBoiThuong hien co
    static KetQuaKiemTraYeuCau kiemTraDoiTuong(const YeuCauBoiThuong& yeuCau);

    // Phat hien yeu cau trung lap (cung ma HD, su kien, ngay xay ra, so tien sau lam tron)
    // Bo qua cac yeu cau da o trang thai TU_CHOI
    static bool laYeuCauTrungLap(
        const DuLieuYeuCauBoiThuong& duLieu,
        const std::vector<const YeuCauBoiThuong*>& danhSachHienCo);
};

#endif // KIEM_TRA_YEU_CAU_H
