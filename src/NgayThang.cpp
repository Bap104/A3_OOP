#include "NgayThang.h"

#include <iomanip>
#include <ostream>
#include <sstream>
#include <stdexcept>

NgayThang::NgayThang(int ngay, int thang, int nam)
    : ngay_(ngay), thang_(thang), nam_(nam) {}

bool NgayThang::laNamNhuan(int nam) {
    return (nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0);
}

int NgayThang::soNgayTrongThang(int thang, int nam) {
    switch (thang) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return laNamNhuan(nam) ? 29 : 28;
        default:
            return 0;
    }
}

bool NgayThang::hopLe() const {
    if (nam_ < 1900 || nam_ > 2100) return false;
    if (thang_ < 1 || thang_ > 12) return false;
    int maxNgay = soNgayTrongThang(thang_, nam_);
    return ngay_ >= 1 && ngay_ <= maxNgay;
}

NgayThang NgayThang::congThang(int soThang) const {
    int tongThang = (nam_ * 12 + (thang_ - 1)) + soThang;
    int namMoi = tongThang / 12;
    int thangMoi = (tongThang % 12) + 1;
    if (tongThang < 0) {
        namMoi -= 1;
        thangMoi += 12;
    }
    int maxNgay = soNgayTrongThang(thangMoi, namMoi);
    int ngayMoi = (ngay_ < maxNgay) ? ngay_ : maxNgay;
    return NgayThang(ngayMoi, thangMoi, namMoi);
}

std::string NgayThang::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << ngay_ << "/"
        << std::setw(2) << thang_ << "/"
        << std::setw(4) << nam_;
    return oss.str();
}

long long NgayThang::toJulianDay() const {
    int a = (14 - thang_) / 12;
    int y = nam_ + 4800 - a;
    int m = thang_ + 12 * a - 3;
    return static_cast<long long>(ngay_)
         + (153LL * m + 2) / 5
         + 365LL * y
         + y / 4 - y / 100 + y / 400
         - 32045LL;
}

int NgayThang::operator-(const NgayThang& other) const {
    if (!hopLe() || !other.hopLe()) {
        throw std::invalid_argument("Khong the tinh khoang cach voi ngay khong hop le.");
    }
    return static_cast<int>(toJulianDay() - other.toJulianDay());
}

bool NgayThang::operator==(const NgayThang& other) const {
    return ngay_ == other.ngay_ && thang_ == other.thang_ && nam_ == other.nam_;
}

bool NgayThang::operator!=(const NgayThang& other) const {
    return !(*this == other);
}

bool NgayThang::operator<(const NgayThang& other) const {
    if (nam_ != other.nam_) return nam_ < other.nam_;
    if (thang_ != other.thang_) return thang_ < other.thang_;
    return ngay_ < other.ngay_;
}

bool NgayThang::operator<=(const NgayThang& other) const {
    return (*this < other) || (*this == other);
}

bool NgayThang::operator>(const NgayThang& other) const {
    return other < *this;
}

bool NgayThang::operator>=(const NgayThang& other) const {
    return !(*this < other);
}

std::ostream& operator<<(std::ostream& os, const NgayThang& nt) {
    return os << nt.toString();
}
