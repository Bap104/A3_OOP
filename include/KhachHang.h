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
    KhachHang(std::string maKH,
              std::string hoTen,
              int tuoi,
              std::string ngheNghiep,
              int mucRuiRoNgheNghiep,
              std::string soDienThoai,
              bool tienSuBenh = false);

    const std::string& getMaKH() const;
    const std::string& getHoTen() const;
    int getTuoi() const;
    const std::string& getNgheNghiep() const;
    int getMucRuiRoNgheNghiep() const;
    const std::string& getSoDienThoai() const;
    bool coTienSuBenh() const;

    void setTuoi(int tuoi);
    void setNgheNghiep(const std::string& ngheNghiep, int mucRuiRo);
    void setTienSuBenh(bool tienSu);

    std::string moTaTomTat() const;
};

#endif // KHACH_HANG_H
