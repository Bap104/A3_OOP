#include "MenuHandlers.h"
#include "InputUtils.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {

void inDuongKe(char ch = '-', int doDai = 64) {
    std::cout << std::string(static_cast<std::size_t>(doDai), ch) << "\n";
}

LoaiCongThucPhi chonLoaiCongThuc() {
    std::cout << "\nChon cong thuc tinh phi:\n"
              << "  1. Theo tuoi\n"
              << "  2. Theo muc rui ro nghe nghiep\n"
              << "  3. Theo thoi han hop dong\n";
    int chon = InputUtils::nhapSoNguyen("Lua chon (1-3): ", 1, 3);
    return static_cast<LoaiCongThucPhi>(chon);
}

LoaiSuKien chonLoaiSuKien() {
    std::cout << "\nChon loai su kien bao hiem:\n"
              << "  1. Tu vong\n"
              << "  2. Thuong tat vinh vien\n"
              << "  3. Nam vien dieu tri noi tru\n"
              << "  4. Phau thuat\n"
              << "  5. Dieu tri ngoai tru\n"
              << "  6. Tai nan giao thong\n"
              << "  7. Mat cap xe\n"
              << "  8. Thien tai gay hu hong xe\n";
    int chon = InputUtils::nhapSoNguyen("Lua chon su kien (1-8): ", 1, 8);
    return static_cast<LoaiSuKien>(chon);
}

std::shared_ptr<KhachHang> taoKhachHangMoiQuaInput(CongTyBaoHiem& congTy) {
    std::cout << "\n--- Nhap thong tin khach hang moi ---\n";
    std::string hoTen = InputUtils::nhapChuoiKhongRong("Ho ten khach hang: ");
    int tuoi = InputUtils::nhapSoNguyen("Tuoi (1-100): ", 1, 100);
    std::string ngheNghiep = InputUtils::nhapChuoiKhongRong("Nghe nghiep: ");
    std::cout << "Muc rui ro nghe nghiep:\n"
              << "  1. Thap (Van phong / Giao duc)\n"
              << "  2. Trung binh (Ky thuat / Dich vu)\n"
              << "  3. Cao (Xay dung / Ham mo / Van tai nang)\n";
    int mucRuiRo = InputUtils::nhapSoNguyen("Chon muc rui ro (1-3): ", 1, 3);
    std::string sdt = InputUtils::nhapChuoiKhongRong("So dien thoai: ");
    bool tienSuBenh = InputUtils::nhapCoKhong("Co tien su benh ly khong? (c/k): ");

    auto kh = congTy.taoKhachHang(hoTen, tuoi, ngheNghiep, mucRuiRo, sdt, tienSuBenh);
    std::cout << "-> Da tao khach hang: " << kh->moTaTomTat() << "\n";
    return kh;
}

std::shared_ptr<KhachHang> chonHoacTaoKhachHang(CongTyBaoHiem& congTy) {
    const auto& dsKH = congTy.getDanhSachKhachHang();
    if (dsKH.empty()) {
        return taoKhachHangMoiQuaInput(congTy);
    }

    std::cout << "\nChon khach hang:\n"
              << "  1. Tao khach hang moi\n"
              << "  2. Chon tu danh sach khach hang hien co (" << dsKH.size() << ")\n";
    int chon = InputUtils::nhapSoNguyen("Lua chon (1-2): ", 1, 2);
    if (chon == 1) {
        return taoKhachHangMoiQuaInput(congTy);
    }

    std::cout << "\nDanh sach khach hang:\n";
    for (const auto& kh : dsKH) {
        std::cout << "  - " << kh->moTaTomTat() << "\n";
    }
    while (true) {
        std::string maKH = InputUtils::nhapChuoiKhongRong("Nhap ma khach hang (hoac '0' de huy): ");
        if (maKH == "0") {
            return nullptr;
        }
        auto kh = congTy.timKhachHang(maKH);
        if (kh) {
            return kh;
        }
        std::cout << "Loi nghiep vu: Khong tim thay khach hang co ma '" << maKH << "'. Vui long thu lai.\n";
    }
}

