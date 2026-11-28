#include "backend/service/GioiTinhService.h"
#include "backend/repository/GioiTinhRepository.h"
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
        GioiTinhRepository(store.db).save(gt);
    }
    return true;
}

bool GioiTinhService::capNhat(const GioiTinh& gt) {
    for (size_t i = 0; i < store.dsGioiTinh.size(); ++i) {
        if (Utils::toUpper(store.dsGioiTinh[i].maGioiTinh) == Utils::toUpper(gt.maGioiTinh)) {
            store.dsGioiTinh.erase(i);
            store.dsGioiTinh.insert(0, gt);
            if (store.db.isConnected()) {
                GioiTinhRepository(store.db).update(gt);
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
            if (store.db.isConnected() && !GioiTinhRepository(store.db).removeById(ma)) {
                return false;
            }
            store.dsGioiTinh.erase(i);
            return true;
        }
    }
    return false;
}
