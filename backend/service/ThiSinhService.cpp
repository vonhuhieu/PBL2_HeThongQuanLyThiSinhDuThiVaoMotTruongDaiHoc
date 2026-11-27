#include "backend/service/ThiSinhService.h"
#include "backend/service/TinhThanhService.h"
#include "backend/service/GioiTinhService.h"
#include "backend/service/DanhMucNganhService.h"
#include "backend/service/CauHinhService.h"
#include "backend/service/NguyenVongService.h"
#include "backend/repository/TinhThanhRepository.h"
#include "backend/repository/GioiTinhRepository.h"
#include "backend/repository/KhoaRepository.h"
#include "backend/repository/DanhMucNganhRepository.h"
#include "backend/repository/KhoaHocRepository.h"
#include "backend/repository/NganhTheoKhoaHocRepository.h"
#include "backend/common/Utils.h"
#include <sstream>
#include <iomanip>
#include <cstdlib>

static bool cmpTongDiemGiam(const ThiSinh& a, const ThiSinh& b) {
    if (a.tinhTongDiem() != b.tinhTongDiem()) {
        return a.tinhTongDiem() > b.tinhTongDiem();
    }
    return a.getSoBaoDanh() < b.getSoBaoDanh();
}

static bool cmpSBDTang(const ThiSinh& a, const ThiSinh& b) {
    return a.getSoBaoDanh() < b.getSoBaoDanh();
}

static bool cmpTenAZ(const ThiSinh& a, const ThiSinh& b) {
    string nameA = Utils::trim(a.getHoTen());
    string nameB = Utils::trim(b.getHoTen());

    size_t posA = nameA.find_last_of(' ');
    size_t posB = nameB.find_last_of(' ');

    string firstNameA = (posA != string::npos) ? nameA.substr(posA + 1) : nameA;
    string firstNameB = (posB != string::npos) ? nameB.substr(posB + 1) : nameB;

    if (firstNameA != firstNameB) {
        return Utils::toLower(firstNameA) < Utils::toLower(firstNameB);
    }
    return Utils::toLower(nameA) < Utils::toLower(nameB);
}

bool ThiSinhService::ketNoiMySQL() {
    if (store.db.connect()) {
        store.db.initSchemaAndTables();
        store.db.seedDefaultData();
        return true;
    }
    return false;
}

void ThiSinhService::ngatKetNoiMySQL() {
    store.db.disconnect();
}

bool ThiSinhService::docDuLieuTuMySQL() {
    if (!store.db.isConnected()) return false;

    store.dsTinhThanh        = TinhThanhRepository(store.db).findAll();
    store.dsGioiTinh         = GioiTinhRepository(store.db).findAll();
    store.dsKhoa             = KhoaRepository(store.db).findAll();
    store.dsDanhMucNganh     = DanhMucNganhRepository(store.db).findAll();
    store.dsKhoaHoc          = KhoaHocRepository(store.db).findAll();
    store.dsNganhTheoKhoaHoc = NganhTheoKhoaHocRepository(store.db).findAll();

    CauHinhService(store).docCauHinhTuMySQL();

    MYSQL_RES* resTS = store.db.query(
        "SELECT ts.soBaoDanh, n.soCCCD, n.hoTen, n.ngaySinh, n.queQuan, n.gioiTinh, "
        "       ts.namTuyenSinh, ts.diemToan, ts.diemLy, ts.diemHoa, "
        "       ts.maSinhVien, ts.lopSinhHoat, ts.nganhTrungTuyen, ts.nguyenVongTrungTuyen, "
        "       ts.ngayTao, ts.ngaySua "
        "FROM `thisinh` ts "
        "JOIN `nguoi` n ON ts.soCCCD = n.soCCCD "
        "ORDER BY ts.soBaoDanh ASC;"
    );
    if (resTS) {
        store.dsThiSinh.clear();
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(resTS))) {
            string sbd   = row[0] ? row[0] : "";
            string cccd  = row[1] ? row[1] : "";
            string ten   = row[2] ? row[2] : "";
            string ns    = row[3] ? row[3] : "";
            string que   = row[4] ? row[4] : "";
            string gt    = row[5] ? row[5] : "";
            int nam      = row[6] ? atoi(row[6]) : AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
            double dToan = row[7] ? Utils::toDouble(row[7]) : 0.0;
            double dLy   = row[8] ? Utils::toDouble(row[8]) : 0.0;
            double dHoa  = row[9] ? Utils::toDouble(row[9]) : 0.0;
            string msv   = row[10] ? row[10] : "";
            string lsh   = row[11] ? row[11] : "";
            string ntt   = row[12] ? row[12] : "";
            int nvtt     = row[13] ? atoi(row[13]) : 0;
            string nt    = row[14] ? row[14] : "";
            string nsua  = row[15] ? row[15] : "";

            ThiSinh ts(cccd, ten, ns, que, gt, sbd, dToan, dLy, dHoa, nam);
            ts.setMaSinhVien(msv);
            ts.setLopSinhHoat(lsh);
            ts.setNganhTrungTuyen(ntt);
            ts.setNguyenVongTrungTuyen(nvtt);
            ts.setNgayTao(nt);
            ts.setNgaySua(nsua);
            store.dsThiSinh.push_back(ts);
        }
        store.db.freeResult(resTS);
    }

    NguyenVongService(store).docTatCaTuMySQL();
    return true;
}

