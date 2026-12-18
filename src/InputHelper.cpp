#include "InputHelper.h"
#include "Common.h"

#include <cmath>
#include <iostream>
#include <sstream>

LoiKetThucNhap::LoiKetThucNhap()
    : std::runtime_error("Ket thuc luong nhap (EOF).") {}

std::string docDong(const std::string& loiNhac) {
    std::cout << loiNhac;
    std::string dong;
    if (!std::getline(std::cin, dong)) {
        // Neu het luong nhap (EOF), nem ngoai le de thoat an toan, tranh lap vo han
        throw LoiKetThucNhap();
    }
    return xoaKhoangTrang(dong);
}

std::string nhapChuoiKhongRong(const std::string& loiNhac) {
    while (true) {
        std::string s = docDong(loiNhac);
        if (!s.empty()) {
            return s;
        }
        std::cout << "Loi nhap: Khong duoc de trong. Vui long nhap lai.\n";
    }
}

bool docSoNguyenTuChuoi(const std::string& s, int& ketQua) {
    std::istringstream iss(s);
    char kyTuDu = '\0';
    if (!(iss >> ketQua) || (iss >> kyTuDu)) {
        return false;
    }
    return true;
}

bool docSoThucTuChuoi(const std::string& s, double& ketQua) {
    std::istringstream iss(s);
    char kyTuDu = '\0';
    if (!(iss >> ketQua) || (iss >> kyTuDu)) {
        return false;
    }
    return std::isfinite(ketQua);
}

int nhapSoNguyen(const std::string& loiNhac, int minVal, int maxVal) {
    while (true) {
        std::string s = docDong(loiNhac);
        if (s.empty()) {
            std::cout << "Loi nhap: Khong duoc de trong. Hay nhap so tu "
                      << minVal << " den " << maxVal << ".\n";
            continue;
        }
        int giaTri = 0;
        if (!docSoNguyenTuChuoi(s, giaTri)) {
            std::cout << "Loi nhap: Vui long chi nhap so nguyen hop le (khong nhap chu hoac ky tu la).\n";
            continue;
        }
        if (giaTri < minVal || giaTri > maxVal) {
            std::cout << "Loi nhap: So phai nam trong khoang " << minVal
                      << " den " << maxVal << ". Vui long nhap lai.\n";
            continue;
        }
        return giaTri;
    }
}

double nhapSoThuc(const std::string& loiNhac, double minVal, double maxVal) {
    while (true) {
        std::string s = docDong(loiNhac);
        if (s.empty()) {
            std::cout << "Loi nhap: Khong duoc de trong. Vui long nhap so hop le.\n";
            continue;
        }
        double giaTri = 0.0;
        if (!docSoThucTuChuoi(s, giaTri)) {
            std::cout << "Loi nhap: Vui long chi nhap so hop le (khong nhap chu hoac ky tu la).\n";
            continue;
        }
        if (!(giaTri >= minVal && giaTri <= maxVal)) {
            std::cout << "Loi nhap: Gia tri ngoai pham vi cho phep [" << minVal
                      << " .. " << maxVal << "]. Vui long nhap lai.\n";
            continue;
        }
        return giaTri;
    }
}

bool nhapCoKhong(const std::string& loiNhac) {
    while (true) {
        std::string s = chuyenChuThuong(docDong(loiNhac));
        if (s == "c" || s == "co" || s == "y" || s == "yes" || s == "1") {
            return true;
        }
        if (s == "k" || s == "khong" || s == "n" || s == "no" || s == "0") {
            return false;
        }
        std::cout << "Loi nhap: Vui long nhap 'c' (Co) hoac 'k' (Khong).\n";
    }
}

NgayThang nhapNgayThang(const std::string& loiNhac) {
    while (true) {
        std::string s = docDong(loiNhac);
        if (s.empty()) {
            std::cout << "Loi nhap: Ngay thang khong duoc de trong (dd/mm/yyyy).\n";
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
            std::cout << "Loi nhap: Sai dinh dang. Hay nhap dd/mm/yyyy (VD: 15/05/2026).\n";
            continue;
        }
        int d = 0, m = 0, y = 0;
        if (!docSoNguyenTuChuoi(xoaKhoangTrang(p1), d) ||
            !docSoNguyenTuChuoi(xoaKhoangTrang(p2), m) ||
            !docSoNguyenTuChuoi(xoaKhoangTrang(p3), y)) {
            std::cout << "Loi nhap: Ngay, thang, nam phai la so nguyen.\n";
            continue;
        }
        NgayThang nt(d, m, y);
        if (!nt.hopLe()) {
            std::cout << "Loi nhap: Ngay thang khong ton tai tren lich. Vui long nhap lai.\n";
            continue;
        }
        return nt;
    }
}
