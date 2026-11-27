#include "backend/service/DanhMucNganhService.h"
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
        string sql = "INSERT INTO `danh_muc_nganh` (`maNganh`, `tenNganh`, `maKhoa`, `tienToLop`) VALUES ('" +
                     store.db.escape(dmn.maNganh) + "', '" + store.db.escape(dmn.tenNganh) + "', '" +
                     store.db.escape(dmn.maKhoa) + "', '" + store.db.escape(dmn.tienToLop) + "') " +
                     "ON DUPLICATE KEY UPDATE `tenNganh`=VALUES(`tenNganh`), `maKhoa`=VALUES(`maKhoa`), `tienToLop`=VALUES(`tienToLop`);";
        store.db.execute(sql);
    }
    return true;
}

bool DanhMucNganhService::capNhat(const DanhMucNganh& dmn) {
    for (size_t i = 0; i < store.dsDanhMucNganh.size(); ++i) {
        if (store.dsDanhMucNganh[i].maNganh == dmn.maNganh) {
            store.dsDanhMucNganh.erase(i);
            store.dsDanhMucNganh.insert(0, dmn);
            if (store.db.isConnected()) {
                string sql = "UPDATE `danh_muc_nganh` SET `tenNganh`='" + store.db.escape(dmn.tenNganh) + "', " +
                             "`maKhoa`='" + store.db.escape(dmn.maKhoa) + "', `tienToLop`='" + store.db.escape(dmn.tienToLop) + "' " +
                             "WHERE `maNganh`='" + store.db.escape(dmn.maNganh) + "';";
                store.db.execute(sql);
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
                if (!store.db.execute("DELETE FROM `danh_muc_nganh` WHERE `maNganh`='" + store.db.escape(maNganh) + "';")) {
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
