#ifndef SERVICE_KHOA_H
#define SERVICE_KHOA_H

#include "backend/common/DataStore.h"
#include <string>

using namespace std;

class KhoaService {
private:
    DataStore& store;

public:
    explicit KhoaService(DataStore& s) : store(s) {}

    int timViTri(const string& maKhoa) const;
    string layTen(const string& maKhoa) const;
    string layMaKhoaTheoChuanDUT(const string& maKhoa) const;

    bool them(const Khoa& k);
    bool capNhat(const Khoa& k);
    bool xoa(const string& maKhoa);
};

#endif // SERVICE_KHOA_H
