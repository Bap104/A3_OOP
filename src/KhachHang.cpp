#include "KhachHang.h"
#include "Common.h"

#include <sstream>
#include <stdexcept>

KhachHang::KhachHang(const std::string& maKH,
                     const std::string& hoTen,
                     int tuoi,
                     const std::string& ngheNghiep,
                     int mucRuiRoNgheNghiep,
                     const std::string& soDienThoai,
                     bool tienSuBenh)
    : maKH_(maKH),
      hoTen_(hoTen),
      tuoi_(tuoi),
      ngheNghiep_(ngheNghiep),
      mucRuiRoNgheNghiep_(mucRuiRoNgheNghiep),
      soDienThoai_(soDienThoai),
      tienSuBenh_(tienSuBenh) {
    if (maKH_.empty() || hoTen_.empty()) {
        throw std::invalid_argument("Ma khach hang va ho ten khong duoc rong.");
    }
    if (ngheNghiep_.empty() || soDienThoai_.empty()) {
        throw std::invalid_argument("Nghe nghiep va so dien thoai khong duoc rong.");
    }
    if (tuoi_ < 1 || tuoi_ > 120) {
        throw std::invalid_argument("Tuoi khach hang phai tu 1 den 120.");
    }
    if (mucRuiRoNgheNghiep_ < 1 || mucRuiRoNgheNghiep_ > 3) {
        throw std::invalid_argument("Muc rui ro nghe nghiep phai tu 1 den 3.");
    }
}

void KhachHang::setTuoi(int tuoi) {
    if (tuoi < 1 || tuoi > 120) {
        throw std::invalid_argument("Tuoi khach hang phai tu 1 den 120.");
    }
    tuoi_ = tuoi;
}

void KhachHang::setNgheNghiep(const std::string& ngheNghiep, int mucRuiRo) {
    if (ngheNghiep.empty()) {
        throw std::invalid_argument("Nghe nghiep khong duoc rong.");
    }
    if (mucRuiRo < 1 || mucRuiRo > 3) {
        throw std::invalid_argument("Muc rui ro nghe nghiep phai tu 1 den 3.");
    }
    ngheNghiep_ = ngheNghiep;
    mucRuiRoNgheNghiep_ = mucRuiRo;
}

void KhachHang::setTienSuBenh(bool tienSu) {
    tienSuBenh_ = tienSu;
}

std::string KhachHang::moTaTomTat() const {
    std::ostringstream oss;
    oss << maKH_ << " - " << hoTen_
        << " (Tuoi: " << tuoi_
        << ", Nghe: " << ngheNghiep_
        << ", Rui ro nghe: " << tenMucRuiRoNghe(mucRuiRoNgheNghiep_)
        << ", Tien su benh: " << (tienSuBenh_ ? "Co" : "Khong")
        << ", SDT: " << soDienThoai_ << ")";
    return oss.str();
}

bool KhachHang::operator==(const KhachHang& other) const {
    return bangKhongPhanBietHoaThuong(maKH_, other.maKH_);
}
