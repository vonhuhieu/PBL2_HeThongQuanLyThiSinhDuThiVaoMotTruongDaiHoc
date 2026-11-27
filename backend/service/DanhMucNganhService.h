#ifndef SERVICE_DANH_MUC_NGANH_H
#define SERVICE_DANH_MUC_NGANH_H

#include "backend/common/DataStore.h"
#include <string>

using namespace std;

class DanhMucNganhService {
private:
    DataStore& store;

public:
    explicit DanhMucNganhService(DataStore& s) : store(s) {}

    int timViTri(const string& maNganh) const;
    string layTen(const string& maNganh) const;
    string layTienToLop(const string& maNganh) const;
    string layMaKhoaCuaNganh(const string& maNganh) const;

    bool them(const DanhMucNganh& dmn);
    bool capNhat(const DanhMucNganh& dmn);
    bool xoa(const string& maNganh);
};

#endif // SERVICE_DANH_MUC_NGANH_H
