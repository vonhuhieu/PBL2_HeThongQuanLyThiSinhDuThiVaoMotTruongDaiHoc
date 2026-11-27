#ifndef ENTITY_DANH_MUC_NGANH_H
#define ENTITY_DANH_MUC_NGANH_H

#include <string>

using namespace std;

struct DanhMucNganh {
    string maNganh;     // PK: 7480201B, 7480201...
    string tenNganh;    // Ten nganh dao tao
    string maKhoa;      // FK -> khoa.maKhoa
    string tienToLop;   // TCLC_KHDL, T_DT, TDH, VM...

    DanhMucNganh() : maNganh(""), tenNganh(""), maKhoa(""), tienToLop("") {}
    DanhMucNganh(const string& mn, const string& tn, const string& mk, const string& ttl)
        : maNganh(mn), tenNganh(tn), maKhoa(mk), tienToLop(ttl) {}

    bool operator==(const DanhMucNganh& other) const {
        return maNganh == other.maNganh;
    }
};

#endif // ENTITY_DANH_MUC_NGANH_H