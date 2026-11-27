#ifndef ENTITY_GIOI_TINH_H
#define ENTITY_GIOI_TINH_H

#include <string>

using namespace std;

struct GioiTinh {
    string maGioiTinh;
    string tenGioiTinh;
    string moTa;
    string ma;
    string ten;

    GioiTinh() : maGioiTinh(""), tenGioiTinh(""), moTa(""), ma(""), ten("") {}
    GioiTinh(const string& m, const string& t, const string& desc = "")
        : maGioiTinh(m), tenGioiTinh(t), moTa(desc), ma(m), ten(t) {}

    bool operator==(const GioiTinh& other) const {
        return (maGioiTinh == other.maGioiTinh) || (ma == other.ma);
    }
};

#endif // ENTITY_GIOI_TINH_H