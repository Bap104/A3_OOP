#include "HopDongFactory.h"

#include <stdexcept>

std::shared_ptr<HopDongBaoHiem> HopDongFactory::taoHopDong(
    const ThongTinTaoHopDong& info,
    const std::shared_ptr<KhachHang>& khachHang,
    const std::shared_ptr<CongThucPhi>& congThucPhi) {
    switch (info.loai) {
        case LoaiHopDong::NHAN_THO:
            return std::make_shared<BaoHiemNhanTho>(
                info.maHopDong,
                khachHang,
                congThucPhi,
                info.phiCoBan,
                info.soTienBaoHiem,
                info.ngayBatDau,
                info.thoiHanThang,
                info.nguoiThuHuong);

        case LoaiHopDong::SUC_KHOE:
            return std::make_shared<BaoHiemSucKhoe>(
                info.maHopDong,
                khachHang,
                congThucPhi,
                info.phiCoBan,
                info.soTienBaoHiem,
                info.ngayBatDau,
                info.thoiHanThang,
                info.nguoiThuHuong,
                info.tyLeChiTra);

        case LoaiHopDong::SUC_KHOE_CAO_CAP:
            return std::make_shared<BaoHiemSucKhoeCaoCap>(
                info.maHopDong,
                khachHang,
                congThucPhi,
                info.phiCoBan,
                info.soTienBaoHiem,
                info.ngayBatDau,
                info.thoiHanThang,
                info.nguoiThuHuong,
                info.baoLanhQuocTe,
                info.hanMucBoSungNgoaiTru);

        case LoaiHopDong::XE_CO_GIOI:
            return std::make_shared<BaoHiemXeCoGioi>(
                info.maHopDong,
                khachHang,
                congThucPhi,
                info.phiCoBan,
                info.soTienBaoHiem,
                info.ngayBatDau,
                info.thoiHanThang,
                info.bienSoXe,
                info.loaiXe,
                info.giaTriXe,
                info.mucKhauTru);
    }
    throw std::invalid_argument("Loai hop dong khong hop le.");
}

std::shared_ptr<CongThucPhi> HopDongFactory::taoCongThucPhi(LoaiCongThucPhi loai) {
    switch (loai) {
        case LoaiCongThucPhi::THEO_TUOI:
            return std::make_shared<CongThucTheoTuoi>();
        case LoaiCongThucPhi::THEO_NGHE_NGHIEP:
            return std::make_shared<CongThucTheoNgheNghiep>();
        case LoaiCongThucPhi::THEO_THOI_HAN:
            return std::make_shared<CongThucTheoThoiHan>();
    }
    throw std::invalid_argument("Loai cong thuc tinh phi khong hop le.");
}
