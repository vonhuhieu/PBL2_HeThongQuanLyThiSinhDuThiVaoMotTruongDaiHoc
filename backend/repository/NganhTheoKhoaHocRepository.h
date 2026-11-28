#ifndef REPO_NGANH_THEO_KHOA_HOC_REPOSITORY_H
#define REPO_NGANH_THEO_KHOA_HOC_REPOSITORY_H

#include "backend/config/MySQLConnector.h"
#include "backend/common/Vector.h"
#include "backend/entity/NganhTheoKhoaHoc.h"
#include "backend/mapper/NganhTheoKhoaHocMapper.h"
#include <sstream>
#include <iomanip>

class NganhTheoKhoaHocRepository {
private:
    MySQLConnector& db;
public:
    explicit NganhTheoKhoaHocRepository(MySQLConnector& connector) : db(connector) {}

    Vector<NganhTheoKhoaHoc> findAll() {
        Vector<NganhTheoKhoaHoc> result;
        if (!db.isConnected()) return result;
        MYSQL_RES* res = db.query("SELECT `namTuyenSinh`, `maNganh`, `chiTieu`, `soLop`, `diemChuanChot`, `diemSanToiThieu` FROM `nganh_theo_khoa_hoc` ORDER BY `ngaySua` DESC, `ngayTao` DESC, `namTuyenSinh` DESC, `maNganh` ASC;");
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) result.push_back(NganhTheoKhoaHocMapper::fromRow(row));
            db.freeResult(res);
        }
        return result;
    }

    bool save(const NganhTheoKhoaHoc& ntk) {
        if (!db.isConnected()) return false;
        string sql = "INSERT INTO `nganh_theo_khoa_hoc` (`namTuyenSinh`, `maNganh`, `chiTieu`, `soLop`, `diemSanToiThieu`, `diemChuanChot`) VALUES (" +
                     to_string(ntk.namTuyenSinh) + ", '" + db.escape(ntk.maNganh) + "', " +
                     to_string(ntk.chiTieu) + ", " + to_string(ntk.soLop) + ", " +
                     to_string(ntk.diemSanToiThieu) + ", " + to_string(ntk.diemChuanChot) + ") " +
                     "ON DUPLICATE KEY UPDATE `chiTieu`=VALUES(`chiTieu`), `soLop`=VALUES(`soLop`), `diemSanToiThieu`=VALUES(`diemSanToiThieu`);";
        return db.execute(sql);
    }

    bool updateConfig(int nam, const string& maNganh, int chiTieu, int soLop, double diemSan) {
        if (!db.isConnected()) return false;
        string sql = "UPDATE `nganh_theo_khoa_hoc` SET `chiTieu`=" + to_string(chiTieu) +
                     ", `soLop`=" + to_string(soLop) +
                     ", `diemSanToiThieu`=" + to_string(diemSan) +
                     " WHERE `namTuyenSinh`=" + to_string(nam) + " AND `maNganh`='" + db.escape(maNganh) + "';";
        return db.execute(sql);
    }

    bool updateChiTieu(int nam, const string& maNganh, int chiTieu) {
        if (!db.isConnected()) return false;
        return db.execute("UPDATE `nganh_theo_khoa_hoc` SET `chiTieu`=" + to_string(chiTieu) +
                          " WHERE `namTuyenSinh`=" + to_string(nam) + " AND `maNganh`='" + db.escape(maNganh) + "';");
    }

    bool updateDiemChuanChot(int nam, const string& maNganh, double diemChuanChot) {
        if (!db.isConnected()) return false;
        stringstream ss;
        ss << fixed << setprecision(2) << diemChuanChot;
        return db.execute("UPDATE `nganh_theo_khoa_hoc` SET `diemChuanChot`=" + ss.str() +
                          " WHERE `namTuyenSinh`=" + to_string(nam) + " AND `maNganh`='" + db.escape(maNganh) + "';");
    }

    bool removeByKey(int nam, const string& maNganh) {
        if (!db.isConnected()) return false;
        return db.execute("DELETE FROM `nganh_theo_khoa_hoc` WHERE `namTuyenSinh`=" + to_string(nam) +
                          " AND `maNganh`='" + db.escape(maNganh) + "';");
    }
};

#endif // REPO_NGANH_THEO_KHOA_HOC_REPOSITORY_H