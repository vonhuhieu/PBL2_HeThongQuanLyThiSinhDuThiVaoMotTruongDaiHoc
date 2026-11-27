#ifndef MAPPER_CAU_HINH_MAPPER_H
#define MAPPER_CAU_HINH_MAPPER_H

#include "backend/config/MySQLConnector.h"
#include "backend/entity/CauHinh.h"

class CauHinhMapper {
public:
    static CauHinh fromRow(MYSQL_ROW row) {
        return CauHinh(
            row[0] ? row[0] : "",
            row[1] ? row[1] : "",
            row[2] ? row[2] : ""
        );
    }
};

#endif // MAPPER_CAU_HINH_MAPPER_H