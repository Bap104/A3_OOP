#include "HopDongFactory.h"
#include "BaoHiemNhanTho.h"
#include "BaoHiemSucKhoe.h"
#include "BaoHiemSucKhoeCaoCap.h"
#include "BaoHiemXeCoGioi.h"

#include <stdexcept>
#include <utility>

std::unique_ptr<HopDongBaoHiem> HopDongFactory::taoHopDong(const ThongTinTaoHopDong& info,
                                                           const KhachHang* khachHang,
                                                           std::unique_ptr<CongThucPhi> congThucPhi) {
    switch (info.loai) {
        case NHAN_THO:
            return std::make_unique<BaoHiemNhanTho>(
                info.maHopDong, khachHang, std::move(congThucPhi),
                info.phiCoBan, info.soTienBaoHiem,
                info.ngayBatDau, info.thoiHanThang,
                info.nguoiThuHuong);

        case SUC_KHOE:
            return std::make_unique<BaoHiemSucKhoe>(
                info.maHopDong, khachHang, std::move(congThucPhi),
                info.phiCoBan, info.soTienBaoHiem,
                info.ngayBatDau, info.thoiHanThang,
                info.nguoiThuHuong, info.tyLeChiTra);

        case SUC_KHOE_CAO_CAP:
            return std::make_unique<BaoHiemSucKhoeCaoCap>(
                info.maHopDong, khachHang, std::move(congThucPhi),
                info.phiCoBan, info.soTienBaoHiem,
                info.ngayBatDau, info.thoiHanThang,
                info.nguoiThuHuong, info.baoLanhQuocTe,
                info.hanMucBoSungNgoaiTru);

        case XE_CO_GIOI:
            return std::make_unique<BaoHiemXeCoGioi>(
                info.maHopDong, khachHang, std::move(congThucPhi),
                info.phiCoBan, info.soTienBaoHiem,
                info.ngayBatDau, info.thoiHanThang,
                info.bienSoXe, info.loaiXe,
                info.giaTriXe, info.mucKhauTru);
    }
    throw std::invalid_argument("Loai hop dong khong hop le.");
}

std::unique_ptr<CongThucPhi> HopDongFactory::taoCongThucPhi(LoaiCongThucPhi loai) {
    switch (loai) {
        case THEO_TUOI:
            return std::make_unique<CongThucTheoTuoi>();
        case THEO_NGHE_NGHIEP:
            return std::make_unique<CongThucTheoNgheNghiep>();
        case THEO_THOI_HAN:
            return std::make_unique<CongThucTheoThoiHan>();
    }
    throw std::invalid_argument("Loai cong thuc tinh phi khong hop le.");
}
