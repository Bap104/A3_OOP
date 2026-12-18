#ifndef CONG_THUC_PHI_H
#define CONG_THUC_PHI_H

#include "Common.h"

#include <memory>
#include <string>

// Strategy Pattern: lop co so truu tuong cho cac cong thuc tinh phi bao hiem
class CongThucPhi {
public:
    virtual ~CongThucPhi() = default;

    virtual double tinhPhi(const ThongTinTinhPhi& thongTin) const = 0;
    virtual LoaiCongThucPhi loaiCongThuc() const = 0;
    virtual std::string tenCongThuc() const = 0;
    virtual std::string moTaCongThuc() const = 0;
    virtual std::unique_ptr<CongThucPhi> clone() const = 0;
};

// 1. Cong thuc theo do tuoi:
//    <18 tuoi: 0.85 | 18-35: 1.00 | 36-50: 1.25 | 51-65: 1.60 | >65: 2.10
class CongThucTheoTuoi : public CongThucPhi {
private:
    double heSoTuoi(int tuoi) const;

public:
    double tinhPhi(const ThongTinTinhPhi& thongTin) const override;
    LoaiCongThucPhi loaiCongThuc() const override;
    std::string tenCongThuc() const override;
    std::string moTaCongThuc() const override;
    std::unique_ptr<CongThucPhi> clone() const override;
};

// 2. Cong thuc theo muc rui ro nghe nghiep:
//    Muc 1 (Thap): 1.00 | Muc 2 (Trung binh): 1.35 | Muc 3 (Cao): 1.85
class CongThucTheoNgheNghiep : public CongThucPhi {
private:
    double heSoNghe(int muc) const;

public:
    double tinhPhi(const ThongTinTinhPhi& thongTin) const override;
    LoaiCongThucPhi loaiCongThuc() const override;
    std::string tenCongThuc() const override;
    std::string moTaCongThuc() const override;
    std::unique_ptr<CongThucPhi> clone() const override;
};

// 3. Cong thuc theo thoi han hop dong (hop dong dai han duoc uu dai he so):
//    <=12 thang: 1.10 | 13-36 thang: 1.00 | 37-60 thang: 0.90 | >60 thang: 0.80
class CongThucTheoThoiHan : public CongThucPhi {
private:
    double heSoThoiHan(int thoiHanThang) const;

public:
    double tinhPhi(const ThongTinTinhPhi& thongTin) const override;
    LoaiCongThucPhi loaiCongThuc() const override;
    std::string tenCongThuc() const override;
    std::string moTaCongThuc() const override;
    std::unique_ptr<CongThucPhi> clone() const override;
};

#endif // CONG_THUC_PHI_H
