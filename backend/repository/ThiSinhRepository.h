#ifndef REPO_THI_SINH_REPOSITORY_H
#define REPO_THI_SINH_REPOSITORY_H

#include "backend/config/MySQLConnector.h"
#include "backend/common/Vector.h"
#include "backend/common/Utils.h"
#include "backend/entity/ThiSinh.h"
#include "backend/mapper/ThiSinhMapper.h"
#include "backend/query/ThiSinhQuery.h"
#include <sstream>
#include <iomanip>
#include <cstdlib>

class ThiSinhRepository {
private:
    MySQLConnector& db;

    string buildFromJoinClause() const {
        return "FROM `thisinh` ts "
               "JOIN `nguoi` n ON ts.soCCCD = n.soCCCD "
               "LEFT JOIN `tinh_thanh` tt ON n.queQuan = tt.maTinh "
               "LEFT JOIN `danh_muc_nganh` dmn ON ts.nganhTrungTuyen = dmn.maNganh ";
    }

    string buildWhereClause(const FilterThiSinhParams& params) {
        string whereClause = "WHERE 1=1 ";
        string kw = Utils::trim(params.keyword);
        if (!kw.empty()) {
            string escKw = db.escape(kw);
            whereClause += "AND (ts.soBaoDanh LIKE '%" + escKw + "%' "
                           "OR n.soCCCD LIKE '%" + escKw + "%' "
                           "OR n.hoTen LIKE '%" + escKw + "%' "
                           "OR n.queQuan LIKE '%" + escKw + "%' "
                           "OR tt.tenTinh LIKE '%" + escKw + "%') ";
        }
        if (params.filterStatus == 1) {
            whereClause += "AND (ts.nganhTrungTuyen IS NOT NULL AND ts.nganhTrungTuyen != '' AND ts.nguyenVongTrungTuyen > 0) ";
        } else if (params.filterStatus == 2) {
            whereClause += "AND (ts.nganhTrungTuyen IS NULL OR ts.nganhTrungTuyen = '' OR ts.nguyenVongTrungTuyen = 0) ";
        }
        if (params.filterNam > 0) {
            whereClause += "AND ts.namTuyenSinh = " + to_string(params.filterNam) + " ";
        }
        if (!params.filterKhoa.empty()) {
            whereClause += "AND dmn.maKhoa = '" + db.escape(params.filterKhoa) + "' ";
        }
        if (!params.filterNganh.empty()) {
            whereClause += "AND ts.nganhTrungTuyen = '" + db.escape(params.filterNganh) + "' ";
        }
        if (!params.filterLop.empty()) {
            whereClause += "AND ts.lopSinhHoat = '" + db.escape(params.filterLop) + "' ";
        }
        return whereClause;
    }

public:
    explicit ThiSinhRepository(MySQLConnector& connector) : db(connector) {}

