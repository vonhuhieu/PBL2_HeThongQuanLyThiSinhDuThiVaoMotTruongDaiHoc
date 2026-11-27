#ifndef MAPPER_KHOA_MAPPER_H
#define MAPPER_KHOA_MAPPER_H

#include "backend/config/MySQLConnector.h"
#include "backend/entity/Khoa.h"

class KhoaMapper {
public:
    static Khoa fromRow(MYSQL_ROW row) {
        return Khoa(
            row[0] ? row[0] : "",
            row[1] ? row[1] : "",
            row[2] ? row[2] : ""
        );
    }
};

#endif // MAPPER_KHOA_MAPPER_H