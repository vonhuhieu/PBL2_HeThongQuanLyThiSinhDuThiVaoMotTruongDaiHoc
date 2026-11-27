#ifndef ENTITY_KHOA_HOC_H
#define ENTITY_KHOA_HOC_H

#include <string>
#include "backend/config/Constants.h"

using namespace std;

struct KhoaHoc {
    int namTuyenSinh;       // PK: 2026, 2025...
    string tenKhoaHoc;     // Khoa 2026 (K26 - Dai hoc Chinh quy)
    string trangThai;      // DANG TUYEN SINH, DA KET THUC

    KhoaHoc() : namTuyenSinh(AdmissionConst::NAM_TUYEN_SINH_MAC_DINH),
                tenKhoaHoc(""), trangThai("DANG TUYEN SINH") {}
    KhoaHoc(int nam, const string& ten, const string& tt = "DANG TUYEN SINH")
        : namTuyenSinh(nam), tenKhoaHoc(ten), trangThai(tt) {}

    bool operator==(const KhoaHoc& other) const {
        return namTuyenSinh == other.namTuyenSinh;
    }
};

#endif // ENTITY_KHOA_HOC_H