    Vector<ThiSinh> findAllJoined() {
        Vector<ThiSinh> result;
        if (!db.isConnected()) return result;
        MYSQL_RES* res = db.query(
            "SELECT ts.soBaoDanh, n.soCCCD, n.hoTen, n.ngaySinh, n.queQuan, n.gioiTinh, "
            "       ts.namTuyenSinh, ts.diemToan, ts.diemLy, ts.diemHoa, "
            "       ts.maSinhVien, ts.lopSinhHoat, ts.nganhTrungTuyen, ts.nguyenVongTrungTuyen, "
            "       ts.ngayTao, ts.ngaySua "
            "FROM `thisinh` ts "
            "JOIN `nguoi` n ON ts.soCCCD = n.soCCCD "
            "ORDER BY ts.soBaoDanh ASC;"
        );
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) {
                result.push_back(ThiSinhMapper::fromJoinedRow(row));
            }
            db.freeResult(res);
        }
        return result;
    }

    bool upsert(const ThiSinh& ts, bool withNowTimestamps = false) {
        if (!db.isConnected()) return false;
        stringstream ssToan, ssLy, ssHoa, ssNam;
        ssToan << fixed << setprecision(2) << ts.getDiemToan();
        ssLy   << fixed << setprecision(2) << ts.getDiemLy();
        ssHoa  << fixed << setprecision(2) << ts.getDiemHoa();
        ssNam  << ts.getNamTuyenSinh();

        string msvVal = ts.getMaSinhVien().empty() ? "NULL" : ("'" + db.escape(ts.getMaSinhVien()) + "'");
        string lshVal = ts.getLopSinhHoat().empty() ? "NULL" : ("'" + db.escape(ts.getLopSinhHoat()) + "'");
        string nttVal = ts.getNganhTrungTuyen().empty() ? "NULL" : ("'" + db.escape(ts.getNganhTrungTuyen()) + "'");
        string nvttVal = to_string(ts.getNguyenVongTrungTuyen());

        string sql;
        if (withNowTimestamps) {
            sql = "INSERT INTO `thisinh` (`soBaoDanh`, `soCCCD`, `namTuyenSinh`, `diemToan`, `diemLy`, `diemHoa`, "
                  "`maSinhVien`, `lopSinhHoat`, `nganhTrungTuyen`, `nguyenVongTrungTuyen`, `ngayTao`, `ngaySua`) VALUES ('" +
                  db.escape(ts.getSoBaoDanh()) + "', '" + db.escape(ts.getSoCCCD()) + "', " +
                  ssNam.str() + ", " + ssToan.str() + ", " + ssLy.str() + ", " + ssHoa.str() + ", " +
                  msvVal + ", " + lshVal + ", " + nttVal + ", " + nvttVal + ", NOW(), NOW()) " +
                  "ON DUPLICATE KEY UPDATE `diemToan`=VALUES(`diemToan`), `diemLy`=VALUES(`diemLy`), `diemHoa`=VALUES(`diemHoa`), `ngaySua`=NOW();";
        } else {
            sql = "INSERT INTO `thisinh` (`soBaoDanh`, `soCCCD`, `namTuyenSinh`, `diemToan`, `diemLy`, `diemHoa`, "
                  "`maSinhVien`, `lopSinhHoat`, `nganhTrungTuyen`, `nguyenVongTrungTuyen`) VALUES ('" +
                  db.escape(ts.getSoBaoDanh()) + "', '" + db.escape(ts.getSoCCCD()) + "', " +
                  ssNam.str() + ", " + ssToan.str() + ", " + ssLy.str() + ", " + ssHoa.str() + ", " +
                  msvVal + ", " + lshVal + ", " + nttVal + ", " + nvttVal + ") " +
                  "ON DUPLICATE KEY UPDATE `namTuyenSinh`=VALUES(`namTuyenSinh`), `diemToan`=VALUES(`diemToan`), "
                  "`diemLy`=VALUES(`diemLy`), `diemHoa`=VALUES(`diemHoa`), `maSinhVien`=VALUES(`maSinhVien`), "
                  "`lopSinhHoat`=VALUES(`lopSinhHoat`), `nganhTrungTuyen`=VALUES(`nganhTrungTuyen`), `nguyenVongTrungTuyen`=VALUES(`nguyenVongTrungTuyen`);";
        }
        return db.execute(sql);
    }

    bool update(const ThiSinh& ts) {
        if (!db.isConnected()) return false;
        stringstream ssToan, ssLy, ssHoa;
        ssToan << fixed << setprecision(2) << ts.getDiemToan();
        ssLy   << fixed << setprecision(2) << ts.getDiemLy();
        ssHoa  << fixed << setprecision(2) << ts.getDiemHoa();

        string msvVal = ts.getMaSinhVien().empty() ? "NULL" : ("'" + db.escape(ts.getMaSinhVien()) + "'");
        string lshVal = ts.getLopSinhHoat().empty() ? "NULL" : ("'" + db.escape(ts.getLopSinhHoat()) + "'");
        string nttVal = ts.getNganhTrungTuyen().empty() ? "NULL" : ("'" + db.escape(ts.getNganhTrungTuyen()) + "'");

        string sql = "UPDATE `thisinh` SET `diemToan`=" + ssToan.str() + ", " +
                     "`diemLy`=" + ssLy.str() + ", " +
                     "`diemHoa`=" + ssHoa.str() + ", " +
                     "`namTuyenSinh`=" + to_string(ts.getNamTuyenSinh()) + ", " +
                     "`maSinhVien`=" + msvVal + ", " +
                     "`lopSinhHoat`=" + lshVal + ", " +
                     "`nganhTrungTuyen`=" + nttVal + ", " +
                     "`nguyenVongTrungTuyen`=" + to_string(ts.getNguyenVongTrungTuyen()) + ", " +
                     "`ngaySua`=NOW() " +
                     "WHERE `soBaoDanh`='" + db.escape(ts.getSoBaoDanh()) + "';";
        return db.execute(sql);
    }

    int countFiltered(const FilterThiSinhParams& params) {
        if (!db.isConnected()) return 0;
        string sql = "SELECT COUNT(*) " + buildFromJoinClause() + buildWhereClause(params) + ";";
        MYSQL_RES* res = db.query(sql);
        int total = 0;
        if (res) {
            MYSQL_ROW row = mysql_fetch_row(res);
            if (row && row[0]) total = atoi(row[0]);
            db.freeResult(res);
        }
        return total;
    }

    Vector<ThiSinh> findPageFiltered(const FilterThiSinhParams& params, int pageIndex, int pageSize) {
        Vector<ThiSinh> result;
        if (!db.isConnected()) return result;

        int offset = (pageIndex - 1) * pageSize;
        string sortDir = params.sortAsc ? "ASC" : "DESC";
        string sortColName = "ts.ngaySua";
        switch (params.sortCol) {
            case 0: sortColName = "ts.ngaySua"; break;
            case 1: sortColName = "ts.soBaoDanh"; break;
            case 2: sortColName = "n.soCCCD"; break;
            case 3: sortColName = "n.hoTen"; break;
            case 4: sortColName = "n.ngaySinh"; break;
            case 5: sortColName = "n.queQuan"; break;
            case 6: sortColName = "n.gioiTinh"; break;
            case 7: sortColName = "ts.diemToan"; break;
            case 8: sortColName = "ts.diemLy"; break;
            case 9: sortColName = "ts.diemHoa"; break;
            case 10: sortColName = "(ts.diemToan + ts.diemLy + ts.diemHoa)"; break;
            case 11: sortColName = "ts.nguyenVongTrungTuyen"; break;
            case 12: sortColName = "dmn.maKhoa"; break;
            case 13: sortColName = "ts.nganhTrungTuyen"; break;
            case 14: sortColName = "ts.lopSinhHoat"; break;
            case 15: sortColName = "ts.maSinhVien"; break;
            default: sortColName = "ts.ngaySua"; break;
        }
        string orderBy = (params.sortCol == 0)
            ? "ORDER BY ts.ngaySua DESC, ts.ngayTao DESC, ts.soBaoDanh ASC "
            : ("ORDER BY " + sortColName + " " + sortDir + ", ts.soBaoDanh ASC ");

        stringstream ssQuery;
        ssQuery << "SELECT ts.soBaoDanh, n.soCCCD, n.hoTen, n.ngaySinh, n.queQuan, n.gioiTinh, "
                << "       ts.namTuyenSinh, ts.diemToan, ts.diemLy, ts.diemHoa, "
                << "       ts.maSinhVien, ts.lopSinhHoat, ts.nganhTrungTuyen, ts.nguyenVongTrungTuyen, "
                << "       ts.ngayTao, ts.ngaySua "
                << buildFromJoinClause()
                << buildWhereClause(params)
                << orderBy
                << "LIMIT " << pageSize << " OFFSET " << offset << ";";

        MYSQL_RES* res = db.query(ssQuery.str());
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) {
                result.push_back(ThiSinhMapper::fromJoinedRow(row));
            }
            db.freeResult(res);
        }
        return result;
    }

    Vector<string> findDistinctLopSinhHoat(const string& maKhoa, const string& maNganh) {
        Vector<string> dsLop;
        if (!db.isConnected()) return dsLop;
        string sql = "SELECT DISTINCT ts.`lopSinhHoat` FROM `thisinh` ts ";
        if (!maKhoa.empty() && maNganh.empty()) {
            sql += "JOIN `danh_muc_nganh` dmn ON ts.`nganhTrungTuyen` = dmn.`maNganh` ";
        }
        sql += "WHERE ts.`lopSinhHoat` IS NOT NULL AND ts.`lopSinhHoat` != '' ";
        if (!maNganh.empty()) {
            sql += "AND ts.`nganhTrungTuyen` = '" + db.escape(maNganh) + "' ";
        } else if (!maKhoa.empty()) {
            sql += "AND dmn.`maKhoa` = '" + db.escape(maKhoa) + "' ";
        }
        sql += "ORDER BY ts.`lopSinhHoat` ASC;";

        MYSQL_RES* res = db.query(sql);
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) {
                if (row[0]) dsLop.push_back(string(row[0]));
            }
            db.freeResult(res);
        }
        return dsLop;
    }

    bool removeBySBD(const string& soBaoDanh) {
        if (!db.isConnected()) return false;
        return db.execute("DELETE FROM `thisinh` WHERE `soBaoDanh`='" + db.escape(soBaoDanh) + "';");
    }
};

#endif // REPO_THI_SINH_REPOSITORY_H
