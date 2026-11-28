#ifndef SERVICE_XET_TUYEN_H
#define SERVICE_XET_TUYEN_H

#include "backend/common/DataStore.h"
#include <string>

using namespace std;

struct ThongKeTrungTuyen {
    int tongThiSinh;
    int soTrungTuyen;
    int soTruot;
    int trungNV1;
    int trungNV2;
    int trungNV3;
    int truotDiemLiet;
    int truotDiemSan;
    int truotDiemChuan;

    ThongKeTrungTuyen()
        : tongThiSinh(0), soTrungTuyen(0), soTruot(0),
          trungNV1(0), trungNV2(0), trungNV3(0),
          truotDiemLiet(0), truotDiemSan(0), truotDiemChuan(0) {}
};

struct ThongKeKhoaItem {
    string maKhoa;
    string tenKhoa;
    int soTrungTuyen;
    double diemTrungBinh;
    double diemCaoNhat;
    double diemThapNhat;
    Vector<ThiSinh> dsThuKhoaKhoa;

    ThongKeKhoaItem()
        : soTrungTuyen(0), diemTrungBinh(0.0), diemCaoNhat(0.0), diemThapNhat(0.0) {}
};

class XetTuyenService {
private:
    DataStore& store;

public:
    explicit XetTuyenService(DataStore& s) : store(s) {}

    bool chayThuatToanXetTuyenVaChotDiemChuan(int namTuyenSinh);
    bool tuDongXepLopSinhHoatDUT(int namTuyenSinh);
    string sinhMaSinhVienDUT(const string& maKhoaDUT, int nam, int stt) const;
    bool kiemTraDatDiemSanTheoNganh(int namTuyenSinh, double tongDiem, const Vector<string>& dsMaNganh, double& outMinDiemSan) const;
    bool kiemTraDatDiemSanThiSinh(const ThiSinh& ts, double& outMinDiemSan) const;

    Vector<ThiSinh> getDanhSachTrungTuyen(double diemChuan) const;
    Vector<ThiSinh> getDanhSachThuKhoa(int namTuyenSinh = 0) const;
    void tinhThongKePhoDiem(int& mucThap, int& mucTB, int& mucKha, int& mucCao, int& mucRatCao) const;
    ThongKeTrungTuyen tinhThongKeTrungTuyen(int namTuyenSinh) const;
    Vector<ThongKeKhoaItem> tinhThongKeTheoKhoa(int namTuyenSinh) const;
};

#endif // SERVICE_XET_TUYEN_H
