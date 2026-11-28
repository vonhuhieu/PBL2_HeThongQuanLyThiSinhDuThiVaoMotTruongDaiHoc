#include "backend/service/KhoaService.h"
#include "backend/repository/KhoaRepository.h"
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
        KhoaRepository(store.db).save(k);
    }
    return true;
}

bool KhoaService::capNhat(const Khoa& k) {
    for (size_t i = 0; i < store.dsKhoa.size(); ++i) {
        if (store.dsKhoa[i].maKhoa == k.maKhoa) {
            store.dsKhoa.erase(i);
            store.dsKhoa.insert(0, k);
            if (store.db.isConnected()) {
                KhoaRepository(store.db).update(k);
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
            if (store.db.isConnected() && !KhoaRepository(store.db).removeById(maKhoa)) {
                return false;
            }
            store.dsKhoa.erase(i);
            return true;
        }
    }
    return false;
}
