#ifndef REPO_THI_SINH_REPOSITORY_H
#define REPO_THI_SINH_REPOSITORY_H

#include "backend/config/MySQLConnector.h"
#include "backend/common/Vector.h"
#include "backend/entity/ThiSinh.h"
#include "backend/mapper/ThiSinhMapper.h"

class ThiSinhRepository {
private:
    MySQLConnector& db;
public:
    explicit ThiSinhRepository(MySQLConnector& connector) : db(connector) {}

    bool removeBySBD(const string& soBaoDanh) {
        if (!db.isConnected()) return false;
        return db.execute("DELETE FROM `thisinh` WHERE `soBaoDanh`='" + db.escape(soBaoDanh) + "';");
    }
};

#endif // REPO_THI_SINH_REPOSITORY_H