bool ThiSinhService::luuDuLieuVaoMySQL() {
    if (!store.db.isConnected()) return false;

    store.db.beginTransaction();
    CauHinhService(store).luuCauHinhLenMySQL();

    TinhThanhService tinhSvc(store);
    GioiTinhService gtSvc(store);

    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        const ThiSinh& ts = store.dsThiSinh[i];
        string maQue = tinhSvc.layMa(ts.getQueQuan());
        string maGT = gtSvc.layMa(ts.getGioiTinh());

        string sqlNguoi = "INSERT INTO `nguoi` (`soCCCD`, `hoTen`, `ngaySinh`, `queQuan`, `gioiTinh`) VALUES ('" +
                          store.db.escape(ts.getSoCCCD()) + "', '" +
                          store.db.escape(ts.getHoTen()) + "', '" +
                          store.db.escape(ts.getNgaySinh()) + "', '" +
                          store.db.escape(maQue) + "', '" +
                          store.db.escape(maGT) + "') " +
                          "ON DUPLICATE KEY UPDATE `hoTen`=VALUES(`hoTen`), `ngaySinh`=VALUES(`ngaySinh`), "
                          "`queQuan`=VALUES(`queQuan`), `gioiTinh`=VALUES(`gioiTinh`);";
        store.db.execute(sqlNguoi);

        stringstream ssToan, ssLy, ssHoa, ssNamTS;
        ssToan << fixed << setprecision(2) << ts.getDiemToan();
        ssLy << fixed << setprecision(2) << ts.getDiemLy();
        ssHoa << fixed << setprecision(2) << ts.getDiemHoa();
        ssNamTS << ts.getNamTuyenSinh();

        string msvVal = ts.getMaSinhVien().empty() ? "NULL" : ("'" + store.db.escape(ts.getMaSinhVien()) + "'");
        string lshVal = ts.getLopSinhHoat().empty() ? "NULL" : ("'" + store.db.escape(ts.getLopSinhHoat()) + "'");
        string nttVal = ts.getNganhTrungTuyen().empty() ? "NULL" : ("'" + store.db.escape(ts.getNganhTrungTuyen()) + "'");
        string nvttVal = to_string(ts.getNguyenVongTrungTuyen());

        string sqlTS = "INSERT INTO `thisinh` (`soBaoDanh`, `soCCCD`, `namTuyenSinh`, `diemToan`, `diemLy`, `diemHoa`, "
                       "`maSinhVien`, `lopSinhHoat`, `nganhTrungTuyen`, `nguyenVongTrungTuyen`) VALUES ('" +
                       store.db.escape(ts.getSoBaoDanh()) + "', '" +
                       store.db.escape(ts.getSoCCCD()) + "', " +
                       ssNamTS.str() + ", " +
                       ssToan.str() + ", " + ssLy.str() + ", " + ssHoa.str() + ", " +
                       msvVal + ", " + lshVal + ", " + nttVal + ", " + nvttVal + ") " +
                       "ON DUPLICATE KEY UPDATE `namTuyenSinh`=VALUES(`namTuyenSinh`), `diemToan`=VALUES(`diemToan`), "
                       "`diemLy`=VALUES(`diemLy`), `diemHoa`=VALUES(`diemHoa`), `maSinhVien`=VALUES(`maSinhVien`), "
                       "`lopSinhHoat`=VALUES(`lopSinhHoat`), `nganhTrungTuyen`=VALUES(`nganhTrungTuyen`), `nguyenVongTrungTuyen`=VALUES(`nguyenVongTrungTuyen`);";
        store.db.execute(sqlTS);

        store.db.execute("DELETE FROM `nguyen_vong` WHERE `soBaoDanh`='" + store.db.escape(ts.getSoBaoDanh()) + "';");
        const Vector<NguyenVong>& dsNV = ts.getDsNguyenVong();
        for (size_t j = 0; j < dsNV.size(); ++j) {
            string sqlNV = "INSERT INTO `nguyen_vong` (`soBaoDanh`, `thuTuNV`, `maNganh`, `trangThai`) VALUES ('" +
                           store.db.escape(ts.getSoBaoDanh()) + "', " +
                           to_string(dsNV[j].thuTuNV) + ", '" +
                           store.db.escape(dsNV[j].maNganh) + "', '" +
                           store.db.escape(dsNV[j].trangThai) + "');";
            store.db.execute(sqlNV);
        }
    }

    return store.db.commit();
}

bool ThiSinhService::khoiTaoDuLieuMauMySQL() {
    if (!store.db.isConnected()) return false;
    bool ok = store.db.seedDefaultData();
    if (ok) docDuLieuTuMySQL();
    return ok;
}

