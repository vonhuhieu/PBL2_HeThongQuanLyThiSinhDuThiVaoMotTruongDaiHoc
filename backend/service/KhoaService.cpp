#include "backend/service/KhoaService.h"
#include "backend/common/Utils.h"

int KhoaService::timViTri(const string& maKhoa) const {
    for (size_t i = 0; i < store.dsKhoa.size(); ++i) {
        if (Utils::toUpper(store.dsKhoa[i].maKhoa) == Utils::toUpper(maKhoa)) return (int)i;
    }
    return -1;
}

string KhoaService::layTen(const string& maKhoa) const {
    for (size_t i = 0; i < store.dsKhoa.size(); ++i) {
        if (store.dsKhoa[i].maKhoa == maKhoa) return store.dsKhoa[i].tenKhoa;
    }
    return maKhoa;
}

string KhoaService::layMaKhoaTheoChuanDUT(const string& maKhoa) const {
    for (size_t i = 0; i < store.dsKhoa.size(); ++i) {
        if (store.dsKhoa[i].maKhoa == maKhoa) return store.dsKhoa[i].maKhoaTheoChuanDUT;
    }
    return "102"; // Mặc định CNTT
}

bool KhoaService::them(const Khoa& k) {
    if (k.maKhoa.empty() || k.tenKhoa.empty()) return false;
    for (size_t i = 0; i < store.dsKhoa.size(); ++i) {
        if (store.dsKhoa[i].maKhoa == k.maKhoa) return false;
    }
    store.dsKhoa.insert(0, k);
    if (store.db.isConnected()) {
        string sql = "INSERT INTO `khoa` (`maKhoa`, `tenKhoa`, `maKhoaTheoChuanDUT`) VALUES ('" +
                     store.db.escape(k.maKhoa) + "', '" + store.db.escape(k.tenKhoa) + "', '" + store.db.escape(k.maKhoaTheoChuanDUT) + "') " +
                     "ON DUPLICATE KEY UPDATE `tenKhoa`=VALUES(`tenKhoa`), `maKhoaTheoChuanDUT`=VALUES(`maKhoaTheoChuanDUT`);";
        store.db.execute(sql);
    }
    return true;
}

bool KhoaService::capNhat(const Khoa& k) {
    for (size_t i = 0; i < store.dsKhoa.size(); ++i) {
        if (store.dsKhoa[i].maKhoa == k.maKhoa) {
            store.dsKhoa.erase(i);
            store.dsKhoa.insert(0, k);
            if (store.db.isConnected()) {
                string sql = "UPDATE `khoa` SET `tenKhoa`='" + store.db.escape(k.tenKhoa) + "', " +
                             "`maKhoaTheoChuanDUT`='" + store.db.escape(k.maKhoaTheoChuanDUT) + "' " +
                             "WHERE `maKhoa`='" + store.db.escape(k.maKhoa) + "';";
                store.db.execute(sql);
            }
            return true;
        }
    }
    return false;
}

bool KhoaService::xoa(const string& maKhoa) {
    for (size_t i = 0; i < store.dsDanhMucNganh.size(); ++i) {
        if (store.dsDanhMucNganh[i].maKhoa == maKhoa) return false;
    }
    for (size_t i = 0; i < store.dsKhoa.size(); ++i) {
        if (store.dsKhoa[i].maKhoa == maKhoa) {
            store.dsKhoa.erase(i);
            if (store.db.isConnected()) {
                store.db.execute("DELETE FROM `khoa` WHERE `maKhoa`='" + store.db.escape(maKhoa) + "';");
            }
            return true;
        }
    }
    return false;
}
