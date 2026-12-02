#include "KhachHang.h"
#include "Types.h"

#include <sstream>
#include <stdexcept>
#include <utility>

KhachHang::KhachHang(std::string maKH,
                     std::string hoTen,
                     int tuoi,
                     std::string ngheNghiep,
                     int mucRuiRoNgheNghiep,
                     std::string soDienThoai,
                     bool tienSuBenh)
    : maKH_(std::move(maKH)),
      hoTen_(std::move(hoTen)),
      tuoi_(tuoi),
      ngheNghiep_(std::move(ngheNghiep)),
      mucRuiRoNgheNghiep_(mucRuiRoNgheNghiep),
      soDienThoai_(std::move(soDienThoai)),
      tienSuBenh_(tienSuBenh) {
    if (maKH_.empty() || hoTen_.empty()) {
        throw std::invalid_argument("Ma khach hang va ho ten khong duoc rong.");
    }
    if (tuoi_ < 1 || tuoi_ > 120) {
        throw std::invalid_argument("Tuoi khach hang phai tu 1 den 120.");
    }
    if (mucRuiRoNgheNghiep_ < 1 || mucRuiRoNgheNghiep_ > 3) {
        throw std::invalid_argument("Muc rui ro nghe nghiep phai tu 1 den 3.");
    }
}

const std::string& KhachHang::getMaKH() const { return maKH_; }
const std::string& KhachHang::getHoTen() const { return hoTen_; }
int KhachHang::getTuoi() const { return tuoi_; }
const std::string& KhachHang::getNgheNghiep() const { return ngheNghiep_; }
int KhachHang::getMucRuiRoNgheNghiep() const { return mucRuiRoNgheNghiep_; }
const std::string& KhachHang::getSoDienThoai() const { return soDienThoai_; }
bool KhachHang::coTienSuBenh() const { return tienSuBenh_; }

void KhachHang::setTuoi(int tuoi) {
    if (tuoi < 1 || tuoi > 120) {
        throw std::invalid_argument("Tuoi khach hang phai tu 1 den 120.");
    }
    tuoi_ = tuoi;
}

void KhachHang::setNgheNghiep(const std::string& ngheNghiep, int mucRuiRo) {
    if (mucRuiRo < 1 || mucRuiRo > 3) {
        throw std::invalid_argument("Muc rui ro nghe nghiep phai tu 1 den 3.");
    }
    ngheNghiep_ = ngheNghiep;
    mucRuiRoNgheNghiep_ = mucRuiRo;
}

void KhachHang::setTienSuBenh(bool tienSu) { tienSuBenh_ = tienSu; }

std::string KhachHang::moTaTomTat() const {
    std::ostringstream oss;
    oss << maKH_ << " - " << hoTen_ << " (Tuoi: " << tuoi_
        << ", Nghe: " << ngheNghiep_
        << ", Rui ro nghe: " << tenMucRuiRoNghe(mucRuiRoNgheNghiep_)
        << ", Tien su benh: " << (tienSuBenh_ ? "Co" : "Khong")
        << ", SDT: " << soDienThoai_ << ")";
    return oss.str();
}