void inDanhSachHopDongTomTat(const std::vector<std::shared_ptr<HopDongBaoHiem>>& ds) {
    std::cout << "\nDanh sach hop dong hien co:\n";
    for (const auto& hd : ds) {
        std::cout << "  - " << hd->getMaHopDong()
                  << " | " << tenLoaiHopDong(hd->loaiHopDong())
                  << " | KH: " << hd->getKhachHang()->getHoTen()
                  << " | Trang thai: " << tenTrangThaiHopDong(hd->getTrangThai())
                  << " | Phi: " << dinhDangTien(hd->tinhPhi()) << "\n";
    }
}

void inChiTietHopDongKemYeuCau(const CongTyBaoHiem& congTy,
                                const std::shared_ptr<HopDongBaoHiem>& hd) {
    inDuongKe();
    std::cout << hd->thongTinChiTiet() << "\n";
    auto dsYC = congTy.timYeuCauTheoHopDong(hd->getMaHopDong());
    if (!dsYC.empty()) {
        std::cout << "Cac yeu cau boi thuong lien quan (" << dsYC.size() << "):\n";
        for (const auto& yc : dsYC) {
            std::cout << "  * [" << yc->getMaYeuCau() << "] "
                      << tenLoaiSuKien(yc->getLoaiSuKien())
                      << " (" << yc->getNgaySuKien().toString() << ") - YC: "
                      << dinhDangTien(yc->getSoTienYeuCau())
                      << " -> " << tenTrangThaiYeuCau(yc->getTrangThai());
            if (yc->getTrangThai() == TrangThaiYeuCau::DA_DUYET) {
                std::cout << " (" << dinhDangTien(yc->getSoTienDuocDuyet()) << ")";
            } else if (yc->getTrangThai() == TrangThaiYeuCau::TU_CHOI) {
                std::cout << " (" << yc->getLyDoKetQua() << ")";
            }
            std::cout << "\n";
        }
    }
    inDuongKe();
}

} // namespace

void hienThiMenuChinh(const CongTyBaoHiem& congTy) {
    std::cout << "\n";
    inDuongKe('=');
    std::cout << "  " << congTy.getTenCongTy() << "\n"
              << "  (Mo phong hoc tap - he so mang tinh minh hoa)\n"
              << "  Cong thuc mac dinh: " << congTy.getCongThucMacDinh()->tenCongThuc() << "\n";
    inDuongKe('=');
    std::cout << "  1. Lap hop dong bao hiem\n"
              << "  2. Chon cong thuc tinh phi\n"
              << "  3. Nop yeu cau boi thuong\n"
              << "  4. Xet duyet yeu cau boi thuong\n"
              << "  5. Tra cuu hop dong\n"
              << "  6. Thong ke phi thu, tien chi\n"
              << "  0. Thoat\n";
    inDuongKe('-');
}

