#include "backend/service/DanhMucNganhService.h"
#include "backend/repository/DanhMucNganhRepository.h"
#include "backend/common/Utils.h"

int DanhMucNganhService::timViTri(const string& maNganh) const {
    for (size_t i = 0; i < store.dsDanhMucNganh.size(); ++i) {
        if (Utils::toUpper(store.dsDanhMucNganh[i].maNganh) == Utils::toUpper(maNganh)) return (int)i;
    }
    return -1;
}

string DanhMucNganhService::layTen(const string& maNganh) const {
    for (size_t i = 0; i < store.dsDanhMucNganh.size(); ++i) {
        if (store.dsDanhMucNganh[i].maNganh == maNganh) return store.dsDanhMucNganh[i].tenNganh;
    }
    return maNganh;
}

string DanhMucNganhService::layTienToLop(const string& maNganh) const {
    for (size_t i = 0; i < store.dsDanhMucNganh.size(); ++i) {
        if (store.dsDanhMucNganh[i].maNganh == maNganh) return store.dsDanhMucNganh[i].tienToLop;
    }
    return "DUT";
}

string DanhMucNganhService::layMaKhoaCuaNganh(const string& maNganh) const {
    for (size_t i = 0; i < store.dsDanhMucNganh.size(); ++i) {
        if (store.dsDanhMucNganh[i].maNganh == maNganh) return store.dsDanhMucNganh[i].maKhoa;
    }
    return "CNTT";
}

bool DanhMucNganhService::them(const DanhMucNganh& dmn) {
    if (dmn.maNganh.empty() || dmn.tenNganh.empty()) return false;
    for (size_t i = 0; i < store.dsDanhMucNganh.size(); ++i) {
        if (store.dsDanhMucNganh[i].maNganh == dmn.maNganh) return false;
    }
    store.dsDanhMucNganh.insert(0, dmn);
    if (store.db.isConnected()) {
        DanhMucNganhRepository(store.db).save(dmn);
    }
    return true;
}

bool DanhMucNganhService::capNhat(const DanhMucNganh& dmn) {
    for (size_t i = 0; i < store.dsDanhMucNganh.size(); ++i) {
        if (store.dsDanhMucNganh[i].maNganh == dmn.maNganh) {
            store.dsDanhMucNganh.erase(i);
            store.dsDanhMucNganh.insert(0, dmn);
            if (store.db.isConnected()) {
                DanhMucNganhRepository(store.db).update(dmn);
            }
            return true;
        }
    }
    return false;
}

bool DanhMucNganhService::xoa(const string& maNganh) {
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        if (store.dsThiSinh[i].getNganhTrungTuyen() == maNganh) return false;
        const Vector<NguyenVong>& nvs = store.dsThiSinh[i].getDsNguyenVong();
        for (size_t k = 0; k < nvs.size(); ++k) {
            if (nvs[k].maNganh == maNganh) return false;
        }
    }
    for (size_t i = 0; i < store.dsDanhMucNganh.size(); ++i) {
        if (store.dsDanhMucNganh[i].maNganh == maNganh) {
            if (store.db.isConnected()) {
                if (!DanhMucNganhRepository(store.db).removeById(maNganh)) {
                    return false;
                }
            }
            store.dsDanhMucNganh.erase(i);
            for (int j = (int)store.dsNganhTheoKhoaHoc.size() - 1; j >= 0; --j) {
                if (store.dsNganhTheoKhoaHoc[j].maNganh == maNganh) {
                    store.dsNganhTheoKhoaHoc.erase((size_t)j);
                }
            }
            return true;
        }
    }
    return false;
}
