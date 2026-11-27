#ifndef MAPPER_DANH_MUC_NGANH_MAPPER_H
#define MAPPER_DANH_MUC_NGANH_MAPPER_H

#include "backend/config/MySQLConnector.h"
#include "backend/entity/DanhMucNganh.h"

class DanhMucNganhMapper {
public:
    static DanhMucNganh fromRow(MYSQL_ROW row) {
        return DanhMucNganh(
            row[0] ? row[0] : "",
            row[1] ? row[1] : "",
            row[2] ? row[2] : "",
            row[3] ? row[3] : ""
        );
    }
};

#endif // MAPPER_DANH_MUC_NGANH_MAPPER_H