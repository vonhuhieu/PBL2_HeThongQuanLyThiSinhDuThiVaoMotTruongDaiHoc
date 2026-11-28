#include "backend/service/NguyenVongService.h"
#include "backend/repository/NguyenVongRepository.h"
#include "backend/common/Utils.h"

static int findThiSinhIndexBySBD(const Vector<ThiSinh>& ds, const string& sbd) {
    string target = Utils::toUpper(Utils::trim(sbd));
    for (size_t i = 0; i < ds.size(); ++i) {
        if (Utils::toUpper(ds[i].getSoBaoDanh()) == target) return (int)i;
    }
    return -1;
}

void NguyenVongService::docTatCaTuMySQL() {
    if (!store.db.isConnected()) return;
    Vector<NguyenVong> dsNV = NguyenVongRepository(store.db).findAll();
    for (size_t i = 0; i < dsNV.size(); ++i) {
        int idx = findThiSinhIndexBySBD(store.dsThiSinh, dsNV[i].soBaoDanh);
        if (idx != -1) {
            store.dsThiSinh[idx].themNguyenVong(dsNV[i]);
        }
    }
}

bool NguyenVongService::capNhatChoThiSinh(const string& sbd, const Vector<NguyenVong>& dsNV) {
    int idx = findThiSinhIndexBySBD(store.dsThiSinh, sbd);
    if (idx == -1) return false;

    store.dsThiSinh[idx].setDsNguyenVong(dsNV);

    if (store.db.isConnected()) {
        store.db.beginTransaction();
        NguyenVongRepository(store.db).replaceForSBD(sbd, dsNV);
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
