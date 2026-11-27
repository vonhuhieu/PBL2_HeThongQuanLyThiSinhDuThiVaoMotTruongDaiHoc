#ifndef REPO_CAU_HINH_REPOSITORY_H
#define REPO_CAU_HINH_REPOSITORY_H

#include "backend/config/MySQLConnector.h"
#include "backend/common/Vector.h"
#include "backend/entity/CauHinh.h"
#include "backend/mapper/CauHinhMapper.h"

class CauHinhRepository {
private:
    MySQLConnector& db;
public:
    explicit CauHinhRepository(MySQLConnector& connector) : db(connector) {}

    Vector<CauHinh> findAll() {
        Vector<CauHinh> result;
        if (!db.isConnected()) return result;
        MYSQL_RES* res = db.query("SELECT `khoa`, `giaTri`, `moTa` FROM `cau_hinh`;");
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) result.push_back(CauHinhMapper::fromRow(row));
            db.freeResult(res);
        }
        return result;
    }

    bool upsert(const string& khoa, const string& giaTri, const string& moTa = "") {
        if (!db.isConnected()) return false;
        string sql = "INSERT INTO `cau_hinh` (`khoa`, `giaTri`, `moTa`) VALUES ('" +
                     db.escape(khoa) + "', '" + db.escape(giaTri) + "', '" + db.escape(moTa) + "') " +
                     "ON DUPLICATE KEY UPDATE `giaTri`=VALUES(`giaTri`);";
        return db.execute(sql);
    }
};

#endif // REPO_CAU_HINH_REPOSITORY_H