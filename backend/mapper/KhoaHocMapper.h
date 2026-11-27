#ifndef MAPPER_KHOA_HOC_MAPPER_H
#define MAPPER_KHOA_HOC_MAPPER_H

#include <cstdlib>
#include "backend/config/MySQLConnector.h"
#include "backend/config/Constants.h"
#include "backend/entity/KhoaHoc.h"

class KhoaHocMapper {
public:
    static KhoaHoc fromRow(MYSQL_ROW row) {
        int nam = row[0] ? atoi(row[0]) : AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
        string ten = row[1] ? row[1] : "";
        string tt = row[2] ? row[2] : "";
        return KhoaHoc(nam, ten, tt);
    }
};

#endif // MAPPER_KHOA_HOC_MAPPER_H