bool ThiSinhService::importDuLieuMau100(const string& filePath) {
    if (!store.db.isConnected()) return false;
    bool ok = store.db.executeScript(filePath);
    if (ok) docDuLieuTuMySQL();
    return ok;
}

string ThiSinhService::sinhSoBaoDanhMoi() const {
    int maxId = 0;
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        string sbd = store.dsThiSinh[i].getSoBaoDanh();
        if (sbd.length() >= 4 && Utils::toUpper(sbd.substr(0, 3)) == "DUT") {
            try {
                int num = stoi(sbd.substr(3));
                if (num > maxId) maxId = num;
            } catch (...) {}
        }
    }
    int nextId = maxId + 1;
    stringstream ss;
    ss << "DUT" << setfill('0') << setw(3) << nextId;
    return ss.str();
}

int ThiSinhService::timViTriTheoSBD(const string& sbd) const {
    string target = Utils::toUpper(Utils::trim(sbd));
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        if (Utils::toUpper(store.dsThiSinh[i].getSoBaoDanh()) == target) {
            return (int)i;
        }
    }
    return -1;
}

int ThiSinhService::timViTriTheoCCCD(const string& cccd) const {
    string target = Utils::trim(cccd);
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        if (store.dsThiSinh[i].getSoCCCD() == target) {
            return (int)i;
        }
    }
    return -1;
}

Vector<ThiSinh> ThiSinhService::timTheoTen(const string& ten) const {
    Vector<ThiSinh> res;
    string target = Utils::toLower(Utils::trim(ten));
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        if (Utils::containsIgnoreCase(store.dsThiSinh[i].getHoTen(), target)) {
            res.push_back(store.dsThiSinh[i]);
        }
    }
    return res;
}

Vector<ThiSinh> ThiSinhService::timTheoQueQuan(const string& que) const {
    Vector<ThiSinh> res;
    string target = Utils::toLower(Utils::trim(que));
    TinhThanhService tinhSvc(store);
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        string tenQue = tinhSvc.layTen(store.dsThiSinh[i].getQueQuan());
        if (Utils::containsIgnoreCase(store.dsThiSinh[i].getQueQuan(), target) ||
            Utils::containsIgnoreCase(tenQue, target)) {
            res.push_back(store.dsThiSinh[i]);
        }
    }
    return res;
}

bool ThiSinhService::them(const ThiSinh& ts) {
    if (timViTriTheoSBD(ts.getSoBaoDanh()) != -1) return false;
    if (timViTriTheoCCCD(ts.getSoCCCD()) != -1) return false;
    if (!Utils::kiemTraDuTuoi(ts.getNgaySinh(), AdmissionConst::TUOI_TOI_THIEU)) return false;

    TinhThanhService tinhSvc(store);
    GioiTinhService gtSvc(store);
    if (!tinhSvc.kiemTraHopLe(ts.getQueQuan())) return false;
    if (!gtSvc.kiemTraHopLe(ts.getGioiTinh())) return false;

    ThiSinh chuanHoa = ts;
    string maQue = tinhSvc.layMa(ts.getQueQuan());
    string maGT = gtSvc.layMa(ts.getGioiTinh());
    chuanHoa.setQueQuan(maQue);
    chuanHoa.setGioiTinh(maGT);
    string curTime = Utils::getCurrentDateTime();
    chuanHoa.setNgayTao(curTime);
    chuanHoa.setNgaySua(curTime);

    store.dsThiSinh.insert(0, chuanHoa);

    if (store.db.isConnected()) {
        store.db.beginTransaction();
        string sqlNguoi = "INSERT INTO `nguoi` (`soCCCD`, `hoTen`, `ngaySinh`, `queQuan`, `gioiTinh`) VALUES ('" +
                          store.db.escape(chuanHoa.getSoCCCD()) + "', '" +
                          store.db.escape(chuanHoa.getHoTen()) + "', '" +
                          store.db.escape(chuanHoa.getNgaySinh()) + "', '" +
                          store.db.escape(maQue) + "', '" +
                          store.db.escape(maGT) + "') " +
                          "ON DUPLICATE KEY UPDATE `hoTen`=VALUES(`hoTen`), `ngaySinh`=VALUES(`ngaySinh`), "
                          "`queQuan`=VALUES(`queQuan`), `gioiTinh`=VALUES(`gioiTinh`);";
        store.db.execute(sqlNguoi);

        stringstream ssToan, ssLy, ssHoa, ssNam;
        ssToan << fixed << setprecision(2) << chuanHoa.getDiemToan();
        ssLy << fixed << setprecision(2) << chuanHoa.getDiemLy();
        ssHoa << fixed << setprecision(2) << chuanHoa.getDiemHoa();
        ssNam << chuanHoa.getNamTuyenSinh();

        string msvVal = chuanHoa.getMaSinhVien().empty() ? "NULL" : ("'" + store.db.escape(chuanHoa.getMaSinhVien()) + "'");
        string lshVal = chuanHoa.getLopSinhHoat().empty() ? "NULL" : ("'" + store.db.escape(chuanHoa.getLopSinhHoat()) + "'");
        string nttVal = chuanHoa.getNganhTrungTuyen().empty() ? "NULL" : ("'" + store.db.escape(chuanHoa.getNganhTrungTuyen()) + "'");
        string nvttVal = to_string(chuanHoa.getNguyenVongTrungTuyen());

        string sqlTS = "INSERT INTO `thisinh` (`soBaoDanh`, `soCCCD`, `namTuyenSinh`, `diemToan`, `diemLy`, `diemHoa`, "
                       "`maSinhVien`, `lopSinhHoat`, `nganhTrungTuyen`, `nguyenVongTrungTuyen`, `ngayTao`, `ngaySua`) VALUES ('" +
                       store.db.escape(chuanHoa.getSoBaoDanh()) + "', '" +
                       store.db.escape(chuanHoa.getSoCCCD()) + "', " +
                       ssNam.str() + ", " +
                       ssToan.str() + ", " + ssLy.str() + ", " + ssHoa.str() + ", " +
                       msvVal + ", " + lshVal + ", " + nttVal + ", " + nvttVal + ", NOW(), NOW()) " +
                       "ON DUPLICATE KEY UPDATE `diemToan`=VALUES(`diemToan`), `diemLy`=VALUES(`diemLy`), `diemHoa`=VALUES(`diemHoa`), `ngaySua`=NOW();";
        store.db.execute(sqlTS);

        const Vector<NguyenVong>& dsNV = chuanHoa.getDsNguyenVong();
        for (size_t j = 0; j < dsNV.size(); ++j) {
            string sqlNV = "INSERT INTO `nguyen_vong` (`soBaoDanh`, `thuTuNV`, `maNganh`, `trangThai`) VALUES ('" +
                           store.db.escape(chuanHoa.getSoBaoDanh()) + "', " +
                           to_string(dsNV[j].thuTuNV) + ", '" +
                           store.db.escape(dsNV[j].maNganh) + "', '" +
                           store.db.escape(dsNV[j].trangThai) + "');";
            store.db.execute(sqlNV);
        }

        store.db.commit();
    }
    return true;
}

