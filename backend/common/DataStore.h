#ifndef COMMON_DATA_STORE_H
#define COMMON_DATA_STORE_H

#include "backend/common/Vector.h"
#include "backend/config/Constants.h"
#include "backend/config/MySQLConnector.h"
#include "backend/entity/ThiSinh.h"
#include "backend/entity/TinhThanh.h"
#include "backend/entity/GioiTinh.h"
#include "backend/entity/Khoa.h"
#include "backend/entity/DanhMucNganh.h"
#include "backend/entity/KhoaHoc.h"
#include "backend/entity/NganhTheoKhoaHoc.h"
#include <string>

using namespace std;

/**
 * @brief Nguồn dữ liệu dùng chung trong bộ nhớ & kết nối MySQL cho toàn bộ tầng Service
 */
struct DataStore {
    Vector<ThiSinh>          dsThiSinh;
    Vector<TinhThanh>        dsTinhThanh;
    Vector<GioiTinh>         dsGioiTinh;
    Vector<Khoa>             dsKhoa;
    Vector<DanhMucNganh>     dsDanhMucNganh;
    Vector<KhoaHoc>          dsKhoaHoc;
    Vector<NganhTheoKhoaHoc> dsNganhTheoKhoaHoc;

    MySQLConnector db;

    int    namTuyenSinhHienHanh;
    int    siSoLopChuan;
    double diemChuanHienTai;
    double diemLietHienTai;
    double diemSanMacDinh;
    string tenTruong;

    DataStore()
        : namTuyenSinhHienHanh(AdmissionConst::NAM_TUYEN_SINH_MAC_DINH),
          siSoLopChuan(AdmissionConst::SI_SO_LOP_CHUAN),
          diemChuanHienTai(AdmissionConst::DIEM_CHUAN_MAC_DINH),
          diemLietHienTai(AdmissionConst::DIEM_LIET),
          diemSanMacDinh(AdmissionConst::DIEM_SAN_MAC_DINH),
          tenTruong(AdmissionConst::TEN_TRUONG_MAC_DINH) {}
};

#endif // COMMON_DATA_STORE_H
