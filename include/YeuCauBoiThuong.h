#ifndef YEU_CAU_BOI_THUONG_H
#define YEU_CAU_BOI_THUONG_H

#include "Common.h"
#include "NgayThang.h"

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
    YeuCauBoiThuong(const std::string& maYeuCau,
                    const std::string& maHopDong,
                    LoaiSuKien loaiSuKien,
                    const NgayThang& ngaySuKien,
                    double soTienYeuCau,
                    const std::string& moTaSuKien);
    ~YeuCauBoiThuong() = default;

    const std::string& getMaYeuCau() const { return maYeuCau_; }
    const std::string& getMaHopDong() const { return maHopDong_; }
    LoaiSuKien getLoaiSuKien() const { return loaiSuKien_; }
    const NgayThang& getNgaySuKien() const { return ngaySuKien_; }
    double getSoTienYeuCau() const { return soTienYeuCau_; }
    const std::string& getMoTaSuKien() const { return moTaSuKien_; }
    TrangThaiYeuCau getTrangThai() const { return trangThai_; }
    double getSoTienDuocDuyet() const { return soTienDuocDuyet_; }
    const std::string& getLyDoKetQua() const { return lyDoKetQua_; }

    void duyet(double soTienDuyet, const std::string& ghiChu);
    void tuChoi(const std::string& lyDo);

    std::string thongTinChiTiet() const;
};

#endif // YEU_CAU_BOI_THUONG_H
