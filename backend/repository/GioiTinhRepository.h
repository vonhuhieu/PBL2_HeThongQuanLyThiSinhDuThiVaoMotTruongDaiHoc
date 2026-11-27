#ifndef REPO_GIOI_TINH_REPOSITORY_H
#define REPO_GIOI_TINH_REPOSITORY_H

#include "backend/config/MySQLConnector.h"
#include "backend/common/Vector.h"
#include "backend/entity/GioiTinh.h"
#include "backend/mapper/GioiTinhMapper.h"

class GioiTinhRepository {
private:
    MySQLConnector& db;
public:
    explicit GioiTinhRepository(MySQLConnector& connector) : db(connector) {}

    Vector<GioiTinh> findAll() {
        Vector<GioiTinh> result;
        if (!db.isConnected()) return result;
        MYSQL_RES* res = db.query("SELECT `maGioiTinh`, `tenGioiTinh` FROM `gioi_tinh` ORDER BY `ngaySua` DESC, `ngayTao` DESC, `maGioiTinh` ASC;");
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) result.push_back(GioiTinhMapper::fromRow(row));
            db.freeResult(res);
        }
        return result;
    }

    bool save(const GioiTinh& gt) {
        if (!db.isConnected()) return false;
        string sql = "INSERT INTO `gioi_tinh` (`maGioiTinh`, `tenGioiTinh`) VALUES ('" +
                     db.escape(gt.maGioiTinh) + "', '" + db.escape(gt.tenGioiTinh) + "') " +
                     "ON DUPLICATE KEY UPDATE `tenGioiTinh`=VALUES(`tenGioiTinh`);";
        return db.execute(sql);
    }

    bool update(const GioiTinh& gt) {
        if (!db.isConnected()) return false;
        return db.execute("UPDATE `gioi_tinh` SET `tenGioiTinh`='" + db.escape(gt.tenGioiTinh) +
                          "' WHERE `maGioiTinh`='" + db.escape(gt.maGioiTinh) + "';");
    }

    bool removeById(const string& maGioiTinh) {
        if (!db.isConnected()) return false;
        return db.execute("DELETE FROM `gioi_tinh` WHERE `maGioiTinh`='" + db.escape(maGioiTinh) + "';");
    }
};

#endif // REPO_GIOI_TINH_REPOSITORY_H