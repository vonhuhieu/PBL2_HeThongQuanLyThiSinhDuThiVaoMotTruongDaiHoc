#ifndef MAPPER_GIOI_TINH_MAPPER_H
#define MAPPER_GIOI_TINH_MAPPER_H

#include "backend/config/MySQLConnector.h"
#include "backend/entity/GioiTinh.h"

class GioiTinhMapper {
public:
    static GioiTinh fromRow(MYSQL_ROW row) {
        return GioiTinh(
            row[0] ? row[0] : "",
            row[1] ? row[1] : ""
        );
    }
};

#endif // MAPPER_GIOI_TINH_MAPPER_H