void xuLyLapHopDong(CongTyBaoHiem& congTy) {
    std::cout << "\n=== 1. LAP HOP DONG BAO HIEM ===\n";
    std::cout << "Chon loai bao hiem:\n"
              << "  1. Bao hiem Nhan tho\n"
              << "  2. Bao hiem Suc khoe\n"
              << "  3. Bao hiem Suc khoe Cao cap\n"
              << "  4. Bao hiem Xe co gioi\n"
              << "  0. Quay lai menu chinh\n";
    int chonLoai = InputUtils::nhapSoNguyen("Lua chon (0-4): ", 0, 4);
    if (chonLoai == 0) {
        return;
    }

    auto kh = chonHoacTaoKhachHang(congTy);
    if (!kh) {
        std::cout << "Da huy lap hop dong.\n";
        return;
    }

    ThongTinTaoHopDong info;
    info.loai = static_cast<LoaiHopDong>(chonLoai);
    info.phiCoBan = InputUtils::nhapSoThuc(
        "Nhap phi co ban hang nam (VND, > 0): ", 1000.0, 1e11);
    info.soTienBaoHiem = InputUtils::nhapSoThuc(
        "Nhap so tien bao hiem / han muc goc (VND, > 0): ", 10000.0, 1e13);
    info.ngayBatDau = InputUtils::nhapNgayThang(
        "Nhap ngay bat dau hieu luc (dd/mm/yyyy): ");
    info.thoiHanThang = InputUtils::nhapSoNguyen(
        "Nhap thoi han hop dong (so thang, 1-360): ", 1, 360);

    if (info.loai == LoaiHopDong::XE_CO_GIOI) {
        info.bienSoXe = InputUtils::nhapChuoiKhongRong("Nhap bien so xe (VD: 51A-12345): ");
        std::cout << "Chon loai xe:\n"
                  << "  1. Xe may\n"
                  << "  2. O to con\n"
                  << "  3. Xe tai\n";
        int loaiXeIdx = InputUtils::nhapSoNguyen("Lua chon loai xe (1-3): ", 1, 3);
        if (loaiXeIdx == 1) info.loaiXe = "Xe may";
        else if (loaiXeIdx == 2) info.loaiXe = "O to con";
        else info.loaiXe = "Xe tai";

        info.giaTriXe = InputUtils::nhapSoThuc("Nhap gia tri xe (VND): ", 100000.0, 1e13);
        info.mucKhauTru = InputUtils::nhapSoThuc(
            "Nhap muc khau tru moi vu (VND, >= 0): ", 0.0, info.giaTriXe);
    } else {
        info.nguoiThuHuong = InputUtils::nhapChuoiKhongRong("Nhap ho ten nguoi thu huong: ");
        if (info.loai == LoaiHopDong::SUC_KHOE) {
            int phanTram = InputUtils::nhapSoNguyen(
                "Nhap ty le chi tra y te (%, 10-100, mac dinh 80): ", 10, 100);
            info.tyLeChiTra = static_cast<double>(phanTram) / 100.0;
        } else if (info.loai == LoaiHopDong::SUC_KHOE_CAO_CAP) {
            info.baoLanhQuocTe = InputUtils::nhapCoKhong("Dang ky bao lanh vien phi quoc te? (c/k): ");
            info.hanMucBoSungNgoaiTru = InputUtils::nhapSoThuc(
                "Nhap han muc bo sung ngoai tru (VND, >= 0): ", 0.0, 1e12);
        }
    }

    LoaiCongThucPhi loaiCongThuc = congTy.getCongThucMacDinh()->loaiCongThuc();
    std::cout << "Cong thuc tinh phi hien tai: "
              << congTy.getCongThucMacDinh()->tenCongThuc() << "\n";
    if (InputUtils::nhapCoKhong("Ban co muon chon cong thuc tinh phi khac cho hop dong nay? (c/k): ")) {
        loaiCongThuc = chonLoaiCongThuc();
    }

    try {
        auto hd = congTy.lapHopDong(info, kh, loaiCongThuc);
        std::cout << "\n-> Lap hop dong thanh cong!\n";
        inDuongKe();
        std::cout << hd->thongTinChiTiet() << "\n";
        inDuongKe();
    } catch (const std::exception& ex) {
        std::cout << "Loi nghiep vu khi lap hop dong: " << ex.what() << "\n";
    }
}

void xuLyChonCongThucPhi(CongTyBaoHiem& congTy) {
    std::cout << "\n=== 2. CHON CONG THUC TINH PHI ===\n";
    std::cout << "Cong thuc mac dinh hien tai: "
              << congTy.getCongThucMacDinh()->tenCongThuc() << "\n"
              << "Mo ta: " << congTy.getCongThucMacDinh()->moTaCongThuc() << "\n\n"
              << "  1. Doi cong thuc mac dinh cho hop dong moi\n"
              << "  2. Doi cong thuc va tinh lai phi cho mot hop dong hien co\n"
              << "  0. Quay lai menu chinh\n";

    int chon = InputUtils::nhapSoNguyen("Lua chon (0-2): ", 0, 2);
    if (chon == 0) {
        return;
    }

    if (chon == 1) {
        LoaiCongThucPhi loai = chonLoaiCongThuc();
        congTy.doiCongThucMacDinh(loai);
        std::cout << "-> Da cap nhat cong thuc mac dinh: "
                  << congTy.getCongThucMacDinh()->tenCongThuc() << "\n"
                  << "   " << congTy.getCongThucMacDinh()->moTaCongThuc() << "\n";
        return;
    }

    const auto& dsHD = congTy.getDanhSachHopDong();
    if (dsHD.empty()) {
        std::cout << "Loi nghiep vu: Chua co hop dong nao trong he thong.\n";
        return;
    }
    inDanhSachHopDongTomTat(dsHD);

    std::string maHD = InputUtils::nhapChuoiKhongRong("Nhap ma hop dong can doi cong thuc: ");
    auto hd = congTy.timHopDongTheoMa(maHD);
    if (!hd) {
        std::cout << "Loi nghiep vu: Khong tim thay hop dong co ma '" << maHD << "'.\n";
        return;
    }

    double phiCu = hd->tinhPhi();
    LoaiCongThucPhi loai = chonLoaiCongThuc();
    try {
        double phiMoi = congTy.doiCongThucChoHopDong(maHD, loai);
        std::cout << "-> Da doi cong thuc cho hop dong " << hd->getMaHopDong() << "!\n"
                  << "   Cong thuc moi: " << hd->getCongThucPhi()->tenCongThuc() << "\n"
                  << "   Phi cu       : " << dinhDangTien(phiCu) << "\n"
                  << "   Phi moi      : " << dinhDangTien(phiMoi) << "\n";
    } catch (const std::exception& ex) {
        std::cout << "Loi nghiep vu: " << ex.what() << "\n";
    }
}

