#include "backend/service/CauHinhService.h"
#include "backend/repository/CauHinhRepository.h"
#include "backend/common/Utils.h"
#include <sstream>
#include <iomanip>

void CauHinhService::docCauHinhTuMySQL() {
    if (!store.db.isConnected()) return;
    Vector<CauHinh> list = CauHinhRepository(store.db).findAll();
    for (size_t i = 0; i < list.size(); ++i) {
        const string& k = list[i].khoa;
        const string& v = list[i].giaTri;
        if (k == "tenTruong" || k == "truong") store.tenTruong = v;
        else if (k == "namTuyenSinhHienHanh" || k == "nam_tuyen_sinh") store.namTuyenSinhHienHanh = Utils::toInt(v, AdmissionConst::NAM_TUYEN_SINH_MAC_DINH);
        else if (k == "siSoLopChuan") store.siSoLopChuan = Utils::toInt(v, AdmissionConst::SI_SO_LOP_CHUAN);
        else if (k == "diem_chuan") store.diemChuanHienTai = Utils::toDouble(v, AdmissionConst::DIEM_CHUAN_MAC_DINH);
        else if (k == "diemLiet" || k == "diem_liet") store.diemLietHienTai = Utils::toDouble(v, AdmissionConst::DIEM_LIET);
        else if (k == "diemSanMacDinh") store.diemSanMacDinh = Utils::toDouble(v, AdmissionConst::DIEM_SAN_MAC_DINH);
    }
}

void CauHinhService::luuCauHinhLenMySQL() {
    if (!store.db.isConnected()) return;
    CauHinhRepository repo(store.db);
    stringstream ssDL, ssDS;
    ssDL << fixed << setprecision(2) << store.diemLietHienTai;
    ssDS << fixed << setprecision(2) << store.diemSanMacDinh;

    repo.upsert("tenTruong", store.tenTruong, "Ten truong tuyen sinh chinh thuc");
    repo.upsert("namTuyenSinhHienHanh", to_string(store.namTuyenSinhHienHanh), "Khoa tuyen sinh dai hoc mac dinh");
    repo.upsert("siSoLopChuan", to_string(store.siSoLopChuan), "Si so tieu chuan dong 1 lop DUT");
    repo.upsert("diemLiet", ssDL.str(), "Muc diem liet theo quy che");
    repo.upsert("diemSanMacDinh", ssDS.str(), "Diem san toi thieu nhan ho so");
}

int CauHinhService::getNamTuyenSinhHienHanh() const { return store.namTuyenSinhHienHanh; }

void CauHinhService::setNamTuyenSinhHienHanh(int nam) {
    store.namTuyenSinhHienHanh = nam;
    if (store.db.isConnected()) {
        CauHinhRepository(store.db).upsert("namTuyenSinhHienHanh", to_string(nam), "Khoa tuyen sinh dai hoc mac dinh");
    }
}

int CauHinhService::getSiSoLopChuan() const { return store.siSoLopChuan; }

void CauHinhService::setSiSoLopChuan(int siSo) {
    store.siSoLopChuan = siSo;
    if (store.db.isConnected()) {
        CauHinhRepository(store.db).upsert("siSoLopChuan", to_string(siSo), "Si so tieu chuan dong cua 1 lop sinh hoat DUT");
    }
}

double CauHinhService::getDiemChuan() const { return store.diemChuanHienTai; }

void CauHinhService::setDiemChuan(double dc) {
    store.diemChuanHienTai = dc;
    if (store.db.isConnected()) {
        stringstream ss;
        ss << fixed << setprecision(2) << dc;
        CauHinhRepository(store.db).upsert("diem_chuan", ss.str(), "Diem chuan trung tuyen");
    }
}

double CauHinhService::getDiemLiet() const { return store.diemLietHienTai; }

void CauHinhService::setDiemLiet(double dl) {
    store.diemLietHienTai = dl;
    if (store.db.isConnected()) {
        stringstream ss;
        ss << fixed << setprecision(2) << dl;
        CauHinhRepository(store.db).upsert("diemLiet", ss.str(), "Muc diem liet theo quy che");
    }
}

double CauHinhService::getDiemSanMacDinh() const { return store.diemSanMacDinh; }

void CauHinhService::setDiemSanMacDinh(double ds) {
    store.diemSanMacDinh = ds;
    if (store.db.isConnected()) {
        stringstream ss;
        ss << fixed << setprecision(2) << ds;
        CauHinhRepository(store.db).upsert("diemSanMacDinh", ss.str(), "Diem san toi thieu nhan ho so");
    }
}

string CauHinhService::getTenTruong() const { return store.tenTruong; }

void CauHinhService::setTenTruong(const string& truong) {
    store.tenTruong = truong;
    if (store.db.isConnected()) {
        CauHinhRepository(store.db).upsert("tenTruong", truong, "Ten truong tuyen sinh");
    }
}
