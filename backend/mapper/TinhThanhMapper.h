#ifndef MAPPER_TINH_THANH_MAPPER_H
#define MAPPER_TINH_THANH_MAPPER_H

#include "backend/config/MySQLConnector.h"
#include "backend/entity/TinhThanh.h"

class TinhThanhMapper {
public:
    static TinhThanh fromRow(MYSQL_ROW row) {
        return TinhThanh(
            row[0] ? row[0] : "",
            row[1] ? row[1] : "",
            row[2] ? row[2] : "Tinh"
        );
    }
};

#endif // MAPPER_TINH_THANH_MAPPER_H