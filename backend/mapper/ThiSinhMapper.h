#ifndef MAPPER_THI_SINH_MAPPER_H
#define MAPPER_THI_SINH_MAPPER_H

#include <cstdlib>
#include "backend/config/MySQLConnector.h"
#include "backend/common/Utils.h"
#include "backend/config/Constants.h"
#include "backend/entity/ThiSinh.h"

class ThiSinhMapper {
public:
    static ThiSinh fromJoinedRow(MYSQL_ROW row) {
        string sbd = row[0] ? row[0] : "";
        string cccd = row[1] ? row[1] : "";
        string hoTen = row[2] ? row[2] : "";
        string ngaySinh = row[3] ? row[3] : "";
        string queQuan = row[4] ? row[4] : "";
        string gioiTinh = row[5] ? row[5] : "";
        int nam = row[6] ? atoi(row[6]) : AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
        double toan = row[7] ? Utils::toDouble(row[7]) : 0.0;
        double ly = row[8] ? Utils::toDouble(row[8]) : 0.0;
        double hoa = row[9] ? Utils::toDouble(row[9]) : 0.0;

        ThiSinh ts(sbd, cccd, hoTen, ngaySinh, queQuan, gioiTinh, toan, ly, hoa, nam);
        if (row[10]) ts.setMaSinhVien(row[10]);
        if (row[11]) ts.setLopSinhHoat(row[11]);
        if (row[12]) ts.setNganhTrungTuyen(row[12]);
        if (row[13]) ts.setNguyenVongTrungTuyen(atoi(row[13]));
        if (row[14]) ts.setNgayTao(row[14]);
        if (row[15]) ts.setNgaySua(row[15]);
        return ts;
    }
};

#endif // MAPPER_THI_SINH_MAPPER_H