#ifndef REPO_TINH_THANH_REPOSITORY_H
#define REPO_TINH_THANH_REPOSITORY_H

#include "backend/config/MySQLConnector.h"
#include "backend/common/Vector.h"
#include "backend/entity/TinhThanh.h"
#include "backend/mapper/TinhThanhMapper.h"

class TinhThanhRepository {
private:
    MySQLConnector& db;
public:
    explicit TinhThanhRepository(MySQLConnector& connector) : db(connector) {}

    Vector<TinhThanh> findAll() {
        Vector<TinhThanh> result;
        if (!db.isConnected()) return result;
        MYSQL_RES* res = db.query("SELECT `maTinh`, `tenTinh`, `loai` FROM `tinh_thanh` ORDER BY `ngaySua` DESC, `ngayTao` DESC, `maTinh` ASC;");
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) result.push_back(TinhThanhMapper::fromRow(row));
            db.freeResult(res);
        }
        return result;
    }

    bool save(const TinhThanh& tt) {
        if (!db.isConnected()) return false;
        string sql = "INSERT INTO `tinh_thanh` (`maTinh`, `tenTinh`, `loai`) VALUES ('" +
                     db.escape(tt.maTinh) + "', '" + db.escape(tt.tenTinh) + "', '" + db.escape(tt.loai) + "') " +
                     "ON DUPLICATE KEY UPDATE `tenTinh`=VALUES(`tenTinh`), `loai`=VALUES(`loai`);";
        return db.execute(sql);
    }

    bool update(const TinhThanh& tt) {
        if (!db.isConnected()) return false;
        string sql = "UPDATE `tinh_thanh` SET `tenTinh`='" + db.escape(tt.tenTinh) + "', `loai`='" + db.escape(tt.loai) +
                     "' WHERE `maTinh`='" + db.escape(tt.maTinh) + "';";
        return db.execute(sql);
    }

    bool removeById(const string& maTinh) {
        if (!db.isConnected()) return false;
        return db.execute("DELETE FROM `tinh_thanh` WHERE `maTinh`='" + db.escape(maTinh) + "';");
    }
};

#endif // REPO_TINH_THANH_REPOSITORY_H