#ifndef SERVICE_TINH_THANH_H
#define SERVICE_TINH_THANH_H

#include "backend/common/DataStore.h"
#include <string>

using namespace std;

class TinhThanhService {
private:
    DataStore& store;

public:
    explicit TinhThanhService(DataStore& s) : store(s) {}

    int timViTri(const string& maTinh) const;
    string layTen(const string& maHoacTen) const;
    string layMa(const string& tenHoacMa) const;
    bool kiemTraHopLe(const string& maHoacTen) const;

    bool them(const TinhThanh& tt);
    bool capNhat(const TinhThanh& tt);
    bool xoa(const string& ma);
};

#endif // SERVICE_TINH_THANH_H
