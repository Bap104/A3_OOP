#ifndef INPUT_HELPER_H
#define INPUT_HELPER_H

#include "NgayThang.h"

#include <stdexcept>
#include <string>

class LoiKetThucNhap : public std::runtime_error {
public:
    LoiKetThucNhap();
};

std::string docDong(const std::string& loiNhac);
std::string nhapChuoiKhongRong(const std::string& loiNhac);
bool docSoNguyenTuChuoi(const std::string& s, int& ketQua);
bool docSoThucTuChuoi(const std::string& s, double& ketQua);

int nhapSoNguyen(const std::string& loiNhac, int minVal, int maxVal);
double nhapSoThuc(const std::string& loiNhac, double minVal, double maxVal);
bool nhapCoKhong(const std::string& loiNhac);
NgayThang nhapNgayThang(const std::string& loiNhac);

#endif // INPUT_HELPER_H
