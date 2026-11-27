#include "backend/service/NguyenVongService.h"
#include "backend/common/Utils.h"
#include <cstdlib>

static int findThiSinhIndexBySBD(const Vector<ThiSinh>& ds, const string& sbd) {
    string target = Utils::toUpper(Utils::trim(sbd));
    for (size_t i = 0; i < ds.size(); ++i) {
        if (Utils::toUpper(ds[i].getSoBaoDanh()) == target) return (int)i;
    }
    return -1;
}

void NguyenVongService::docTatCaTuMySQL() {
    if (!store.db.isConnected()) return;
    MYSQL_RES* resNV = store.db.query("SELECT `id`, `soBaoDanh`, `thuTuNV`, `maNganh`, `trangThai` FROM `nguyen_vong` ORDER BY `soBaoDanh` ASC, `thuTuNV` ASC;");
    if (resNV) {
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(resNV))) {
            int nvId   = row[0] ? atoi(row[0]) : 0;
            string sbd = row[1] ? row[1] : "";
            int thuTu  = row[2] ? atoi(row[2]) : 1;
            string mn  = row[3] ? row[3] : "";
            string tt  = row[4] ? row[4] : AdmissionConst::TT_NV_DANG_XET;

            int idx = findThiSinhIndexBySBD(store.dsThiSinh, sbd);
            if (idx != -1) {
                store.dsThiSinh[idx].themNguyenVong(NguyenVong(nvId, sbd, thuTu, mn, tt));
            }
        }
        store.db.freeResult(resNV);
    }
}

bool NguyenVongService::capNhatChoThiSinh(const string& sbd, const Vector<NguyenVong>& dsNV) {
    int idx = findThiSinhIndexBySBD(store.dsThiSinh, sbd);
    if (idx == -1) return false;

    store.dsThiSinh[idx].setDsNguyenVong(dsNV);

    if (store.db.isConnected()) {
        store.db.beginTransaction();
        store.db.execute("DELETE FROM `nguyen_vong` WHERE `soBaoDanh`='" + store.db.escape(sbd) + "';");
        for (size_t i = 0; i < dsNV.size(); ++i) {
            string sql = "INSERT INTO `nguyen_vong` (`soBaoDanh`, `thuTuNV`, `maNganh`, `trangThai`) VALUES ('" +
                         store.db.escape(sbd) + "', " +
                         to_string(dsNV[i].thuTuNV) + ", '" +
                         store.db.escape(dsNV[i].maNganh) + "', '" +
                         store.db.escape(dsNV[i].trangThai) + "');";
            store.db.execute(sql);
        }
        store.db.commit();
    }
    return true;
}

Vector<NguyenVong> NguyenVongService::layCuaThiSinh(const string& sbd) const {
    int idx = findThiSinhIndexBySBD(store.dsThiSinh, sbd);
    if (idx != -1) {
        return store.dsThiSinh[idx].getDsNguyenVong();
    }
    return Vector<NguyenVong>();
}
