#include "CongTyBaoHiem.h"
#include "InputUtils.h"
#include "MenuHandlers.h"

#include <iostream>

int main() {
    CongTyBaoHiem congTy("Cong ty Bao hiem Mo phong A3");

    try {
        while (true) {
            hienThiMenuChinh(congTy);
            int luaChon = InputUtils::nhapSoNguyen("Nhap lua chon cua ban (0-6): ", 0, 6);

            switch (luaChon) {
                case 1:
                    xuLyLapHopDong(congTy);
                    break;
                case 2:
                    xuLyChonCongThucPhi(congTy);
                    break;
                case 3:
                    xuLyNopYeuCauBoiThuong(congTy);
                    break;
                case 4:
                    xuLyXetDuyet(congTy);
                    break;
                case 5:
                    xuLyTraCuuHopDong(congTy);
                    break;
                case 6:
                    xuLyThongKe(congTy);
                    break;
                case 0:
                    std::cout << "Cam on ban da su dung chuong trinh. Tam biet!\n";
                    return 0;
            }
        }
    } catch (const InputEofException&) {
        std::cout << "\nKet thuc nhap lieu. Thoat chuong trinh an toan.\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Loi he thong khong mong muon: " << ex.what() << "\n";
        return 1;
    }
}
