#include "InputUtils.h"

#include <cctype>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>

namespace InputUtils {

std::string trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    std::size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

std::string toLowerAscii(const std::string& s) {
    std::string out = s;
    for (char& ch : out) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

std::string docDong(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        if (std::cin.eof()) {
            throw InputEofException();
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return "";
    }
    return trim(line);
}

std::string nhapChuoiKhongRong(const std::string& prompt) {
    while (true) {
        std::string s = docDong(prompt);
        if (!s.empty()) {
            return s;
        }
        std::cout << "Loi nhap: Gia tri khong duoc de trong. Vui long nhap lai.\n";
    }
}

int nhapSoNguyen(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::string s = docDong(prompt);
        if (s.empty()) {
            std::cout << "Loi nhap: Khong duoc de trong. Vui long nhap so nguyen tu "
                      << minVal << " den " << maxVal << ".\n";
            continue;
        }
        try {
            std::size_t pos = 0;
            long long val = std::stoll(s, &pos, 10);
            if (pos != s.size()) {
                std::cout << "Loi nhap: Vui long chi nhap so nguyen hop le (khong chua chu hoac ky tu la).\n";
                continue;
            }
            if (val < minVal || val > maxVal) {
                std::cout << "Loi nhap: Gia tri ngoai pham vi (" << minVal << " .. " << maxVal
                          << "). Vui long nhap lai.\n";
                continue;
            }
            return static_cast<int>(val);
        } catch (const std::out_of_range&) {
            std::cout << "Loi nhap: So qua lon hoac qua nho. Vui long nhap lai.\n";
        } catch (const std::invalid_argument&) {
            std::cout << "Loi nhap: Khong phai so nguyen hop le. Vui long nhap lai.\n";
        }
    }
}

double nhapSoThuc(const std::string& prompt, double minVal, double maxVal) {
    while (true) {
        std::string s = docDong(prompt);
        if (s.empty()) {
            std::cout << "Loi nhap: Khong duoc de trong. Vui long nhap so hop le.\n";
            continue;
        }
        try {
            std::size_t pos = 0;
            double val = std::stod(s, &pos);
            if (pos != s.size() || !std::isfinite(val)) {
                std::cout << "Loi nhap: Vui long chi nhap so hop le (khong chua chu hoac ky tu la).\n";
                continue;
            }
            if (val < minVal || val > maxVal) {
                std::cout << "Loi nhap: Gia tri ngoai pham vi [" << minVal << " .. " << maxVal
                          << "]. Vui long nhap lai.\n";
                continue;
            }
            return val;
        } catch (const std::out_of_range&) {
            std::cout << "Loi nhap: Gia tri vuot gioi han cho phep. Vui long nhap lai.\n";
        } catch (const std::invalid_argument&) {
            std::cout << "Loi nhap: Khong phai so hop le. Vui long nhap lai.\n";
        }
    }
}

bool nhapCoKhong(const std::string& prompt) {
    while (true) {
        std::string s = toLowerAscii(docDong(prompt));
        if (s == "c" || s == "co" || s == "y" || s == "yes" || s == "1") {
            return true;
        }
        if (s == "k" || s == "khong" || s == "n" || s == "no" || s == "0") {
            return false;
        }
        std::cout << "Loi nhap: Vui long nhap 'c'/'y' (Co) hoac 'k'/'n' (Khong).\n";
    }
}

NgayThang nhapNgayThang(const std::string& prompt) {
    while (true) {
        std::string s = docDong(prompt);
        if (s.empty()) {
            std::cout << "Loi nhap: Ngay thang khong duoc de trong (dinh dang dd/mm/yyyy).\n";
            continue;
        }
        for (char& ch : s) {
            if (ch == '-') {
                ch = '/';
            }
        }
        std::istringstream iss(s);
        std::string p1, p2, p3;
        if (!std::getline(iss, p1, '/') || !std::getline(iss, p2, '/') || !std::getline(iss, p3)) {
            std::cout << "Loi nhap: Sai dinh dang. Vui long nhap theo dd/mm/yyyy (vi du 15/05/2026).\n";
            continue;
        }
        if (iss.peek() != std::char_traits<char>::eof()) {
            std::cout << "Loi nhap: Sai dinh dang ngay thang.\n";
            continue;
        }
        p1 = trim(p1);
        p2 = trim(p2);
        p3 = trim(p3);
        try {
            std::size_t i1 = 0, i2 = 0, i3 = 0;
            int d = std::stoi(p1, &i1);
            int m = std::stoi(p2, &i2);
            int y = std::stoi(p3, &i3);
            if (i1 != p1.size() || i2 != p2.size() || i3 != p3.size()) {
                std::cout << "Loi nhap: Ngay thang chi duoc chua chu so.\n";
                continue;
            }
            NgayThang nt{d, m, y};
            if (!nt.hopLe()) {
                std::cout << "Loi nhap: Ngay thang khong ton tai tren lich. Vui long nhap lai.\n";
                continue;
            }
            return nt;
        } catch (...) {
            std::cout << "Loi nhap: Ngay thang khong hop le (dinh dang dd/mm/yyyy).\n";
        }
    }
}

} // namespace InputUtils
