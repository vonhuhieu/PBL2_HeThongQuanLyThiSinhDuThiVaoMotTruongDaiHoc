#include "backend/service/GioiTinhService.h"
#include "backend/common/Utils.h"

int GioiTinhService::timViTri(const string& maGioiTinh) const {
    for (size_t i = 0; i < store.dsGioiTinh.size(); ++i) {
        if (Utils::toUpper(store.dsGioiTinh[i].maGioiTinh) == Utils::toUpper(maGioiTinh)) return (int)i;
    }
    return -1;
}

string GioiTinhService::layTen(const string& maHoacTen) const {
    string norm = Utils::toUpper(Utils::trim(maHoacTen));
    for (size_t i = 0; i < store.dsGioiTinh.size(); ++i) {
        if (Utils::toUpper(store.dsGioiTinh[i].maGioiTinh) == norm ||
            Utils::toUpper(store.dsGioiTinh[i].ma) == norm ||
            Utils::toUpper(store.dsGioiTinh[i].tenGioiTinh) == norm) {
            return store.dsGioiTinh[i].tenGioiTinh;
        }
    }
    return maHoacTen;
}

string GioiTinhService::layMa(const string& tenHoacMa) const {
    string norm = Utils::toUpper(Utils::trim(tenHoacMa));
    for (size_t i = 0; i < store.dsGioiTinh.size(); ++i) {
        if (Utils::toUpper(store.dsGioiTinh[i].maGioiTinh) == norm ||
            Utils::toUpper(store.dsGioiTinh[i].ma) == norm ||
            Utils::toUpper(store.dsGioiTinh[i].tenGioiTinh) == norm) {
            return store.dsGioiTinh[i].maGioiTinh;
        }
    }
    return tenHoacMa;
}

bool GioiTinhService::kiemTraHopLe(const string& maHoacTen) const {
    string norm = Utils::toUpper(Utils::trim(maHoacTen));
    for (size_t i = 0; i < store.dsGioiTinh.size(); ++i) {
        if (Utils::toUpper(store.dsGioiTinh[i].maGioiTinh) == norm ||
            Utils::toUpper(store.dsGioiTinh[i].ma) == norm ||
            Utils::toUpper(store.dsGioiTinh[i].tenGioiTinh) == norm) {
            return true;
        }
    }
    return false;
}

bool GioiTinhService::them(const GioiTinh& gt) {
    if (gt.maGioiTinh.empty() || gt.tenGioiTinh.empty()) return false;
    for (size_t i = 0; i < store.dsGioiTinh.size(); ++i) {
        if (Utils::toUpper(store.dsGioiTinh[i].maGioiTinh) == Utils::toUpper(gt.maGioiTinh)) return false;
    }
    store.dsGioiTinh.insert(0, gt);

    if (store.db.isConnected()) {
        string sql = "INSERT INTO `gioi_tinh` (`maGioiTinh`, `tenGioiTinh`) VALUES ('" +
                     store.db.escape(gt.maGioiTinh) + "', '" + store.db.escape(gt.tenGioiTinh) + "') " +
                     "ON DUPLICATE KEY UPDATE `tenGioiTinh`=VALUES(`tenGioiTinh`);";
        store.db.execute(sql);
    }
    return true;
}

bool GioiTinhService::capNhat(const GioiTinh& gt) {
    for (size_t i = 0; i < store.dsGioiTinh.size(); ++i) {
        if (Utils::toUpper(store.dsGioiTinh[i].maGioiTinh) == Utils::toUpper(gt.maGioiTinh)) {
            store.dsGioiTinh.erase(i);
            store.dsGioiTinh.insert(0, gt);
            if (store.db.isConnected()) {
                string sql = "UPDATE `gioi_tinh` SET `tenGioiTinh`='" + store.db.escape(gt.tenGioiTinh) + "' " +
                             "WHERE `maGioiTinh`='" + store.db.escape(gt.maGioiTinh) + "';";
                store.db.execute(sql);
            }
            return true;
        }
    }
    return false;
}

bool GioiTinhService::xoa(const string& ma) {
    string mUpper = Utils::toUpper(ma);
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        if (Utils::toUpper(store.dsThiSinh[i].getGioiTinh()) == mUpper) return false;
    }
    for (size_t i = 0; i < store.dsGioiTinh.size(); ++i) {
        if (Utils::toUpper(store.dsGioiTinh[i].maGioiTinh) == mUpper) {
            store.dsGioiTinh.erase(i);
            if (store.db.isConnected()) {
                store.db.execute("DELETE FROM `gioi_tinh` WHERE `maGioiTinh`='" + store.db.escape(ma) + "';");
            }
            return true;
        }
    }
    return false;
}
