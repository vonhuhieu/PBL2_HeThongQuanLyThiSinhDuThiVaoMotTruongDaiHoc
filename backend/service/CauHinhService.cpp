#include "backend/service/CauHinhService.h"
#include "backend/common/Utils.h"
#include <sstream>
#include <iomanip>

void CauHinhService::docCauHinhTuMySQL() {
    if (!store.db.isConnected()) return;
    MYSQL_RES* resCH = store.db.query("SELECT `khoa`, `giaTri` FROM `cau_hinh`;");
    if (resCH) {
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(resCH))) {
            string k = row[0] ? row[0] : "";
            string v = row[1] ? row[1] : "";
            if (k == "tenTruong" || k == "truong") store.tenTruong = v;
            else if (k == "namTuyenSinhHienHanh" || k == "nam_tuyen_sinh") store.namTuyenSinhHienHanh = Utils::toInt(v, AdmissionConst::NAM_TUYEN_SINH_MAC_DINH);
            else if (k == "siSoLopChuan") store.siSoLopChuan = Utils::toInt(v, AdmissionConst::SI_SO_LOP_CHUAN);
            else if (k == "diem_chuan") store.diemChuanHienTai = Utils::toDouble(v, AdmissionConst::DIEM_CHUAN_MAC_DINH);
            else if (k == "diemLiet" || k == "diem_liet") store.diemLietHienTai = Utils::toDouble(v, AdmissionConst::DIEM_LIET);
            else if (k == "diemSanMacDinh") store.diemSanMacDinh = Utils::toDouble(v, AdmissionConst::DIEM_SAN_MAC_DINH);
        }
        store.db.freeResult(resCH);
    }
}

void CauHinhService::luuCauHinhLenMySQL() {
    if (!store.db.isConnected()) return;
    stringstream ssSS, ssNam, ssDL, ssDS;
    ssSS << store.siSoLopChuan;
    ssNam << store.namTuyenSinhHienHanh;
    ssDL << fixed << setprecision(2) << store.diemLietHienTai;
    ssDS << fixed << setprecision(2) << store.diemSanMacDinh;

    store.db.execute("INSERT INTO `cau_hinh` (`khoa`, `giaTri`, `moTa`) VALUES "
                     "('tenTruong', '" + store.db.escape(store.tenTruong) + "', 'Ten truong tuyen sinh chinh thuc'), "
                     "('namTuyenSinhHienHanh', '" + ssNam.str() + "', 'Khoa tuyen sinh dai hoc mac dinh'), "
                     "('siSoLopChuan', '" + ssSS.str() + "', 'Si so tieu chuan dong 1 lop DUT'), "
                     "('diemLiet', '" + ssDL.str() + "', 'Muc diem liet theo quy che'), "
                     "('diemSanMacDinh', '" + ssDS.str() + "', 'Diem san toi thieu nhan ho so') "
                     "ON DUPLICATE KEY UPDATE `giaTri`=VALUES(`giaTri`);");
}

int CauHinhService::getNamTuyenSinhHienHanh() const { return store.namTuyenSinhHienHanh; }

void CauHinhService::setNamTuyenSinhHienHanh(int nam) {
    store.namTuyenSinhHienHanh = nam;
    if (store.db.isConnected()) {
        store.db.execute("INSERT INTO `cau_hinh` (`khoa`, `giaTri`, `moTa`) VALUES ('namTuyenSinhHienHanh', '" +
                         to_string(nam) + "', 'Khoa tuyen sinh dai hoc mac dinh') " +
                         "ON DUPLICATE KEY UPDATE `giaTri`=VALUES(`giaTri`);");
    }
}

int CauHinhService::getSiSoLopChuan() const { return store.siSoLopChuan; }

void CauHinhService::setSiSoLopChuan(int siSo) {
    store.siSoLopChuan = siSo;
    if (store.db.isConnected()) {
        store.db.execute("INSERT INTO `cau_hinh` (`khoa`, `giaTri`, `moTa`) VALUES ('siSoLopChuan', '" +
                         to_string(siSo) + "', 'Si so tieu chuan dong cua 1 lop sinh hoat DUT') " +
                         "ON DUPLICATE KEY UPDATE `giaTri`=VALUES(`giaTri`);");
    }
}

double CauHinhService::getDiemChuan() const { return store.diemChuanHienTai; }

void CauHinhService::setDiemChuan(double dc) {
    store.diemChuanHienTai = dc;
    if (store.db.isConnected()) {
        stringstream ss;
        ss << fixed << setprecision(2) << dc;
        store.db.execute("INSERT INTO `cau_hinh` (`khoa`, `giaTri`, `moTa`) VALUES ('diem_chuan', '" + ss.str() + "', 'Diem chuan trung tuyen') "
                         "ON DUPLICATE KEY UPDATE `giaTri`=VALUES(`giaTri`);");
    }
}

double CauHinhService::getDiemLiet() const { return store.diemLietHienTai; }

void CauHinhService::setDiemLiet(double dl) {
    store.diemLietHienTai = dl;
    if (store.db.isConnected()) {
        stringstream ss;
        ss << fixed << setprecision(2) << dl;
        store.db.execute("INSERT INTO `cau_hinh` (`khoa`, `giaTri`, `moTa`) VALUES ('diemLiet', '" + ss.str() + "', 'Muc diem liet theo quy che') "
                         "ON DUPLICATE KEY UPDATE `giaTri`=VALUES(`giaTri`);");
    }
}

double CauHinhService::getDiemSanMacDinh() const { return store.diemSanMacDinh; }

void CauHinhService::setDiemSanMacDinh(double ds) {
    store.diemSanMacDinh = ds;
    if (store.db.isConnected()) {
        stringstream ss;
        ss << fixed << setprecision(2) << ds;
        store.db.execute("INSERT INTO `cau_hinh` (`khoa`, `giaTri`, `moTa`) VALUES ('diemSanMacDinh', '" + ss.str() + "', 'Diem san toi thieu nhan ho so') "
                         "ON DUPLICATE KEY UPDATE `giaTri`=VALUES(`giaTri`);");
    }
}

string CauHinhService::getTenTruong() const { return store.tenTruong; }

void CauHinhService::setTenTruong(const string& truong) {
    store.tenTruong = truong;
    if (store.db.isConnected()) {
        store.db.execute("INSERT INTO `cau_hinh` (`khoa`, `giaTri`, `moTa`) VALUES ('tenTruong', '" + store.db.escape(truong) + "', 'Ten truong tuyen sinh') "
                         "ON DUPLICATE KEY UPDATE `giaTri`=VALUES(`giaTri`);");
    }
}