void xuLyNopYeuCauBoiThuong(CongTyBaoHiem& congTy) {
    std::cout << "\n=== 3. NOP YEU CAU BOI THUONG ===\n";
    const auto& dsHD = congTy.getDanhSachHopDong();
    if (dsHD.empty()) {
        std::cout << "Loi nghiep vu: Chua co hop dong nao trong he thong de nop yeu cau.\n";
        return;
    }
    inDanhSachHopDongTomTat(dsHD);

    std::string maHD = InputUtils::nhapChuoiKhongRong("Nhap ma hop dong (hoac '0' de quay lai): ");
    if (maHD == "0") {
        return;
    }

    auto hd = congTy.timHopDongTheoMa(maHD);
    if (!hd) {
        std::cout << "Loi nghiep vu: Khong tim thay hop dong co ma '" << maHD << "'.\n";
        return;
    }

    LoaiSuKien suKien = chonLoaiSuKien();
    NgayThang ngaySuKien = InputUtils::nhapNgayThang("Nhap ngay xay ra su kien (dd/mm/yyyy): ");
    double soTienYC = InputUtils::nhapSoThuc(
        "Nhap so tien yeu cau boi thuong (VND, > 0): ", 1000.0, 1e13);
    std::string moTa = InputUtils::docDong("Nhap mo ta ngan ve su kien (co the bo trong): ");

    try {
        auto yc = congTy.nopYeuCauBoiThuong(hd->getMaHopDong(), suKien, ngaySuKien, soTienYC, moTa);
        std::cout << "\n-> Da tiep nhan yeu cau boi thuong (cho xet duyet)!\n";
        inDuongKe();
        std::cout << yc->thongTinChiTiet() << "\n";
        inDuongKe();
    } catch (const std::exception& ex) {
        std::cout << "Loi nghiep vu: " << ex.what() << "\n";
    }
}

void xuLyXetDuyet(CongTyBaoHiem& congTy) {
    std::cout << "\n=== 4. XET DUYET YEU CAU BOI THUONG ===\n";
    auto dsCho = congTy.getDanhSachYeuCauChoDuyet();
    if (dsCho.empty()) {
        std::cout << "Thong bao: Hien khong co yeu cau boi thuong nao dang cho xet duyet.\n";
        return;
    }

    std::cout << "Danh sach yeu cau cho xet duyet (" << dsCho.size() << "):\n";
    for (const auto& yc : dsCho) {
        std::cout << "  - " << yc->getMaYeuCau()
                  << " | HD: " << yc->getMaHopDong()
                  << " | Su kien: " << tenLoaiSuKien(yc->getLoaiSuKien())
                  << " | Ngay: " << yc->getNgaySuKien().toString()
                  << " | Tien YC: " << dinhDangTien(yc->getSoTienYeuCau()) << "\n";
    }

    std::cout << "\nChon thao tac:\n"
              << "  1. Xet duyet mot yeu cau theo ma\n"
              << "  2. Xet duyet tat ca yeu cau dang cho\n"
              << "  0. Quay lai menu chinh\n";
    int chon = InputUtils::nhapSoNguyen("Lua chon (0-2): ", 0, 2);
    if (chon == 0) {
        return;
    }

    if (chon == 1) {
        std::string maYC = InputUtils::nhapChuoiKhongRong("Nhap ma yeu cau can xet duyet: ");
        try {
            auto yc = congTy.xetDuyetYeuCau(maYC);
            std::cout << "\n-> Ket qua xet duyet:\n";
            inDuongKe();
            std::cout << yc->thongTinChiTiet() << "\n";
            inDuongKe();
        } catch (const std::exception& ex) {
            std::cout << "Loi nghiep vu: " << ex.what() << "\n";
        }
        return;
    }

    auto daXuLy = congTy.xetDuyetTatCaChoDuyet();
    std::cout << "\n-> Da xet duyet " << daXuLy.size() << " yeu cau:\n";
    for (const auto& yc : daXuLy) {
        inDuongKe();
        std::cout << yc->thongTinChiTiet() << "\n";
    }
    inDuongKe();
}

