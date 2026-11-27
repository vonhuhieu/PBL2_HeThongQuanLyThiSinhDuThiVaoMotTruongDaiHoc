#ifndef MAPPER_NGUOI_MAPPER_H
#define MAPPER_NGUOI_MAPPER_H

#include "backend/config/MySQLConnector.h"
#include "backend/entity/Nguoi.h"

class NguoiMapper {
public:
    static Nguoi fromRow(MYSQL_ROW row) {
        return Nguoi(
            row[0] ? row[0] : "",
            row[1] ? row[1] : "",
            row[2] ? row[2] : "",
            row[3] ? row[3] : "",
            row[4] ? row[4] : ""
        );
    }
};

#endif // MAPPER_NGUOI_MAPPER_H