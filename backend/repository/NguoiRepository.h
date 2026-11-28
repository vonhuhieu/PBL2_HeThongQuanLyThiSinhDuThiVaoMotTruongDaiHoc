#ifndef REPO_NGUOI_REPOSITORY_H
#define REPO_NGUOI_REPOSITORY_H

#include "backend/config/MySQLConnector.h"
#include "backend/entity/Nguoi.h"
#include "backend/mapper/NguoiMapper.h"

class NguoiRepository {
private:
    MySQLConnector& db;
public:
    explicit NguoiRepository(MySQLConnector& connector) : db(connector) {}

    bool upsert(const Nguoi& ng) {
        if (!db.isConnected()) return false;
        string sql = "INSERT INTO `nguoi` (`soCCCD`, `hoTen`, `ngaySinh`, `queQuan`, `gioiTinh`) VALUES ('" +
                     db.escape(ng.getSoCCCD()) + "', '" + db.escape(ng.getHoTen()) + "', '" +
                     db.escape(ng.getNgaySinh()) + "', '" + db.escape(ng.getQueQuan()) + "', '" +
                     db.escape(ng.getGioiTinh()) + "') " +
                     "ON DUPLICATE KEY UPDATE `hoTen`=VALUES(`hoTen`), `ngaySinh`=VALUES(`ngaySinh`), `queQuan`=VALUES(`queQuan`), `gioiTinh`=VALUES(`gioiTinh`);";
        return db.execute(sql);
    }

    bool update(const Nguoi& ng) {
        if (!db.isConnected()) return false;
        string sql = "UPDATE `nguoi` SET `hoTen`='" + db.escape(ng.getHoTen()) + "', " +
                     "`ngaySinh`='" + db.escape(ng.getNgaySinh()) + "', " +
                     "`queQuan`='" + db.escape(ng.getQueQuan()) + "', " +
                     "`gioiTinh`='" + db.escape(ng.getGioiTinh()) + "' " +
                     "WHERE `soCCCD`='" + db.escape(ng.getSoCCCD()) + "';";
        return db.execute(sql);
    }

    bool removeByCCCD(const string& soCCCD) {
        if (!db.isConnected()) return false;
        return db.execute("DELETE FROM `nguoi` WHERE `soCCCD`='" + db.escape(soCCCD) + "';");
    }
};

#endif // REPO_NGUOI_REPOSITORY_H