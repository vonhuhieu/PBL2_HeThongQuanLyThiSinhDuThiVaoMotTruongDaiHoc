#ifndef SERVICE_NGUYEN_VONG_H
#define SERVICE_NGUYEN_VONG_H

#include "backend/common/DataStore.h"
#include "backend/entity/NguyenVong.h"
#include <string>

using namespace std;

class NguyenVongService {
private:
    DataStore& store;

public:
    explicit NguyenVongService(DataStore& s) : store(s) {}

    void docTatCaTuMySQL();
    bool capNhatChoThiSinh(const string& sbd, const Vector<NguyenVong>& dsNV);
    Vector<NguyenVong> layCuaThiSinh(const string& sbd) const;
};

#endif // SERVICE_NGUYEN_VONG_H
