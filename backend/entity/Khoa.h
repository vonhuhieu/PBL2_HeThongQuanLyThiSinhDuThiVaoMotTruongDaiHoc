#ifndef ENTITY_KHOA_H
#define ENTITY_KHOA_H

#include <string>

using namespace std;

struct Khoa {
    string maKhoa;              // PK: CNTT, DIEN, DTVT, CKHI, HOA, XDDD
    string tenKhoa;             // Ten khoa dao tao
    string maKhoaTheoChuanDUT;  // 102, 105, 106, 101, 107, 109 (Dung cau tao Ma Sinh Vien)

    Khoa() : maKhoa(""), tenKhoa(""), maKhoaTheoChuanDUT("") {}
    Khoa(const string& mk, const string& tk, const string& mkDUT)
        : maKhoa(mk), tenKhoa(tk), maKhoaTheoChuanDUT(mkDUT) {}

    bool operator==(const Khoa& other) const {
        return maKhoa == other.maKhoa;
    }
};

#endif // ENTITY_KHOA_H