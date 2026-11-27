#ifndef SERVICE_GIOI_TINH_H
#define SERVICE_GIOI_TINH_H

#include "backend/common/DataStore.h"
#include <string>

using namespace std;

class GioiTinhService {
private:
    DataStore& store;

public:
    explicit GioiTinhService(DataStore& s) : store(s) {}

    int timViTri(const string& maGioiTinh) const;
    string layTen(const string& maHoacTen) const;
    string layMa(const string& tenHoacMa) const;
    bool kiemTraHopLe(const string& maHoacTen) const;

    bool them(const GioiTinh& gt);
    bool capNhat(const GioiTinh& gt);
    bool xoa(const string& ma);
};

#endif // SERVICE_GIOI_TINH_H