void xuLyTraCuuHopDong(const CongTyBaoHiem& congTy) {
    std::cout << "\n=== 5. TRA CUU HOP DONG ===\n";
    const auto& dsHD = congTy.getDanhSachHopDong();
    if (dsHD.empty()) {
        std::cout << "Thong bao: Chua co hop dong nao trong he thong.\n";
        return;
    }

    std::cout << "Chon hinh thuc tra cuu:\n"
              << "  1. Tra cuu theo ma hop dong\n"
              << "  2. Tra cuu theo ma hoac ten khach hang\n"
              << "  3. Hien thi tat ca hop dong\n"
              << "  0. Quay lai menu chinh\n";
    int chon = InputUtils::nhapSoNguyen("Lua chon (0-3): ", 0, 3);
    if (chon == 0) {
        return;
    }

    if (chon == 1) {
        std::string maHD = InputUtils::nhapChuoiKhongRong("Nhap ma hop dong can tim: ");
        auto hd = congTy.timHopDongTheoMa(maHD);
        if (!hd) {
            std::cout << "Thong bao: Khong tim thay hop dong co ma '" << maHD << "'.\n";
            return;
        }
        inChiTietHopDongKemYeuCau(congTy, hd);
        return;
    }

    if (chon == 2) {
        std::string tuKhoa = InputUtils::nhapChuoiKhongRong("Nhap ma KH hoac ten khach hang: ");
        auto ketQua = congTy.traCuuHopDongTheoKhachHang(tuKhoa);
        if (ketQua.empty()) {
            std::cout << "Thong bao: Khong tim thay hop dong phu hop voi '" << tuKhoa << "'.\n";
            return;
        }
        std::cout << "Tim thay " << ketQua.size() << " hop dong:\n";
        for (const auto& hd : ketQua) {
            inChiTietHopDongKemYeuCau(congTy, hd);
        }
        return;
    }

    std::cout << "Tong so hop dong: " << dsHD.size() << "\n";
    for (const auto& hd : dsHD) {
        inChiTietHopDongKemYeuCau(congTy, hd);
    }
}

void xuLyThongKe(const CongTyBaoHiem& congTy) {
    std::cout << "\n=== 6. THONG KE PHI THU & TIEN CHI ===\n";
    ThongKeTaiChinh tk = congTy.thongKeTaiChinh();

    inDuongKe();
    std::cout << "Tong so hop dong         : " << tk.tongHopDong
              << " (Hieu luc: " << tk.hopDongHieuLuc
              << ", Het han/Huy: " << tk.hopDongHetHanHoacHuy << ")\n";
    std::cout << "Chi tiet theo loai bao hiem:\n";
    for (const auto& muc : tk.theoLoai) {
        std::cout << "  - " << std::left << std::setw(26) << tenLoaiHopDong(muc.loai)
                  << ": " << std::right << std::setw(3) << muc.soLuong << " HD"
                  << " | Phi thu: " << dinhDangTien(muc.tongPhi) << "\n";
    }
    inDuongKe();
    std::cout << "Tong yeu cau boi thuong  : " << tk.tongYeuCau
              << " (Cho duyet: " << tk.yeuCauChoDuyet
              << ", Da duyet: " << tk.yeuCauDaDuyet
              << ", Tu choi: " << tk.yeuCauTuChoi << ")\n";
    std::cout << "Tong phi bao hiem thu    : " << dinhDangTien(tk.tongPhiThu) << "\n";
    std::cout << "Tong tien boi thuong chi : " << dinhDangTien(tk.tongTienChi) << "\n";
    std::cout << "Chenh lech (Thu - Chi)   : " << dinhDangTien(tk.chenhLechThuChi) << "\n";
    std::cout << std::fixed << std::setprecision(2)
              << "Ty le boi thuong (Chi/Thu): " << tk.tyLeBoiThuongPhanTram << "%\n";
    inDuongKe();
    std::cout << "Luu y: Day la mo phong hoc tap, khong phai tu van bao hiem.\n";
}
