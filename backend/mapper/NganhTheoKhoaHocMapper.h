#ifndef MAPPER_NGANH_THEO_KHOA_HOC_MAPPER_H
#define MAPPER_NGANH_THEO_KHOA_HOC_MAPPER_H

#include <cstdlib>
#include "backend/config/MySQLConnector.h"
#include "backend/common/Utils.h"
#include "backend/config/Constants.h"
#include "backend/entity/NganhTheoKhoaHoc.h"

class NganhTheoKhoaHocMapper {
public:
    static NganhTheoKhoaHoc fromRow(MYSQL_ROW row) {
        int nam = row[0] ? atoi(row[0]) : AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
        string mn = row[1] ? row[1] : "";
        int ct = row[2] ? atoi(row[2]) : 60;
        int sl = row[3] ? atoi(row[3]) : 1;
        double dc = row[4] ? Utils::toDouble(row[4]) : 0.0;
        double ds = row[5] ? Utils::toDouble(row[5], AdmissionConst::DIEM_SAN_MAC_DINH) : AdmissionConst::DIEM_SAN_MAC_DINH;
        return NganhTheoKhoaHoc(nam, mn, ct, sl, dc, ds);
    }
};

#endif // MAPPER_NGANH_THEO_KHOA_HOC_MAPPER_H