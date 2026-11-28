#ifndef REPO_NGUYEN_VONG_REPOSITORY_H
#define REPO_NGUYEN_VONG_REPOSITORY_H

#include "backend/config/MySQLConnector.h"
#include "backend/common/Vector.h"
#include "backend/entity/NguyenVong.h"
#include "backend/mapper/NguyenVongMapper.h"

class NguyenVongRepository {
private:
    MySQLConnector& db;
public:
    explicit NguyenVongRepository(MySQLConnector& connector) : db(connector) {}

    Vector<NguyenVong> findAll() {
        Vector<NguyenVong> result;
        if (!db.isConnected()) return result;
        MYSQL_RES* res = db.query("SELECT `id`, `soBaoDanh`, `thuTuNV`, `maNganh`, `trangThai` FROM `nguyen_vong` ORDER BY `soBaoDanh` ASC, `thuTuNV` ASC;");
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) result.push_back(NguyenVongMapper::fromRow(row));
            db.freeResult(res);
        }
        return result;
    }

    Vector<NguyenVong> findBySBD(const string& sbd) {
        Vector<NguyenVong> result;
        if (!db.isConnected()) return result;
        MYSQL_RES* res = db.query("SELECT `id`, `soBaoDanh`, `thuTuNV`, `maNganh`, `trangThai` FROM `nguyen_vong` WHERE `soBaoDanh`='" +
                                  db.escape(sbd) + "' ORDER BY `thuTuNV` ASC;");
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) result.push_back(NguyenVongMapper::fromRow(row));
            db.freeResult(res);
        }
        return result;
    }

    Vector<NguyenVong> findBySBDList(const Vector<string>& sbdList) {
        Vector<NguyenVong> result;
        if (!db.isConnected() || sbdList.empty()) return result;
        string inClause;
        for (size_t i = 0; i < sbdList.size(); ++i) {
            if (i > 0) inClause += ",";
            inClause += "'" + db.escape(sbdList[i]) + "'";
        }
        MYSQL_RES* res = db.query("SELECT `id`, `soBaoDanh`, `thuTuNV`, `maNganh`, `trangThai` FROM `nguyen_vong` WHERE `soBaoDanh` IN (" +
                                  inClause + ") ORDER BY `soBaoDanh` ASC, `thuTuNV` ASC;");
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) result.push_back(NguyenVongMapper::fromRow(row));
            db.freeResult(res);
        }
        return result;
    }

    bool replaceForSBD(const string& sbd, const Vector<NguyenVong>& dsNV) {
        if (!db.isConnected()) return false;
        db.execute("DELETE FROM `nguyen_vong` WHERE `soBaoDanh`='" + db.escape(sbd) + "';");
        for (size_t i = 0; i < dsNV.size(); ++i) {
            string sql = "INSERT INTO `nguyen_vong` (`soBaoDanh`, `thuTuNV`, `maNganh`, `trangThai`) VALUES ('" +
                         db.escape(sbd) + "', " + to_string(dsNV[i].thuTuNV) + ", '" +
                         db.escape(dsNV[i].maNganh) + "', '" + db.escape(dsNV[i].trangThai) + "');";
            if (!db.execute(sql)) return false;
        }
        return true;
    }
};

#endif // REPO_NGUYEN_VONG_REPOSITORY_H