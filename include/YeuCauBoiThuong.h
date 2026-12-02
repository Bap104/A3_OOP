#ifndef YEU_CAU_BOI_THUONG_H
#define YEU_CAU_BOI_THUONG_H

#include "Types.h"

#include <string>

class YeuCauBoiThuong {
private:
    std::string maYeuCau_;
    std::string maHopDong_;
    LoaiSuKien loaiSuKien_;
    NgayThang ngaySuKien_;
    double soTienYeuCau_;
    std::string moTaSuKien_;
    TrangThaiYeuCau trangThai_;
    double soTienDuocDuyet_;
    std::string lyDoKetQua_;

public:
    YeuCauBoiThuong(std::string maYeuCau,
                    std::string maHopDong,
                    LoaiSuKien loaiSuKien,
                    NgayThang ngaySuKien,
                    double soTienYeuCau,
                    std::string moTaSuKien);

    const std::string& getMaYeuCau() const;
    const std::string& getMaHopDong() const;
    LoaiSuKien getLoaiSuKien() const;
    const NgayThang& getNgaySuKien() const;
    double getSoTienYeuCau() const;
    const std::string& getMoTaSuKien() const;
    TrangThaiYeuCau getTrangThai() const;
    double getSoTienDuocDuyet() const;
    const std::string& getLyDoKetQua() const;

    void duyet(double soTienDuyet, const std::string& ghiChu);
    void tuChoi(const std::string& lyDo);

    std::string thongTinChiTiet() const;
};

#endif // YEU_CAU_BOI_THUONG_H