bool ThiSinhService::capNhat(const ThiSinh& ts) {
    int idx = timViTriTheoSBD(ts.getSoBaoDanh());
    if (idx == -1) idx = timViTriTheoCCCD(ts.getSoCCCD());
    if (idx == -1) return false;

    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        if ((int)i != idx && store.dsThiSinh[i].getSoCCCD() == ts.getSoCCCD()) return false;
    }
    if (!Utils::kiemTraDuTuoi(ts.getNgaySinh(), AdmissionConst::TUOI_TOI_THIEU)) return false;

    TinhThanhService tinhSvc(store);
    GioiTinhService gtSvc(store);
    if (!tinhSvc.kiemTraHopLe(ts.getQueQuan())) return false;
    if (!gtSvc.kiemTraHopLe(ts.getGioiTinh())) return false;

    ThiSinh chuanHoa = ts;
    string maQue = tinhSvc.layMa(ts.getQueQuan());
    string maGT = gtSvc.layMa(ts.getGioiTinh());
    chuanHoa.setQueQuan(maQue);
    chuanHoa.setGioiTinh(maGT);
    chuanHoa.setNgaySua(Utils::getCurrentDateTime());

    store.dsThiSinh.erase(idx);
    store.dsThiSinh.insert(0, chuanHoa);

    if (store.db.isConnected()) {
        store.db.beginTransaction();
        string sqlNguoi = "UPDATE `nguoi` SET `hoTen`='" + store.db.escape(chuanHoa.getHoTen()) + "', " +
                          "`ngaySinh`='" + store.db.escape(chuanHoa.getNgaySinh()) + "', " +
                          "`queQuan`='" + store.db.escape(maQue) + "', " +
                          "`gioiTinh`='" + store.db.escape(maGT) + "' " +
                          "WHERE `soCCCD`='" + store.db.escape(chuanHoa.getSoCCCD()) + "';";
        store.db.execute(sqlNguoi);

        stringstream ssToan, ssLy, ssHoa;
        ssToan << fixed << setprecision(2) << chuanHoa.getDiemToan();
        ssLy << fixed << setprecision(2) << chuanHoa.getDiemLy();
        ssHoa << fixed << setprecision(2) << chuanHoa.getDiemHoa();

        string msvVal = chuanHoa.getMaSinhVien().empty() ? "NULL" : ("'" + store.db.escape(chuanHoa.getMaSinhVien()) + "'");
        string lshVal = chuanHoa.getLopSinhHoat().empty() ? "NULL" : ("'" + store.db.escape(chuanHoa.getLopSinhHoat()) + "'");
        string nttVal = chuanHoa.getNganhTrungTuyen().empty() ? "NULL" : ("'" + store.db.escape(chuanHoa.getNganhTrungTuyen()) + "'");

        string sqlTS = "UPDATE `thisinh` SET `diemToan`=" + ssToan.str() + ", " +
                       "`diemLy`=" + ssLy.str() + ", " +
                       "`diemHoa`=" + ssHoa.str() + ", " +
                       "`namTuyenSinh`=" + to_string(chuanHoa.getNamTuyenSinh()) + ", " +
                       "`maSinhVien`=" + msvVal + ", " +
                       "`lopSinhHoat`=" + lshVal + ", " +
                       "`nganhTrungTuyen`=" + nttVal + ", " +
                       "`nguyenVongTrungTuyen`=" + to_string(chuanHoa.getNguyenVongTrungTuyen()) + ", " +
                       "`ngaySua`=NOW() " +
                       "WHERE `soBaoDanh`='" + store.db.escape(chuanHoa.getSoBaoDanh()) + "';";
        store.db.execute(sqlTS);

        store.db.execute("DELETE FROM `nguyen_vong` WHERE `soBaoDanh`='" + store.db.escape(chuanHoa.getSoBaoDanh()) + "';");
        const Vector<NguyenVong>& dsNV = chuanHoa.getDsNguyenVong();
        for (size_t j = 0; j < dsNV.size(); ++j) {
            string sqlNV = "INSERT INTO `nguyen_vong` (`soBaoDanh`, `thuTuNV`, `maNganh`, `trangThai`) VALUES ('" +
                           store.db.escape(chuanHoa.getSoBaoDanh()) + "', " +
                           to_string(dsNV[j].thuTuNV) + ", '" +
                           store.db.escape(dsNV[j].maNganh) + "', '" +
                           store.db.escape(dsNV[j].trangThai) + "');";
            store.db.execute(sqlNV);
        }

        store.db.commit();
    }
    return true;
}

