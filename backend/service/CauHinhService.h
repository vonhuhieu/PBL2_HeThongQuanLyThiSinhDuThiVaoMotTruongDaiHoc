#ifndef SERVICE_CAU_HINH_H
#define SERVICE_CAU_HINH_H

#include "backend/common/DataStore.h"
#include <string>

using namespace std;

class CauHinhService {
private:
    DataStore& store;

public:
    explicit CauHinhService(DataStore& s) : store(s) {}

    void docCauHinhTuMySQL();
    void luuCauHinhLenMySQL();

    int    getNamTuyenSinhHienHanh() const;
    void   setNamTuyenSinhHienHanh(int nam);
    int    getSiSoLopChuan() const;
    void   setSiSoLopChuan(int siSo);
    double getDiemChuan() const;
    void   setDiemChuan(double dc);
    double getDiemLiet() const;
    void   setDiemLiet(double dl);
    double getDiemSanMacDinh() const;
    void   setDiemSanMacDinh(double ds);
    string getTenTruong() const;
    void   setTenTruong(const string& truong);
};

#endif // SERVICE_CAU_HINH_H
