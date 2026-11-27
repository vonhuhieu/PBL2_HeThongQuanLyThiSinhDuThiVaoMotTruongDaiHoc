#ifndef MAPPER_NGUYEN_VONG_MAPPER_H
#define MAPPER_NGUYEN_VONG_MAPPER_H

#include <cstdlib>
#include "backend/config/MySQLConnector.h"
#include "backend/config/Constants.h"
#include "backend/entity/NguyenVong.h"

class NguyenVongMapper {
public:
    static NguyenVong fromRow(MYSQL_ROW row) {
        int id = row[0] ? atoi(row[0]) : 0;
        string sbd = row[1] ? row[1] : "";
        int thuTu = row[2] ? atoi(row[2]) : 1;
        string maNganh = row[3] ? row[3] : "";
        string trangThai = row[4] ? row[4] : AdmissionConst::TT_NV_DANG_XET;
        return NguyenVong(id, sbd, thuTu, maNganh, trangThai);
    }
};

#endif // MAPPER_NGUYEN_VONG_MAPPER_H