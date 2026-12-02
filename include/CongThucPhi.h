#ifndef CONG_THUC_PHI_H
#define CONG_THUC_PHI_H

#include "Types.h"

#include <memory>
#include <string>

class CongThucPhi {
public:
    virtual ~CongThucPhi() = default;

    virtual double tinhPhi(const ThongTinTinhPhi& thongTin) const = 0;
    virtual LoaiCongThucPhi loaiCongThuc() const = 0;
    virtual std::string tenCongThuc() const = 0;
    virtual std::string moTaCongThuc() const = 0;
    virtual std::shared_ptr<CongThucPhi> clone() const = 0;
};

class CongThucTheoTuoi : public CongThucPhi {
public:
    double tinhPhi(const ThongTinTinhPhi& thongTin) const override;
    LoaiCongThucPhi loaiCongThuc() const override;
    std::string tenCongThuc() const override;
    std::string moTaCongThuc() const override;
    std::shared_ptr<CongThucPhi> clone() const override;
};

class CongThucTheoNgheNghiep : public CongThucPhi {
public:
    double tinhPhi(const ThongTinTinhPhi& thongTin) const override;
    LoaiCongThucPhi loaiCongThuc() const override;
    std::string tenCongThuc() const override;
    std::string moTaCongThuc() const override;
    std::shared_ptr<CongThucPhi> clone() const override;
};

class CongThucTheoThoiHan : public CongThucPhi {
public:
    double tinhPhi(const ThongTinTinhPhi& thongTin) const override;
    LoaiCongThucPhi loaiCongThuc() const override;
    std::string tenCongThuc() const override;
    std::string moTaCongThuc() const override;
    std::shared_ptr<CongThucPhi> clone() const override;
};

#endif // CONG_THUC_PHI_H
