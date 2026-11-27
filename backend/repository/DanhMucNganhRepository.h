#ifndef REPO_DANH_MUC_NGANH_REPOSITORY_H
#define REPO_DANH_MUC_NGANH_REPOSITORY_H

#include "backend/config/MySQLConnector.h"
#include "backend/common/Vector.h"
#include "backend/entity/DanhMucNganh.h"
#include "backend/mapper/DanhMucNganhMapper.h"

class DanhMucNganhRepository {
private:
    MySQLConnector& db;
public:
    explicit DanhMucNganhRepository(MySQLConnector& connector) : db(connector) {}

    Vector<DanhMucNganh> findAll() {
        Vector<DanhMucNganh> result;
        if (!db.isConnected()) return result;
        MYSQL_RES* res = db.query("SELECT `maNganh`, `tenNganh`, `maKhoa`, `tienToLop` FROM `danh_muc_nganh` ORDER BY `ngaySua` DESC, `ngayTao` DESC, `maNganh` ASC;");
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) result.push_back(DanhMucNganhMapper::fromRow(row));
            db.freeResult(res);
        }
        return result;
    }

    bool save(const DanhMucNganh& dmn) {
        if (!db.isConnected()) return false;
        string sql = "INSERT INTO `danh_muc_nganh` (`maNganh`, `tenNganh`, `maKhoa`, `tienToLop`) VALUES ('" +
                     db.escape(dmn.maNganh) + "', '" + db.escape(dmn.tenNganh) + "', '" +
                     db.escape(dmn.maKhoa) + "', '" + db.escape(dmn.tienToLop) + "') " +
                     "ON DUPLICATE KEY UPDATE `tenNganh`=VALUES(`tenNganh`), `maKhoa`=VALUES(`maKhoa`), `tienToLop`=VALUES(`tienToLop`);";
        return db.execute(sql);
    }

    bool update(const DanhMucNganh& dmn) {
        if (!db.isConnected()) return false;
        string sql = "UPDATE `danh_muc_nganh` SET `tenNganh`='" + db.escape(dmn.tenNganh) + "', `maKhoa`='" +
                     db.escape(dmn.maKhoa) + "', `tienToLop`='" + db.escape(dmn.tienToLop) +
                     "' WHERE `maNganh`='" + db.escape(dmn.maNganh) + "';";
        return db.execute(sql);
    }

    bool removeById(const string& maNganh) {
        if (!db.isConnected()) return false;
        return db.execute("DELETE FROM `danh_muc_nganh` WHERE `maNganh`='" + db.escape(maNganh) + "';");
    }
};

#endif // REPO_DANH_MUC_NGANH_REPOSITORY_H