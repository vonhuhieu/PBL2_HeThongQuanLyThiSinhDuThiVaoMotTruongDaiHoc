#ifndef ENTITY_CAU_HINH_H
#define ENTITY_CAU_HINH_H

#include <string>

using namespace std;

struct CauHinh {
    string khoa;        // PK: namTuyenSinhHienHanh, siSoLopChuan, diemLiet, tenTruong...
    string giaTri;      // Gia tri tham so
    string moTa;        // Ghi chu nghiep vu

    CauHinh() : khoa(""), giaTri(""), moTa("") {}
    CauHinh(const string& k, const string& v, const string& desc = "")
        : khoa(k), giaTri(v), moTa(desc) {}

    bool operator==(const CauHinh& other) const {
        return khoa == other.khoa;
    }
};

#endif // ENTITY_CAU_HINH_H