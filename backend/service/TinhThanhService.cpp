#include "backend/service/TinhThanhService.h"
#include "backend/common/Utils.h"

int TinhThanhService::timViTri(const string& maTinh) const {
    for (size_t i = 0; i < store.dsTinhThanh.size(); ++i) {
        if (store.dsTinhThanh[i].maTinh == maTinh) return (int)i;
    }
    return -1;
}

string TinhThanhService::layTen(const string& maHoacTen) const {
    string norm = Utils::trim(maHoacTen);
    for (size_t i = 0; i < store.dsTinhThanh.size(); ++i) {
        if (store.dsTinhThanh[i].maTinh == norm || store.dsTinhThanh[i].ma == norm ||
            Utils::toLower(store.dsTinhThanh[i].tenTinh) == Utils::toLower(norm)) {
            return store.dsTinhThanh[i].tenTinh;
        }
    }
    return norm;
}

string TinhThanhService::layMa(const string& tenHoacMa) const {
    string norm = Utils::trim(tenHoacMa);
    for (size_t i = 0; i < store.dsTinhThanh.size(); ++i) {
        if (store.dsTinhThanh[i].maTinh == norm || store.dsTinhThanh[i].ma == norm ||
            Utils::toLower(store.dsTinhThanh[i].tenTinh) == Utils::toLower(norm)) {
            return store.dsTinhThanh[i].maTinh;
        }
    }
    return norm;
}

bool TinhThanhService::kiemTraHopLe(const string& maHoacTen) const {
    string norm = Utils::trim(maHoacTen);
    for (size_t i = 0; i < store.dsTinhThanh.size(); ++i) {
        if (store.dsTinhThanh[i].maTinh == norm || store.dsTinhThanh[i].ma == norm ||
            Utils::toLower(store.dsTinhThanh[i].tenTinh) == Utils::toLower(norm)) {
            return true;
        }
    }
    return false;
}

bool TinhThanhService::them(const TinhThanh& tt) {
    if (tt.maTinh.empty() || tt.tenTinh.empty()) return false;
    for (size_t i = 0; i < store.dsTinhThanh.size(); ++i) {
        if (store.dsTinhThanh[i].maTinh == tt.maTinh) return false;
    }
    store.dsTinhThanh.insert(0, tt);

    if (store.db.isConnected()) {
        string sql = "INSERT INTO `tinh_thanh` (`maTinh`, `tenTinh`, `loai`) VALUES ('" +
                     store.db.escape(tt.maTinh) + "', '" + store.db.escape(tt.tenTinh) + "', '" + store.db.escape(tt.loai) + "') " +
                     "ON DUPLICATE KEY UPDATE `tenTinh`=VALUES(`tenTinh`), `loai`=VALUES(`loai`);";
        store.db.execute(sql);
    }
    return true;
}

bool TinhThanhService::capNhat(const TinhThanh& tt) {
    for (size_t i = 0; i < store.dsTinhThanh.size(); ++i) {
        if (store.dsTinhThanh[i].maTinh == tt.maTinh) {
            store.dsTinhThanh.erase(i);
            store.dsTinhThanh.insert(0, tt);
            if (store.db.isConnected()) {
                string sql = "UPDATE `tinh_thanh` SET `tenTinh`='" + store.db.escape(tt.tenTinh) + "', " +
                             "`loai`='" + store.db.escape(tt.loai) + "' WHERE `maTinh`='" + store.db.escape(tt.maTinh) + "';";
                store.db.execute(sql);
            }
            return true;
        }
    }
    return false;
}

bool TinhThanhService::xoa(const string& ma) {
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        if (store.dsThiSinh[i].getQueQuan() == ma) return false;
    }
    for (size_t i = 0; i < store.dsTinhThanh.size(); ++i) {
        if (store.dsTinhThanh[i].maTinh == ma) {
            store.dsTinhThanh.erase(i);
            if (store.db.isConnected()) {
                store.db.execute("DELETE FROM `tinh_thanh` WHERE `maTinh`='" + store.db.escape(ma) + "';");
            }
            return true;
        }
    }
    return false;
}
