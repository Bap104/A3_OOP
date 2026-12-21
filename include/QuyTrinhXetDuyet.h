#ifndef QUY_TRINH_XET_DUYET_H
#define QUY_TRINH_XET_DUYET_H

#include "CongTyBaoHiem.h"

#include <string>
#include <vector>

enum HanhDongXetDuyet {
    CHAP_THUAN_TOAN_BO = 1,
    CHAP_THUAN_MOT_PHAN = 2,
    TU_CHOI_YEU_CAU = 3,
    KHONG_XU_LY = 4
};

struct KetQuaXetDuyet {
    std::string maYeuCau;
    std::string maHopDong;
    bool thanhCong = false;
    bool daCapNhatTrangThai = false;
    HanhDongXetDuyet hanhDong = KHONG_XU_LY;
    double soTienYeuCau = 0.0;
    double soTienDuocDuyet = 0.0;
    double hanMucConLaiTruocDuyet = 0.0;
    std::string ghiChu;

    std::string tomTat() const;
};

struct TongKetXetDuyetLo {
    int tongXemXet = 0;
    int soChapThuanToanBo = 0;
    int soChapThuanMotPhan = 0;
    int soTuChoi = 0;
    int soBoQua = 0;
    double tongTienDaDuyet = 0.0;
    std::vector<KetQuaXetDuyet> chiTiet;
};

// Lop dieu phoi quy trinh xet duyet, chap thuan va tu choi yeu cau boi thuong
class QuyTrinhXetDuyet {
private:
    static double tinhTongDaDuyetCuaHopDong(const CongTyBaoHiem& congTy,
                                            const std::string& maHD);
    static KetQuaXetDuyet danhGiaNoiBo(const CongTyBaoHiem& congTy,
                                       const YeuCauBoiThuong* yc);

public:
    static std::string tenHanhDong(HanhDongXetDuyet hanhDong);

    // Danh gia truoc khi duyet (khong thay doi trang thai yeu cau)
    static KetQuaXetDuyet danhGiaTruocXetDuyet(const CongTyBaoHiem& congTy,
                                               const std::string& maYC);

    // Xet duyet tu dong dua tren tinh hop le du lieu, dieu kien hop dong va han muc con lai
    static KetQuaXetDuyet xetDuyetTuDong(CongTyBaoHiem& congTy,
                                         const std::string& maYC);

    // Chap thuan thu cong (kiem tra han muc con lai va khong vuot qua so tien yeu cau)
    static KetQuaXetDuyet chapThuanThuCong(CongTyBaoHiem& congTy,
                                           const std::string& maYC,
                                           double soTienDeXuat,
                                           const std::string& ghiChu);

    // Tu choi thu cong (bat buoc nhap ly do khong rong)
    static KetQuaXetDuyet tuChoiThuCong(CongTyBaoHiem& congTy,
                                        const std::string& maYC,
                                        const std::string& lyDo);

    // Xet duyet theo lo toan bo yeu cau dang cho
    static TongKetXetDuyetLo xetDuyetLoChoDuyet(CongTyBaoHiem& congTy);
};

#endif // QUY_TRINH_XET_DUYET_H
