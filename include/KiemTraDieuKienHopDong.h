#ifndef KIEM_TRA_DIEU_KIEN_HOP_DONG_H
#define KIEM_TRA_DIEU_KIEN_HOP_DONG_H

#include "Common.h"
#include "HopDongBaoHiem.h"
#include "NgayThang.h"

#include <string>
#include <vector>

enum MaLyDoKhongDuDieuKien {
    HOP_DONG_KHONG_TON_TAI = 1,
    KHACH_HANG_KHONG_HOP_LE = 2,
    HOP_DONG_KHONG_HIEU_LUC = 3,
    NGAY_SU_KIEN_KHONG_HOP_LE = 4,
    NGOAI_THOI_HAN_HIEU_LUC = 5,
    SU_KIEN_KHONG_HOP_LE = 6,
    SU_KIEN_NGOAI_PHAM_VI = 7,
    HAN_MUC_KHONG_KHA_DUNG = 8
};

struct KetQuaKiemTraHopDong {
    bool duDieuKien = true;
    std::string maHopDong;
    LoaiHopDong loaiHopDong = NHAN_THO;
    bool coThongTinHopDong = false;
    NgayThang ngayBatDau;
    NgayThang ngayKetThuc;
    int soNgayConLai = 0;
    std::vector<MaLyDoKhongDuDieuKien> danhSachMaLoi;
    std::vector<std::string> chiTietLoi;

    void themLoi(MaLyDoKhongDuDieuKien ma, const std::string& moTa);
    bool coMaLoi(MaLyDoKhongDuDieuKien ma) const;
    std::string lyDoChinh() const;
    std::string tomTat() const;
};

// Lop kiem tra toan dien dieu kien hop dong va pham vi bao hiem truoc khi xet duyet
class KiemTraDieuKienHopDong {
public:
    static std::string tenMaLyDo(MaLyDoKhongDuDieuKien ma);

    static bool laSuKienThuocPhamVi(const HopDongBaoHiem* hopDong, LoaiSuKien loaiSuKien);
    static bool namTrongThoiHanHieuLuc(const HopDongBaoHiem* hopDong,
                                       const NgayThang& ngaySuKien);
    static int soNgayConLaiDenHetHan(const HopDongBaoHiem* hopDong,
                                     const NgayThang& ngaySuKien);

    // Kiem tra tat ca dieu kien va thu thap day du cac ly do khong dat (khong dung som)
    static KetQuaKiemTraHopDong kiemTra(const HopDongBaoHiem* hopDong,
                                        LoaiSuKien loaiSuKien,
                                        const NgayThang& ngaySuKien);

    static std::string moTaPhamViBaoHiem(const HopDongBaoHiem* hopDong);
};

#endif // KIEM_TRA_DIEU_KIEN_HOP_DONG_H
