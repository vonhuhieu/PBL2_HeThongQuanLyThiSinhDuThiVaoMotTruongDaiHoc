#ifndef ENTITY_NGANH_THEO_KHOA_HOC_H
#define ENTITY_NGANH_THEO_KHOA_HOC_H

#include <string>
#include "backend/config/Constants.h"

using namespace std;

struct NganhTheoKhoaHoc {
    int namTuyenSinh;       // PK, FK -> khoa_hoc.namTuyenSinh
    string maNganh;         // PK, FK -> danh_muc_nganh.maNganh
    int chiTieu;            // Chi tieu tuyen sinh (cho phep nhap dong tren UI)
    int soLop;              // So luong lop sinh hoat dong cua nganh
    double diemChuanChot;   // Diem chuan chinh thuc sau khi chay thuat toan loc chi tieu
    double diemSanToiThieu; // Diem san nhan ho so (mac dinh 15.00)

    NganhTheoKhoaHoc()
        : namTuyenSinh(AdmissionConst::NAM_TUYEN_SINH_MAC_DINH),
          maNganh(""), chiTieu(60), soLop(2), diemChuanChot(0.0),
          diemSanToiThieu(AdmissionConst::DIEM_SAN_MAC_DINH) {}

    NganhTheoKhoaHoc(int nam, const string& mn, int ct, int sl, double dChuan = 0.0, double dSan = AdmissionConst::DIEM_SAN_MAC_DINH)
        : namTuyenSinh(nam), maNganh(mn), chiTieu(ct), soLop(sl > 0 ? sl : 1), diemChuanChot(dChuan), diemSanToiThieu(dSan) {}

    NganhTheoKhoaHoc(int nam, const string& mn, int ct, double dChuan, double dSan)
        : namTuyenSinh(nam), maNganh(mn), chiTieu(ct), soLop(1), diemChuanChot(dChuan), diemSanToiThieu(dSan) {}

    bool operator==(const NganhTheoKhoaHoc& other) const {
        return namTuyenSinh == other.namTuyenSinh && maNganh == other.maNganh;
    }
};

#endif // ENTITY_NGANH_THEO_KHOA_HOC_H