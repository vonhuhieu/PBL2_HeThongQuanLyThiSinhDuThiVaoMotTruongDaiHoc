#include "backend/service/NganhTheoKhoaHocService.h"
#include "backend/service/XetTuyenService.h"
#include "backend/service/ThiSinhService.h"
#include "backend/repository/NganhTheoKhoaHocRepository.h"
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

double NganhTheoKhoaHocService::layDiemSan(int nam, const string& maNganh) const {
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == nam && store.dsNganhTheoKhoaHoc[i].maNganh == maNganh) {
            return store.dsNganhTheoKhoaHoc[i].diemSanToiThieu;
        }
    }
    return store.diemSanMacDinh;
}

bool NganhTheoKhoaHocService::them(const NganhTheoKhoaHoc& ntk) {
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == ntk.namTuyenSinh && store.dsNganhTheoKhoaHoc[i].maNganh == ntk.maNganh) {
            return false;
        }
    }
    store.dsNganhTheoKhoaHoc.insert(0, ntk);
    if (store.db.isConnected()) {
        NganhTheoKhoaHocRepository(store.db).save(ntk);
    }
    return true;
}

bool NganhTheoKhoaHocService::capNhatChiTieu(int nam, const string& maNganh, int chiTieuMoi) {
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == nam && store.dsNganhTheoKhoaHoc[i].maNganh == maNganh) {
            store.dsNganhTheoKhoaHoc[i].chiTieu = chiTieuMoi;
            if (store.db.isConnected()) {
                NganhTheoKhoaHocRepository(store.db).updateChiTieu(nam, maNganh, chiTieuMoi);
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
        NganhTheoKhoaHocRepository(store.db).updateConfig(nam, maNganh, chiTieuMoi, soLopMoi, diemSanMoi);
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
            if (store.db.isConnected() && !NganhTheoKhoaHocRepository(store.db).removeByKey(nam, maNganh)) {
                return false;
            }
            store.dsNganhTheoKhoaHoc.erase(i);
            return true;
        }
    }
    return false;
}
