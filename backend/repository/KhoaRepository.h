#ifndef REPO_KHOA_REPOSITORY_H
#define REPO_KHOA_REPOSITORY_H

#include "backend/config/MySQLConnector.h"
#include "backend/common/Vector.h"
#include "backend/entity/Khoa.h"
#include "backend/mapper/KhoaMapper.h"

class KhoaRepository {
private:
    MySQLConnector& db;
public:
    explicit KhoaRepository(MySQLConnector& connector) : db(connector) {}

    Vector<Khoa> findAll() {
        Vector<Khoa> result;
        if (!db.isConnected()) return result;
        MYSQL_RES* res = db.query("SELECT `maKhoa`, `tenKhoa`, `maKhoaTheoChuanDUT` FROM `khoa` ORDER BY `ngaySua` DESC, `ngayTao` DESC, `maKhoa` ASC;");
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) result.push_back(KhoaMapper::fromRow(row));
            db.freeResult(res);
        }
        return result;
    }

    bool save(const Khoa& k) {
        if (!db.isConnected()) return false;
        string sql = "INSERT INTO `khoa` (`maKhoa`, `tenKhoa`, `maKhoaTheoChuanDUT`) VALUES ('" +
                     db.escape(k.maKhoa) + "', '" + db.escape(k.tenKhoa) + "', '" + db.escape(k.maKhoaTheoChuanDUT) + "') " +
                     "ON DUPLICATE KEY UPDATE `tenKhoa`=VALUES(`tenKhoa`), `maKhoaTheoChuanDUT`=VALUES(`maKhoaTheoChuanDUT`);";
        return db.execute(sql);
    }

    bool update(const Khoa& k) {
        if (!db.isConnected()) return false;
        string sql = "UPDATE `khoa` SET `tenKhoa`='" + db.escape(k.tenKhoa) + "', `maKhoaTheoChuanDUT`='" +
                     db.escape(k.maKhoaTheoChuanDUT) + "' WHERE `maKhoa`='" + db.escape(k.maKhoa) + "';";
        return db.execute(sql);
    }

    bool removeById(const string& maKhoa) {
        if (!db.isConnected()) return false;
        return db.execute("DELETE FROM `khoa` WHERE `maKhoa`='" + db.escape(maKhoa) + "';");
    }
};

#endif // REPO_KHOA_REPOSITORY_H