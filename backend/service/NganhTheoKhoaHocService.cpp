#include "backend/service/NganhTheoKhoaHocService.h"
#include "backend/service/XetTuyenService.h"
#include "backend/service/ThiSinhService.h"
#include "backend/common/Utils.h"

int NganhTheoKhoaHocService::timViTri(int nam, const string& maNganh) const {
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == nam &&
            Utils::toUpper(store.dsNganhTheoKhoaHoc[i].maNganh) == Utils::toUpper(maNganh)) return (int)i;
    }
    return -1;
}

int NganhTheoKhoaHocService::layChiTieu(int nam, const string& maNganh) const {
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == nam && store.dsNganhTheoKhoaHoc[i].maNganh == maNganh) {
            return store.dsNganhTheoKhoaHoc[i].chiTieu;
        }
    }
    return 60;
}

int NganhTheoKhoaHocService::laySoLop(int nam, const string& maNganh) const {
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == nam && store.dsNganhTheoKhoaHoc[i].maNganh == maNganh) {
            return store.dsNganhTheoKhoaHoc[i].soLop > 0 ? store.dsNganhTheoKhoaHoc[i].soLop : 1;
        }
    }
    return 1;
}

double NganhTheoKhoaHocService::layDiemChuan(int nam, const string& maNganh) const {
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == nam && store.dsNganhTheoKhoaHoc[i].maNganh == maNganh) {
            return store.dsNganhTheoKhoaHoc[i].diemChuanChot;
        }
    }
    return 0.0;
}

bool NganhTheoKhoaHocService::them(const NganhTheoKhoaHoc& ntk) {
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == ntk.namTuyenSinh && store.dsNganhTheoKhoaHoc[i].maNganh == ntk.maNganh) {
            return false;
        }
    }
    store.dsNganhTheoKhoaHoc.insert(0, ntk);
    if (store.db.isConnected()) {
        string sql = "INSERT INTO `nganh_theo_khoa_hoc` (`namTuyenSinh`, `maNganh`, `chiTieu`, `soLop`, `diemSanToiThieu`, `diemChuanChot`) VALUES (" +
                     to_string(ntk.namTuyenSinh) + ", '" + store.db.escape(ntk.maNganh) + "', " +
                     to_string(ntk.chiTieu) + ", " + to_string(ntk.soLop) + ", " +
                     to_string(ntk.diemSanToiThieu) + ", " + to_string(ntk.diemChuanChot) + ") " +
                     "ON DUPLICATE KEY UPDATE `chiTieu`=VALUES(`chiTieu`), `soLop`=VALUES(`soLop`), `diemSanToiThieu`=VALUES(`diemSanToiThieu`);";
        store.db.execute(sql);
    }
    return true;
}

bool NganhTheoKhoaHocService::capNhatChiTieu(int nam, const string& maNganh, int chiTieuMoi) {
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == nam && store.dsNganhTheoKhoaHoc[i].maNganh == maNganh) {
            store.dsNganhTheoKhoaHoc[i].chiTieu = chiTieuMoi;
            if (store.db.isConnected()) {
                store.db.execute("UPDATE `nganh_theo_khoa_hoc` SET `chiTieu`=" + to_string(chiTieuMoi) +
                                 " WHERE `namTuyenSinh`=" + to_string(nam) + " AND `maNganh`='" + store.db.escape(maNganh) + "';");
            }
            return true;
        }
    }
    return false;
}

bool NganhTheoKhoaHocService::capNhatChiTieuSoLopVaDiemSan(int nam, const string& maNganh, int chiTieuMoi, int soLopMoi, double diemSanMoi) {
    if (soLopMoi < 1) soLopMoi = 1;
    bool found = false;
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == nam && store.dsNganhTheoKhoaHoc[i].maNganh == maNganh) {
            NganhTheoKhoaHoc updated = store.dsNganhTheoKhoaHoc[i];
            updated.chiTieu = chiTieuMoi;
            updated.soLop = soLopMoi;
            updated.diemSanToiThieu = diemSanMoi;
            store.dsNganhTheoKhoaHoc.erase(i);
            store.dsNganhTheoKhoaHoc.insert(0, updated);
            found = true;
            break;
        }
    }
    if (found && store.db.isConnected()) {
        store.db.execute("UPDATE `nganh_theo_khoa_hoc` SET `chiTieu`=" + to_string(chiTieuMoi) +
                         ", `soLop`=" + to_string(soLopMoi) +
                         ", `diemSanToiThieu`=" + to_string(diemSanMoi) +
                         " WHERE `namTuyenSinh`=" + to_string(nam) + " AND `maNganh`='" + store.db.escape(maNganh) + "';");
    }
    // Tự động tái phân lớp sinh hoạt tức thì khi thay đổi quy hoạch số lớp
    XetTuyenService(store).tuDongXepLopSinhHoatDUT(nam);
    if (store.db.isConnected()) ThiSinhService(store).luuDuLieuVaoMySQL();
    return found;
}

bool NganhTheoKhoaHocService::capNhatChiTieuVaDiemSan(int nam, const string& maNganh, int chiTieuMoi, double diemSanMoi) {
    int soLopHienTai = laySoLop(nam, maNganh);
    return capNhatChiTieuSoLopVaDiemSan(nam, maNganh, chiTieuMoi, soLopHienTai, diemSanMoi);
}

bool NganhTheoKhoaHocService::xoa(int nam, const string& maNganh) {
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == nam && store.dsNganhTheoKhoaHoc[i].maNganh == maNganh) {
            store.dsNganhTheoKhoaHoc.erase(i);
            if (store.db.isConnected()) {
                store.db.execute("DELETE FROM `nganh_theo_khoa_hoc` WHERE `namTuyenSinh`=" + to_string(nam) +
                                 " AND `maNganh`='" + store.db.escape(maNganh) + "';");
            }
            return true;
        }
    }
    return false;
}
