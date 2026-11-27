#ifndef ENTITY_TINH_THANH_H
#define ENTITY_TINH_THANH_H

#include <string>

using namespace std;

struct TinhThanh {
    string maTinh;
    string tenTinh;
    string loai;
    string ma;
    string ten;

    TinhThanh() : maTinh(""), tenTinh(""), loai("Tinh"), ma(""), ten("") {}
    TinhThanh(const string& m, const string& t, const string& l = "Tinh")
        : maTinh(m), tenTinh(t), loai(l), ma(m), ten(t) {}

    bool operator==(const TinhThanh& other) const {
        return (maTinh == other.maTinh) || (ma == other.ma);
    }
};

#endif // ENTITY_TINH_THANH_H