#ifndef REPO_KHOA_HOC_REPOSITORY_H
#define REPO_KHOA_HOC_REPOSITORY_H

#include "backend/config/MySQLConnector.h"
#include "backend/common/Vector.h"
#include "backend/entity/KhoaHoc.h"
#include "backend/mapper/KhoaHocMapper.h"

class KhoaHocRepository {
private:
    MySQLConnector& db;
public:
    explicit KhoaHocRepository(MySQLConnector& connector) : db(connector) {}

    Vector<KhoaHoc> findAll() {
        Vector<KhoaHoc> result;
        if (!db.isConnected()) return result;
        MYSQL_RES* res = db.query("SELECT `namTuyenSinh`, `tenKhoaHoc`, `trangThai` FROM `khoa_hoc` ORDER BY `namTuyenSinh` DESC;");
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) result.push_back(KhoaHocMapper::fromRow(row));
            db.freeResult(res);
        }
        return result;
    }
};

#endif // REPO_KHOA_HOC_REPOSITORY_H