#ifndef MENU_H
#define MENU_H

#include "CongTyBaoHiem.h"

void hienThiMenuChinh(const CongTyBaoHiem& congTy);

void xuLyLapHopDong(CongTyBaoHiem& congTy);
void xuLyChonCongThucPhi(CongTyBaoHiem& congTy);
void xuLyNopYeuCauBoiThuong(CongTyBaoHiem& congTy);
void xuLyXetDuyet(CongTyBaoHiem& congTy);
void xuLyTraCuuHopDong(CongTyBaoHiem& congTy);
void xuLyThongKe(const CongTyBaoHiem& congTy);

int chayChuongTrinh(CongTyBaoHiem& congTy);

#endif // MENU_H
