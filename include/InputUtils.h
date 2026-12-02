#ifndef INPUT_UTILS_H
#define INPUT_UTILS_H

#include "Types.h"

#include <stdexcept>
#include <string>

class InputEofException : public std::runtime_error {
public:
    InputEofException() : std::runtime_error("Ket thuc luong nhap (EOF).") {}
};

namespace InputUtils {
std::string trim(const std::string& s);
std::string toLowerAscii(const std::string& s);

std::string docDong(const std::string& prompt);
std::string nhapChuoiKhongRong(const std::string& prompt);
int nhapSoNguyen(const std::string& prompt, int minVal, int maxVal);
double nhapSoThuc(const std::string& prompt, double minVal, double maxVal);
bool nhapCoKhong(const std::string& prompt);
NgayThang nhapNgayThang(const std::string& prompt);
} // namespace InputUtils

#endif // INPUT_UTILS_H