bool ThiSinhService::xoa(const string& sbdHoacCCCD) {
    int idx = timViTriTheoSBD(sbdHoacCCCD);
    if (idx == -1) idx = timViTriTheoCCCD(sbdHoacCCCD);
    if (idx == -1) return false;

    string cccdXoa = store.dsThiSinh[idx].getSoCCCD();
    store.dsThiSinh.erase(idx);

    if (store.db.isConnected()) {
        store.db.beginTransaction();
        store.db.execute("DELETE FROM `nguoi` WHERE `soCCCD`='" + store.db.escape(cccdXoa) + "';");
        store.db.commit();
    }
    return true;
}

void ThiSinhService::sapXepTheoTongDiemGiamDan() { store.dsThiSinh.sort(cmpTongDiemGiam); }
void ThiSinhService::sapXepTheoTenAZ()           { store.dsThiSinh.sort(cmpTenAZ); }
void ThiSinhService::sapXepTheoSBDTangDan()      { store.dsThiSinh.sort(cmpSBDTang); }

Vector<ThiSinh> ThiSinhService::layDanhSachPhanTrang(const FilterThiSinhParams& params, int& totalRecords) {
    Vector<ThiSinh> result;
    int pageIndex = params.pageIndex;
    int pageSize = params.pageSize;
    if (pageIndex < 1) pageIndex = 1;
    if (pageSize <= 0) pageSize = AdmissionConst::PAGE_SIZE_DEFAULT;

    string kw = Utils::trim(params.keyword);

    if (store.db.isConnected()) {
        string whereClause = "WHERE 1=1 ";
        if (!kw.empty()) {
            string escKw = store.db.escape(kw);
            whereClause += "AND (ts.soBaoDanh LIKE '%" + escKw + "%' "
                           "OR n.soCCCD LIKE '%" + escKw + "%' "
                           "OR n.hoTen LIKE '%" + escKw + "%' "
                           "OR n.queQuan LIKE '%" + escKw + "%' "
                           "OR tt.tenTinh LIKE '%" + escKw + "%') ";
        }

        if (params.filterStatus == 1) {
            whereClause += "AND (ts.nganhTrungTuyen IS NOT NULL AND ts.nganhTrungTuyen != '' AND ts.nguyenVongTrungTuyen > 0) ";
        } else if (params.filterStatus == 2) {
            whereClause += "AND (ts.nganhTrungTuyen IS NULL OR ts.nganhTrungTuyen = '' OR ts.nguyenVongTrungTuyen = 0) ";
        }

        if (params.filterNam > 0) {
            whereClause += "AND ts.namTuyenSinh = " + to_string(params.filterNam) + " ";
        }
        if (!params.filterKhoa.empty()) {
            whereClause += "AND dmn.maKhoa = '" + store.db.escape(params.filterKhoa) + "' ";
        }
        if (!params.filterNganh.empty()) {
            whereClause += "AND ts.nganhTrungTuyen = '" + store.db.escape(params.filterNganh) + "' ";
        }
        if (!params.filterLop.empty()) {
            whereClause += "AND ts.lopSinhHoat = '" + store.db.escape(params.filterLop) + "' ";
        }

        string fromJoinClause = "FROM `thisinh` ts "
                               "JOIN `nguoi` n ON ts.soCCCD = n.soCCCD "
                               "LEFT JOIN `tinh_thanh` tt ON n.queQuan = tt.maTinh "
                               "LEFT JOIN `danh_muc_nganh` dmn ON ts.nganhTrungTuyen = dmn.maNganh ";

        string countSql = "SELECT COUNT(*) " + fromJoinClause + whereClause + ";";
        MYSQL_RES* resCount = store.db.query(countSql);
        totalRecords = 0;
        if (resCount) {
            MYSQL_ROW rCount = mysql_fetch_row(resCount);
            if (rCount && rCount[0]) totalRecords = atoi(rCount[0]);
            store.db.freeResult(resCount);
        }

        if (totalRecords == 0) return result;

        int totalPages = (totalRecords + pageSize - 1) / pageSize;
        if (pageIndex > totalPages) pageIndex = totalPages;
        int offset = (pageIndex - 1) * pageSize;

        string sortDir = params.sortAsc ? "ASC" : "DESC";
        string sortColName = "ts.ngaySua";
        switch (params.sortCol) {
            case 0: sortColName = "ts.ngaySua"; break;
            case 1: sortColName = "ts.soBaoDanh"; break;
            case 2: sortColName = "n.soCCCD"; break;
            case 3: sortColName = "n.hoTen"; break;
            case 4: sortColName = "n.ngaySinh"; break;
            case 5: sortColName = "n.queQuan"; break;
            case 6: sortColName = "n.gioiTinh"; break;
            case 7: sortColName = "ts.diemToan"; break;
            case 8: sortColName = "ts.diemLy"; break;
            case 9: sortColName = "ts.diemHoa"; break;
            case 10: sortColName = "(ts.diemToan + ts.diemLy + ts.diemHoa)"; break;
            case 11: sortColName = "ts.nguyenVongTrungTuyen"; break;
            case 12: sortColName = "dmn.maKhoa"; break;
            case 13: sortColName = "ts.nganhTrungTuyen"; break;
            case 14: sortColName = "ts.lopSinhHoat"; break;
            case 15: sortColName = "ts.maSinhVien"; break;
            default: sortColName = "ts.ngaySua"; break;
        }
        string orderBy = (params.sortCol == 0)
            ? "ORDER BY ts.ngaySua DESC, ts.ngayTao DESC, ts.soBaoDanh ASC "
            : ("ORDER BY " + sortColName + " " + sortDir + ", ts.soBaoDanh ASC ");

        stringstream ssQuery;
        ssQuery << "SELECT ts.soBaoDanh, n.soCCCD, n.hoTen, n.ngaySinh, n.queQuan, n.gioiTinh, "
                << "       ts.namTuyenSinh, ts.diemToan, ts.diemLy, ts.diemHoa, "
                << "       ts.maSinhVien, ts.lopSinhHoat, ts.nganhTrungTuyen, ts.nguyenVongTrungTuyen, "
                << "       ts.ngayTao, ts.ngaySua "
                << fromJoinClause
                << whereClause
                << orderBy
                << "LIMIT " << pageSize << " OFFSET " << offset << ";";

        MYSQL_RES* resPage = store.db.query(ssQuery.str());
        if (resPage) {
            MYSQL_ROW row;
            string inSBDList = "";
            while ((row = mysql_fetch_row(resPage))) {
                string sbd   = row[0] ? row[0] : "";
                string cccd  = row[1] ? row[1] : "";
                string ten   = row[2] ? row[2] : "";
                string ns    = row[3] ? row[3] : "";
                string que   = row[4] ? row[4] : "";
                string gt    = row[5] ? row[5] : "";
                int nam      = row[6] ? atoi(row[6]) : AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
                double dToan = row[7] ? Utils::toDouble(row[7]) : 0.0;
                double dLy   = row[8] ? Utils::toDouble(row[8]) : 0.0;
                double dHoa  = row[9] ? Utils::toDouble(row[9]) : 0.0;
                string msv   = row[10] ? row[10] : "";
                string lsh   = row[11] ? row[11] : "";
                string ntt   = row[12] ? row[12] : "";
                int nvtt     = row[13] ? atoi(row[13]) : 0;
                string nt    = row[14] ? row[14] : "";
                string nsua  = row[15] ? row[15] : "";

                ThiSinh ts(cccd, ten, ns, que, gt, sbd, dToan, dLy, dHoa, nam);
                ts.setMaSinhVien(msv);
                ts.setLopSinhHoat(lsh);
                ts.setNganhTrungTuyen(ntt);
                ts.setNguyenVongTrungTuyen(nvtt);
                ts.setNgayTao(nt);
                ts.setNgaySua(nsua);
                result.push_back(ts);

                if (!inSBDList.empty()) inSBDList += ",";
                inSBDList += "'" + store.db.escape(sbd) + "'";
            }
            store.db.freeResult(resPage);

            if (!inSBDList.empty()) {
                string nvSql = "SELECT `id`, `soBaoDanh`, `thuTuNV`, `maNganh`, `trangThai` FROM `nguyen_vong` "
                               "WHERE `soBaoDanh` IN (" + inSBDList + ") "
                               "ORDER BY `soBaoDanh` ASC, `thuTuNV` ASC;";
                MYSQL_RES* resNV = store.db.query(nvSql);
                if (resNV) {
                    MYSQL_ROW rowNV;
                    while ((rowNV = mysql_fetch_row(resNV))) {
                        int nvId   = rowNV[0] ? atoi(rowNV[0]) : 0;
                        string sbd = rowNV[1] ? rowNV[1] : "";
                        int thuTu  = rowNV[2] ? atoi(rowNV[2]) : 1;
                        string mn  = rowNV[3] ? rowNV[3] : "";
                        string tt  = rowNV[4] ? rowNV[4] : AdmissionConst::TT_NV_DANG_XET;

                        for (size_t ri = 0; ri < result.size(); ++ri) {
                            if (result[ri].getSoBaoDanh() == sbd) {
                                result[ri].themNguyenVong(NguyenVong(nvId, sbd, thuTu, mn, tt));
                                break;
                            }
                        }
                    }
                    store.db.freeResult(resNV);
                }
            }
        }
        return result;
    }

    // Fallback In-Memory
    Vector<ThiSinh> filtered;
    string filterStr = Utils::toLower(kw);
    TinhThanhService tinhSvc(store);
    DanhMucNganhService nganhSvc(store);

    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        const ThiSinh& ts = store.dsThiSinh[i];
        string tenQue = tinhSvc.layTen(ts.getQueQuan());

        if (!filterStr.empty()) {
            bool match = Utils::containsIgnoreCase(ts.getSoBaoDanh(), filterStr) ||
                         Utils::containsIgnoreCase(ts.getSoCCCD(), filterStr) ||
                         Utils::containsIgnoreCase(ts.getHoTen(), filterStr) ||
                         Utils::containsIgnoreCase(ts.getQueQuan(), filterStr) ||
                         Utils::containsIgnoreCase(tenQue, filterStr);
            if (!match) continue;
        }

        bool pass = ts.daTrungTuyen();
        if (params.filterStatus == 1 && !pass) continue;
        if (params.filterStatus == 2 && pass) continue;
        if (params.filterNam > 0 && ts.getNamTuyenSinh() != params.filterNam) continue;
        if (!params.filterKhoa.empty()) {
            if (nganhSvc.layMaKhoaCuaNganh(ts.getNganhTrungTuyen()) != params.filterKhoa) continue;
        }
        if (!params.filterNganh.empty() && ts.getNganhTrungTuyen() != params.filterNganh) continue;
        if (!params.filterLop.empty() && ts.getLopSinhHoat() != params.filterLop) continue;

        filtered.push_back(ts);
    }

    for (size_t i = 0; i + 1 < filtered.size(); ++i) {
        for (size_t j = i + 1; j < filtered.size(); ++j) {
            bool shouldSwap = false;
            switch (params.sortCol) {
                case 0: shouldSwap = (filtered[i].getNgaySua() < filtered[j].getNgaySua()); break;
                case 1: shouldSwap = params.sortAsc ? (filtered[i].getSoBaoDanh() > filtered[j].getSoBaoDanh()) : (filtered[i].getSoBaoDanh() < filtered[j].getSoBaoDanh()); break;
                case 2: shouldSwap = params.sortAsc ? (filtered[i].getSoCCCD() > filtered[j].getSoCCCD()) : (filtered[i].getSoCCCD() < filtered[j].getSoCCCD()); break;
                case 3: shouldSwap = params.sortAsc ? (filtered[i].getHoTen() > filtered[j].getHoTen()) : (filtered[i].getHoTen() < filtered[j].getHoTen()); break;
                case 4: shouldSwap = params.sortAsc ? (filtered[i].getNgaySinh() > filtered[j].getNgaySinh()) : (filtered[i].getNgaySinh() < filtered[j].getNgaySinh()); break;
                case 5: shouldSwap = params.sortAsc ? (filtered[i].getQueQuan() > filtered[j].getQueQuan()) : (filtered[i].getQueQuan() < filtered[j].getQueQuan()); break;
                case 6: shouldSwap = params.sortAsc ? (filtered[i].getGioiTinh() > filtered[j].getGioiTinh()) : (filtered[i].getGioiTinh() < filtered[j].getGioiTinh()); break;
                case 7: shouldSwap = params.sortAsc ? (filtered[i].getDiemToan() > filtered[j].getDiemToan()) : (filtered[i].getDiemToan() < filtered[j].getDiemToan()); break;
                case 8: shouldSwap = params.sortAsc ? (filtered[i].getDiemLy() > filtered[j].getDiemLy()) : (filtered[i].getDiemLy() < filtered[j].getDiemLy()); break;
                case 9: shouldSwap = params.sortAsc ? (filtered[i].getDiemHoa() > filtered[j].getDiemHoa()) : (filtered[i].getDiemHoa() < filtered[j].getDiemHoa()); break;
                case 10: shouldSwap = params.sortAsc ? (filtered[i].tinhTongDiem() > filtered[j].tinhTongDiem()) : (filtered[i].tinhTongDiem() < filtered[j].tinhTongDiem()); break;
                case 11: shouldSwap = params.sortAsc ? (filtered[i].getNguyenVongTrungTuyen() > filtered[j].getNguyenVongTrungTuyen()) : (filtered[i].getNguyenVongTrungTuyen() < filtered[j].getNguyenVongTrungTuyen()); break;
                case 12: {
                    string mk1 = nganhSvc.layMaKhoaCuaNganh(filtered[i].getNganhTrungTuyen());
                    string mk2 = nganhSvc.layMaKhoaCuaNganh(filtered[j].getNganhTrungTuyen());
                    shouldSwap = params.sortAsc ? (mk1 > mk2) : (mk1 < mk2);
                    break;
                }
                case 13: shouldSwap = params.sortAsc ? (filtered[i].getNganhTrungTuyen() > filtered[j].getNganhTrungTuyen()) : (filtered[i].getNganhTrungTuyen() < filtered[j].getNganhTrungTuyen()); break;
                case 14: shouldSwap = params.sortAsc ? (filtered[i].getLopSinhHoat() > filtered[j].getLopSinhHoat()) : (filtered[i].getLopSinhHoat() < filtered[j].getLopSinhHoat()); break;
                case 15: shouldSwap = params.sortAsc ? (filtered[i].getMaSinhVien() > filtered[j].getMaSinhVien()) : (filtered[i].getMaSinhVien() < filtered[j].getMaSinhVien()); break;
                default: shouldSwap = params.sortAsc ? (filtered[i].getSoBaoDanh() > filtered[j].getSoBaoDanh()) : (filtered[i].getSoBaoDanh() < filtered[j].getSoBaoDanh()); break;
            }
            if (shouldSwap) {
                ThiSinh tmp = filtered[i];
                filtered[i] = filtered[j];
                filtered[j] = tmp;
            }
        }
    }

    totalRecords = (int)filtered.size();
    if (totalRecords == 0) return result;

    int totalPages = (totalRecords + pageSize - 1) / pageSize;
    if (pageIndex > totalPages) pageIndex = totalPages;
    int offset = (pageIndex - 1) * pageSize;
    int endIdx = offset + pageSize;
    if (endIdx > totalRecords) endIdx = totalRecords;

    for (int i = offset; i < endIdx; ++i) result.push_back(filtered[i]);
    return result;
}

