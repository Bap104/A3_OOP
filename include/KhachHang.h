#ifndef KHACH_HANG_H
#define KHACH_HANG_H

#include <string>

class KhachHang {
private:
    std::string maKH_;
    std::string hoTen_;
    int tuoi_;
    std::string ngheNghiep_;
    int mucRuiRoNgheNghiep_; // 1: Thap, 2: Trung binh, 3: Cao
    std::string soDienThoai_;
    bool tienSuBenh_;

public:
    KhachHang(const std::string& maKH,
              const std::string& hoTen,
              int tuoi,
              const std::string& ngheNghiep,
              int mucRuiRoNgheNghiep,
              const std::string& soDienThoai,
              bool tienSuBenh = false);
    ~KhachHang() = default;

    const std::string& getMaKH() const { return maKH_; }
    const std::string& getHoTen() const { return hoTen_; }
    int getTuoi() const { return tuoi_; }
    const std::string& getNgheNghiep() const { return ngheNghiep_; }
    int getMucRuiRoNgheNghiep() const { return mucRuiRoNgheNghiep_; }
    const std::string& getSoDienThoai() const { return soDienThoai_; }
    bool coTienSuBenh() const { return tienSuBenh_; }

    void setTuoi(int tuoi);
    void setNgheNghiep(const std::string& ngheNghiep, int mucRuiRo);
    void setTienSuBenh(bool tienSu);

    std::string moTaTomTat() const;
    bool operator==(const KhachHang& other) const;
};

#endif // KHACH_HANG_H
