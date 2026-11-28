#ifndef SERVICE_NGANH_THEO_KHOA_HOC_H
#define SERVICE_NGANH_THEO_KHOA_HOC_H

#include "backend/common/DataStore.h"
#include <string>

using namespace std;

class NganhTheoKhoaHocService {
private:
    DataStore& store;

public:
    explicit NganhTheoKhoaHocService(DataStore& s) : store(s) {}

    int    timViTri(int nam, const string& maNganh) const;
    int    layChiTieu(int nam, const string& maNganh) const;
    int    laySoLop(int nam, const string& maNganh) const;
    double layDiemChuan(int nam, const string& maNganh) const;
    double layDiemSan(int nam, const string& maNganh) const;

    bool them(const NganhTheoKhoaHoc& ntk);
    bool capNhatChiTieu(int nam, const string& maNganh, int chiTieuMoi);
    bool capNhatChiTieuSoLopVaDiemSan(int nam, const string& maNganh, int chiTieuMoi, int soLopMoi, double diemSanMoi);
    bool capNhatChiTieuVaDiemSan(int nam, const string& maNganh, int chiTieuMoi, double diemSanMoi);
    bool xoa(int nam, const string& maNganh);
};

#endif // SERVICE_NGANH_THEO_KHOA_HOC_H