Vector<ThiSinh> ThiSinhService::layDanhSachPhanTrang(
    int pageIndex, int pageSize, const string& keyword,
    int filterStatus, int sortType, int& totalRecords
) {
    FilterThiSinhParams params;
    params.pageIndex = pageIndex;
    params.pageSize = pageSize;
    params.keyword = keyword;
    params.filterStatus = filterStatus;
    if (sortType == 1) {
        params.sortCol = 10; params.sortAsc = false;
    } else if (sortType == 2) {
        params.sortCol = 3; params.sortAsc = true;
    } else {
        params.sortCol = 1; params.sortAsc = true;
    }
    return layDanhSachPhanTrang(params, totalRecords);
}

Vector<string> ThiSinhService::layDanhSachLopSinhHoat(const string& maKhoa, const string& maNganh) const {
    Vector<string> dsLop;
    if (store.db.isConnected()) {
        string sql = "SELECT DISTINCT ts.`lopSinhHoat` FROM `thisinh` ts ";
        if (!maKhoa.empty() && maNganh.empty()) {
            sql += "JOIN `danh_muc_nganh` dmn ON ts.`nganhTrungTuyen` = dmn.`maNganh` ";
        }
        sql += "WHERE ts.`lopSinhHoat` IS NOT NULL AND ts.`lopSinhHoat` != '' ";
        if (!maNganh.empty()) {
            sql += "AND ts.`nganhTrungTuyen` = '" + store.db.escape(maNganh) + "' ";
        } else if (!maKhoa.empty()) {
            sql += "AND dmn.`maKhoa` = '" + store.db.escape(maKhoa) + "' ";
        }
        sql += "ORDER BY ts.`lopSinhHoat` ASC;";

        MYSQL_RES* res = store.db.query(sql);
        if (res) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(res))) {
                if (row[0]) dsLop.push_back(string(row[0]));
            }
            store.db.freeResult(res);
            return dsLop;
        }
    }

    DanhMucNganhService nganhSvc(store);
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        string lop = store.dsThiSinh[i].getLopSinhHoat();
        if (lop.empty()) continue;
        string ntt = store.dsThiSinh[i].getNganhTrungTuyen();
        if (!maNganh.empty() && ntt != maNganh) continue;
        if (!maKhoa.empty() && nganhSvc.layMaKhoaCuaNganh(ntt) != maKhoa) continue;

        bool exists = false;
        for (size_t j = 0; j < dsLop.size(); ++j) {
            if (dsLop[j] == lop) { exists = true; break; }
        }
        if (!exists) dsLop.push_back(lop);
    }
    return dsLop;
}
