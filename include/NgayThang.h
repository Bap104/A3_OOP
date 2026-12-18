#ifndef NGAY_THANG_H
#define NGAY_THANG_H

#include <iosfwd>
#include <string>

// Lop NgayThang minh hoa tinh dong goi: thuoc tinh private, danh sach khoi tao,
// phuong thuc const va nap chong toan tu (-, <, <=, >, >=, ==, !=, <<).
class NgayThang {
private:
    int ngay_;
    int thang_;
    int nam_;

    // Quy doi ngay theo lich Gregory sang so ngay Julian de tinh hieu hai ngay chinh xac
    long long toJulianDay() const;

public:
    explicit NgayThang(int ngay = 1, int thang = 1, int nam = 2026);
    ~NgayThang() = default;

    static bool laNamNhuan(int nam);
    static int soNgayTrongThang(int thang, int nam);

    int getNgay() const { return ngay_; }
    int getThang() const { return thang_; }
    int getNam() const { return nam_; }

    bool hopLe() const;
    NgayThang congThang(int soThang) const;
    std::string toString() const;

    // Tra ve so ngay chenh lech (*this - other)
    int operator-(const NgayThang& other) const;

    bool operator==(const NgayThang& other) const;
    bool operator!=(const NgayThang& other) const;
    bool operator<(const NgayThang& other) const;
    bool operator<=(const NgayThang& other) const;
    bool operator>(const NgayThang& other) const;
    bool operator>=(const NgayThang& other) const;

    friend std::ostream& operator<<(std::ostream& os, const NgayThang& nt);
};

#endif // NGAY_THANG_H
