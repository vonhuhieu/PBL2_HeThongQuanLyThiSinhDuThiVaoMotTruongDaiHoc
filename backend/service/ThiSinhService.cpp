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
#include "backend/repository/NguoiRepository.h"
#include "backend/repository/ThiSinhRepository.h"
#include "backend/repository/NguyenVongRepository.h"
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

    store.dsThiSinh = ThiSinhRepository(store.db).findAllJoined();
    NguyenVongService(store).docTatCaTuMySQL();
    return true;
}

bool ThiSinhService::luuDuLieuVaoMySQL() {
    if (!store.db.isConnected()) return false;

    store.db.beginTransaction();
    CauHinhService(store).luuCauHinhLenMySQL();

    TinhThanhService tinhSvc(store);
    GioiTinhService gtSvc(store);
    NguoiRepository nguoiRepo(store.db);
    ThiSinhRepository tsRepo(store.db);
    NguyenVongRepository nvRepo(store.db);

    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        ThiSinh chuanHoa = store.dsThiSinh[i];
        chuanHoa.setQueQuan(tinhSvc.layMa(chuanHoa.getQueQuan()));
        chuanHoa.setGioiTinh(gtSvc.layMa(chuanHoa.getGioiTinh()));

        nguoiRepo.upsert(chuanHoa);
        tsRepo.upsert(chuanHoa, false);
        nvRepo.replaceForSBD(chuanHoa.getSoBaoDanh(), chuanHoa.getDsNguyenVong());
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
    chuanHoa.setQueQuan(tinhSvc.layMa(ts.getQueQuan()));
    chuanHoa.setGioiTinh(gtSvc.layMa(ts.getGioiTinh()));
    string curTime = Utils::getCurrentDateTime();
    chuanHoa.setNgayTao(curTime);
    chuanHoa.setNgaySua(curTime);

    store.dsThiSinh.insert(0, chuanHoa);

    if (store.db.isConnected()) {
        store.db.beginTransaction();
        NguoiRepository(store.db).upsert(chuanHoa);
        ThiSinhRepository(store.db).upsert(chuanHoa, true);
        NguyenVongRepository(store.db).replaceForSBD(chuanHoa.getSoBaoDanh(), chuanHoa.getDsNguyenVong());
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
    chuanHoa.setQueQuan(tinhSvc.layMa(ts.getQueQuan()));
    chuanHoa.setGioiTinh(gtSvc.layMa(ts.getGioiTinh()));
    chuanHoa.setNgaySua(Utils::getCurrentDateTime());

    store.dsThiSinh.erase(idx);
    store.dsThiSinh.insert(0, chuanHoa);

    if (store.db.isConnected()) {
        store.db.beginTransaction();
        NguoiRepository(store.db).update(chuanHoa);
        ThiSinhRepository(store.db).update(chuanHoa);
        NguyenVongRepository(store.db).replaceForSBD(chuanHoa.getSoBaoDanh(), chuanHoa.getDsNguyenVong());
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
        NguoiRepository(store.db).removeByCCCD(cccdXoa);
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

    if (store.db.isConnected()) {
        ThiSinhRepository tsRepo(store.db);
        totalRecords = tsRepo.countFiltered(params);
        if (totalRecords == 0) return result;

        int totalPages = (totalRecords + pageSize - 1) / pageSize;
        if (pageIndex > totalPages) pageIndex = totalPages;

        result = tsRepo.findPageFiltered(params, pageIndex, pageSize);

        Vector<string> sbdList;
        for (size_t i = 0; i < result.size(); ++i) {
            sbdList.push_back(result[i].getSoBaoDanh());
        }
        Vector<NguyenVong> dsNV = NguyenVongRepository(store.db).findBySBDList(sbdList);
        for (size_t i = 0; i < dsNV.size(); ++i) {
            for (size_t ri = 0; ri < result.size(); ++ri) {
                if (result[ri].getSoBaoDanh() == dsNV[i].soBaoDanh) {
                    result[ri].themNguyenVong(dsNV[i]);
                    break;
                }
            }
        }
        return result;
    }

    // Fallback In-Memory
    string kw = Utils::trim(params.keyword);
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
    if (store.db.isConnected()) {
        return ThiSinhRepository(store.db).findDistinctLopSinhHoat(maKhoa, maNganh);
    }

    Vector<string> dsLop;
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
