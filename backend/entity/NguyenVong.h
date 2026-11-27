#ifndef ENTITY_NGUYEN_VONG_H
#define ENTITY_NGUYEN_VONG_H

#include <string>
#include "backend/config/Constants.h"

using namespace std;

struct NguyenVong {
    int id;                 // PK tu tang (0 neu tao moi)
    string soBaoDanh;       // FK -> thisinh.soBaoDanh
    int thuTuNV;            // 1: NV1, 2: NV2, 3: NV3
    string maNganh;         // FK -> danh_muc_nganh.maNganh
    string trangThai;       // AdmissionConst::TT_NV_DANG_XET, TT_NV_TRUNG_TUYEN, TT_NV_KHONG_TRUNG

    NguyenVong() : id(0), soBaoDanh(""), thuTuNV(1), maNganh(""),
                   trangThai(AdmissionConst::TT_NV_DANG_XET) {}
    NguyenVong(int nvId, const string& sbd, int thuTu, const string& mn,
               const string& tt = AdmissionConst::TT_NV_DANG_XET)
        : id(nvId), soBaoDanh(sbd), thuTuNV(thuTu), maNganh(mn), trangThai(tt) {}

    bool operator==(const NguyenVong& other) const {
        return (id != 0 && id == other.id) ||
               (soBaoDanh == other.soBaoDanh && thuTuNV == other.thuTuNV);
    }
};

#endif // ENTITY_NGUYEN_VONG_H