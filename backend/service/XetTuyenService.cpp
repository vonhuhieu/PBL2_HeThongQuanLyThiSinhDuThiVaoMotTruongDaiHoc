#include "backend/service/XetTuyenService.h"
#include "backend/service/KhoaService.h"
#include "backend/service/DanhMucNganhService.h"
#include "backend/service/NganhTheoKhoaHocService.h"
#include "backend/service/ThiSinhService.h"
#include "backend/repository/NganhTheoKhoaHocRepository.h"
#include <sstream>
#include <iomanip>
#include <cmath>
#include <map>

static bool cmpTongDiemGiamXT(const ThiSinh& a, const ThiSinh& b) {
    if (fabs(a.tinhTongDiem() - b.tinhTongDiem()) > 1e-9) {
        return a.tinhTongDiem() > b.tinhTongDiem();
    }
    if (fabs(a.getDiemToan() - b.getDiemToan()) > 1e-9) {
        return a.getDiemToan() > b.getDiemToan();
    }
    if (fabs(a.getDiemLy() - b.getDiemLy()) > 1e-9) {
        return a.getDiemLy() > b.getDiemLy();
    }
    if (fabs(a.getDiemHoa() - b.getDiemHoa()) > 1e-9) {
        return a.getDiemHoa() > b.getDiemHoa();
    }
    return a.getSoBaoDanh() < b.getSoBaoDanh();
}

// Ứng viên tham gia vòng lọc ảo Gale-Shapley (Deferred Acceptance) tại từng ngành
struct UngVienXetTuyen {
    int tsIdx;
    int nvIdx;
    int thuTuNV;
    double tongDiem;
    double diemToan;
    double diemLy;
    double diemHoa;
    string sbd;
};

// Tiêu chí xếp hạng chuẩn DUT: Tổng điểm ↓ -> Toán ↓ -> Thứ tự NV ↑ -> Lý ↓ -> Hóa ↓ -> SBD ↑
static bool cmpUngVienDUT(const UngVienXetTuyen& a, const UngVienXetTuyen& b) {
    if (fabs(a.tongDiem - b.tongDiem) > 1e-9) return a.tongDiem > b.tongDiem;
    if (fabs(a.diemToan - b.diemToan) > 1e-9) return a.diemToan > b.diemToan;
    if (a.thuTuNV != b.thuTuNV) return a.thuTuNV < b.thuTuNV;
    if (fabs(a.diemLy - b.diemLy) > 1e-9) return a.diemLy > b.diemLy;
    if (fabs(a.diemHoa - b.diemHoa) > 1e-9) return a.diemHoa > b.diemHoa;
    return a.sbd < b.sbd;
}

bool XetTuyenService::chayThuatToanXetTuyenVaChotDiemChuan(int namTuyenSinh) {
    // 1. Reset trạng thái trúng tuyển
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        if (store.dsThiSinh[i].getNamTuyenSinh() == namTuyenSinh) {
            store.dsThiSinh[i].setMaSinhVien("");
            store.dsThiSinh[i].setLopSinhHoat("");
            store.dsThiSinh[i].setNganhTrungTuyen("");
            store.dsThiSinh[i].setNguyenVongTrungTuyen(0);
            Vector<NguyenVong>& dsNV = store.dsThiSinh[i].getDsNguyenVong();
            for (size_t j = 0; j < dsNV.size(); ++j) {
                dsNV[j].trangThai = AdmissionConst::TT_NV_DANG_XET;
            }
        }
    }

    // 2. Thu thập chỉ tiêu từng ngành của khóa namTuyenSinh
    struct NganhQuotaTracker {
        string maNganh;
        int chiTieu;
        double diemChuanChot;
        double diemSanToiThieu;
        Vector<UngVienXetTuyen> dangGiu;
    };

    Vector<NganhQuotaTracker> trackers;
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == namTuyenSinh) {
            NganhQuotaTracker tr;
            tr.maNganh = store.dsNganhTheoKhoaHoc[i].maNganh;
            tr.chiTieu = store.dsNganhTheoKhoaHoc[i].chiTieu;
            tr.diemChuanChot = 0.0;
            tr.diemSanToiThieu = store.dsNganhTheoKhoaHoc[i].diemSanToiThieu;
            trackers.push_back(tr);
        }
    }

    // 3. Sắp xếp tổng điểm giảm dần (đồng bộ thứ tự hiển thị & xếp lớp)
    ThiSinhService tsSvc(store);
    tsSvc.sapXepTheoTongDiemGiamDan();

    // 4. Thuật toán Lọc ảo Gale-Shapley (Deferred Acceptance) — bình đẳng nguyện vọng theo điểm + tiêu chí phụ DUT
    size_t soTS = store.dsThiSinh.size();
    Vector<int> nextRound;
    Vector<bool> daDuocGiu;
    for (size_t i = 0; i < soTS; ++i) {
        nextRound.push_back(1);
        daDuocGiu.push_back(false);
    }

    bool coThayDoi = true;
    while (coThayDoi) {
        coThayDoi = false;

        // Pha A (Propose): Thí sinh đủ điều kiện chưa được ngành nào giữ tạm sẽ nộp vào NV ưu tiên kế tiếp
        for (size_t i = 0; i < soTS; ++i) {
            if (daDuocGiu[i]) continue;
            ThiSinh& ts = store.dsThiSinh[i];
            if (ts.getNamTuyenSinh() != namTuyenSinh) continue;
            if (ts.kiemTraDiemLiet(store.diemLietHienTai)) continue;

            Vector<NguyenVong>& dsNV = ts.getDsNguyenVong();
            while (nextRound[i] <= AdmissionConst::MAX_NGUYEN_VONG) {
                int targetRound = nextRound[i];
                int nvIdx = -1;
                for (size_t j = 0; j < dsNV.size(); ++j) {
                    if (dsNV[j].thuTuNV == targetRound) {
                        nvIdx = (int)j;
                        break;
                    }
                }
                if (nvIdx == -1) {
                    nextRound[i]++;
                    continue;
                }

                int trIdx = -1;
                for (size_t k = 0; k < trackers.size(); ++k) {
                    if (trackers[k].maNganh == dsNV[nvIdx].maNganh) {
                        trIdx = (int)k;
                        break;
                    }
                }

                if (trIdx == -1 || trackers[trIdx].chiTieu <= 0 ||
                    ts.tinhTongDiem() + 1e-9 < trackers[trIdx].diemSanToiThieu) {
                    dsNV[nvIdx].trangThai = AdmissionConst::TT_NV_KHONG_TRUNG;
                    nextRound[i]++;
                    continue;
                }

                UngVienXetTuyen uv;
                uv.tsIdx    = (int)i;
                uv.nvIdx    = nvIdx;
                uv.thuTuNV  = targetRound;
                uv.tongDiem = ts.tinhTongDiem();
                uv.diemToan = ts.getDiemToan();
                uv.diemLy   = ts.getDiemLy();
                uv.diemHoa  = ts.getDiemHoa();
                uv.sbd      = ts.getSoBaoDanh();

                trackers[trIdx].dangGiu.push_back(uv);
                daDuocGiu[i] = true;
                coThayDoi = true;
                break;
            }
        }

        // Pha B (Defer / Reject): Mỗi ngành lọc giữ đúng `chiTieu` ứng viên mạnh nhất theo tiêu chí phụ DUT
        for (size_t k = 0; k < trackers.size(); ++k) {
            if ((int)trackers[k].dangGiu.size() > trackers[k].chiTieu) {
                trackers[k].dangGiu.sort(cmpUngVienDUT);

                Vector<UngVienXetTuyen> giuLai;
                for (size_t m = 0; m < trackers[k].dangGiu.size(); ++m) {
                    const UngVienXetTuyen& uv = trackers[k].dangGiu[m];
                    if ((int)m < trackers[k].chiTieu) {
                        giuLai.push_back(uv);
                    } else {
                        // Loại ứng viên dư chỉ tiêu -> chuyển sang xét NV kế tiếp ở vòng sau
                        store.dsThiSinh[uv.tsIdx].getDsNguyenVong()[uv.nvIdx].trangThai = AdmissionConst::TT_NV_KHONG_TRUNG;
                        daDuocGiu[uv.tsIdx] = false;
                        nextRound[uv.tsIdx] = uv.thuTuNV + 1;
                        coThayDoi = true;
                    }
                }
                trackers[k].dangGiu = giuLai;
            }
        }
    }

    // 5. Chính thức chốt trạng thái TRUNG TUYEN cho các ứng viên trụ lại sau vòng lọc ảo
    for (size_t k = 0; k < trackers.size(); ++k) {
        if (!trackers[k].dangGiu.empty()) {
            trackers[k].dangGiu.sort(cmpUngVienDUT);
            double minAdmittedScore = trackers[k].dangGiu[0].tongDiem;
            for (size_t m = 0; m < trackers[k].dangGiu.size(); ++m) {
                const UngVienXetTuyen& uv = trackers[k].dangGiu[m];
                ThiSinh& ts = store.dsThiSinh[uv.tsIdx];
                ts.getDsNguyenVong()[uv.nvIdx].trangThai = AdmissionConst::TT_NV_TRUNG_TUYEN;
                ts.setNganhTrungTuyen(trackers[k].maNganh);
                ts.setNguyenVongTrungTuyen(uv.thuTuNV);
                if (uv.tongDiem < minAdmittedScore) minAdmittedScore = uv.tongDiem;
            }
            trackers[k].diemChuanChot = minAdmittedScore;
        } else {
            trackers[k].diemChuanChot = trackers[k].diemSanToiThieu;
        }

        for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
            if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == namTuyenSinh &&
                store.dsNganhTheoKhoaHoc[i].maNganh == trackers[k].maNganh) {
                store.dsNganhTheoKhoaHoc[i].diemChuanChot = trackers[k].diemChuanChot;
                break;
            }
        }
    }

    // 6. Đánh dấu nguyện vọng còn lại của thí sinh không trúng tuyển là KHONG_TRUNG_TUYEN
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        if (store.dsThiSinh[i].getNamTuyenSinh() == namTuyenSinh && !store.dsThiSinh[i].daTrungTuyen()) {
            Vector<NguyenVong>& dsNV = store.dsThiSinh[i].getDsNguyenVong();
            for (size_t j = 0; j < dsNV.size(); ++j) {
                if (dsNV[j].trangThai == AdmissionConst::TT_NV_DANG_XET) {
                    dsNV[j].trangThai = AdmissionConst::TT_NV_KHONG_TRUNG;
                }
            }
        }
    }

    // 7. Phân lớp sinh hoạt và sinh MSSV DUT 9 số
    tuDongXepLopSinhHoatDUT(namTuyenSinh);

    // 8. Đồng bộ kết quả lên MySQL qua tầng Repository
    if (store.db.isConnected()) {
        NganhTheoKhoaHocRepository ntkRepo(store.db);
        store.db.beginTransaction();
        for (size_t k = 0; k < trackers.size(); ++k) {
            ntkRepo.updateDiemChuanChot(namTuyenSinh, trackers[k].maNganh, trackers[k].diemChuanChot);
        }
        store.db.commit();
        tsSvc.luuDuLieuVaoMySQL();
    }

    return true;
}

string XetTuyenService::sinhMaSinhVienDUT(const string& maKhoaDUT, int nam, int stt) const {
    stringstream ss;
    int k2So = nam % 100;
    ss << maKhoaDUT << setfill('0') << setw(2) << k2So << setfill('0') << setw(4) << stt;
    return ss.str();
}

bool XetTuyenService::kiemTraDatDiemSanTheoNganh(int namTuyenSinh, double tongDiem, const Vector<string>& dsMaNganh, double& outMinDiemSan) const {
    NganhTheoKhoaHocService ntkSvc(store);
    bool coNganh = false;
    double minSan = store.diemSanMacDinh;
    for (size_t i = 0; i < dsMaNganh.size(); ++i) {
        if (dsMaNganh[i].empty()) continue;
        double sanNganh = ntkSvc.layDiemSan(namTuyenSinh, dsMaNganh[i]);
        if (!coNganh || sanNganh < minSan) {
            minSan = sanNganh;
            coNganh = true;
        }
    }
    outMinDiemSan = coNganh ? minSan : store.diemSanMacDinh;
    return (tongDiem + 1e-9 >= outMinDiemSan);
}

bool XetTuyenService::kiemTraDatDiemSanThiSinh(const ThiSinh& ts, double& outMinDiemSan) const {
    Vector<string> dsMaNganh;
    const Vector<NguyenVong>& dsNV = ts.getDsNguyenVong();
    for (size_t i = 0; i < dsNV.size(); ++i) {
        if (!dsNV[i].maNganh.empty()) {
            dsMaNganh.push_back(dsNV[i].maNganh);
        }
    }
    return kiemTraDatDiemSanTheoNganh(ts.getNamTuyenSinh(), ts.tinhTongDiem(), dsMaNganh, outMinDiemSan);
}

bool XetTuyenService::tuDongXepLopSinhHoatDUT(int namTuyenSinh) {
    int khoaHaiSo = namTuyenSinh % 100;
    KhoaService khoaSvc(store);
    NganhTheoKhoaHocService ntkSvc(store);

    // Bộ đếm STT liên tục theo từng Mã Khoa chuẩn DUT để đảm bảo MSSV duy nhất toàn khoa
    struct KhoaSttCounter {
        string maKhoaDUT;
        int nextStt;
    };
    Vector<KhoaSttCounter> khoaCounters;

    auto layVaTangSttTheoKhoa = [&](const string& maKhoaDUT) -> int {
        for (size_t c = 0; c < khoaCounters.size(); ++c) {
            if (khoaCounters[c].maKhoaDUT == maKhoaDUT) {
                return khoaCounters[c].nextStt++;
            }
        }
        KhoaSttCounter item;
        item.maKhoaDUT = maKhoaDUT;
        item.nextStt = 2;
        khoaCounters.push_back(item);
        return 1;
    };

    for (size_t n = 0; n < store.dsDanhMucNganh.size(); ++n) {
        string maNganh = store.dsDanhMucNganh[n].maNganh;
        string tienTo = store.dsDanhMucNganh[n].tienToLop;
        string maKhoa = store.dsDanhMucNganh[n].maKhoa;
        string maKhoaDUT = khoaSvc.layMaKhoaTheoChuanDUT(maKhoa);

        int quyHoachLop = ntkSvc.laySoLop(namTuyenSinh, maNganh);
        if (quyHoachLop < 1) quyHoachLop = 1;

        Vector<int> admittedIndices;
        for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
            if (store.dsThiSinh[i].getNamTuyenSinh() == namTuyenSinh &&
                store.dsThiSinh[i].getNganhTrungTuyen() == maNganh &&
                store.dsThiSinh[i].daTrungTuyen()) {
                admittedIndices.push_back((int)i);
            }
        }

        int N = (int)admittedIndices.size();
        if (N == 0) continue;

        // Fallback Safeguard: N < K => gom về 1 lớp duy nhất
        int K = quyHoachLop;
        if (N < K) K = 1;

        // Fair Remainder Distribution
        int baseSize = N / K;
        int remainder = N % K;
        int cutoff = remainder * (baseSize + 1);

        for (int j = 0; j < N; ++j) {
            int idx = admittedIndices[j];
            int sttTrongKhoa = layVaTangSttTheoKhoa(maKhoaDUT);

            int lopIndex = (j < cutoff)
                ? ((j / (baseSize + 1)) + 1)
                : (remainder + ((j - cutoff) / baseSize) + 1);

            string tenLop = to_string(khoaHaiSo) + tienTo + to_string(lopIndex);
            string msv = sinhMaSinhVienDUT(maKhoaDUT, namTuyenSinh, sttTrongKhoa);

            store.dsThiSinh[idx].setLopSinhHoat(tenLop);
            store.dsThiSinh[idx].setMaSinhVien(msv);
        }
    }

    return true;
}

Vector<ThiSinh> XetTuyenService::getDanhSachTrungTuyen(double diemChuan) const {
    Vector<ThiSinh> ketQua;
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        if (store.dsThiSinh[i].xetTrungTuyen(diemChuan, store.diemLietHienTai)) {
            ketQua.push_back(store.dsThiSinh[i]);
        }
    }
    ketQua.sort(cmpTongDiemGiamXT);
    return ketQua;
}

Vector<ThiSinh> XetTuyenService::getDanhSachThuKhoa(int namTuyenSinh) const {
    Vector<ThiSinh> thuKhoaList;
    if (store.dsThiSinh.empty()) return thuKhoaList;

    double maxDiem = -1.0;
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        if (namTuyenSinh > 0 && store.dsThiSinh[i].getNamTuyenSinh() != namTuyenSinh) continue;
        if (store.dsThiSinh[i].tinhTongDiem() > maxDiem) {
            maxDiem = store.dsThiSinh[i].tinhTongDiem();
        }
    }
    if (maxDiem < 0.0) return thuKhoaList;

    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        if (namTuyenSinh > 0 && store.dsThiSinh[i].getNamTuyenSinh() != namTuyenSinh) continue;
        if (store.dsThiSinh[i].tinhTongDiem() == maxDiem) {
            thuKhoaList.push_back(store.dsThiSinh[i]);
        }
    }
    return thuKhoaList;
}

void XetTuyenService::tinhThongKePhoDiem(int& mucThap, int& mucTB, int& mucKha, int& mucCao, int& mucRatCao) const {
    mucThap = mucTB = mucKha = mucCao = mucRatCao = 0;
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        double tong = store.dsThiSinh[i].tinhTongDiem();
        if (tong >= AdmissionConst::MOC_XUAT_SAC) mucRatCao++;
        else if (tong >= AdmissionConst::MOC_GIOI) mucCao++;
        else if (tong >= AdmissionConst::MOC_KHA) mucKha++;
        else if (tong >= AdmissionConst::MOC_TRUNG_BINH) mucTB++;
        else mucThap++;
    }
}

ThongKeTrungTuyen XetTuyenService::tinhThongKeTrungTuyen(int namTuyenSinh) const {
    ThongKeTrungTuyen tk;
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        const ThiSinh& ts = store.dsThiSinh[i];
        if (namTuyenSinh > 0 && ts.getNamTuyenSinh() != namTuyenSinh) continue;
        tk.tongThiSinh++;
        if (ts.daTrungTuyen()) {
            tk.soTrungTuyen++;
            int nv = ts.getNguyenVongTrungTuyen();
            if (nv == 1) tk.trungNV1++;
            else if (nv == 2) tk.trungNV2++;
            else if (nv == 3) tk.trungNV3++;
        } else {
            tk.soTruot++;
            if (ts.kiemTraDiemLiet(store.diemLietHienTai)) {
                tk.truotDiemLiet++;
            } else {
                double minSan = store.diemSanMacDinh;
                if (!kiemTraDatDiemSanThiSinh(ts, minSan)) {
                    tk.truotDiemSan++;
                } else {
                    tk.truotDiemChuan++;
                }
            }
        }
    }
    return tk;
}

Vector<ThongKeKhoaItem> XetTuyenService::tinhThongKeTheoKhoa(int namTuyenSinh) const {
    KhoaService khoaSvc(store);
    DanhMucNganhService dmnSvc(store);

    struct KhoaAgg {
        ThongKeKhoaItem item;
        double sumDiem;
        KhoaAgg() : sumDiem(0.0) {}
    };
    map<string, KhoaAgg> aggMap;

    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        const ThiSinh& ts = store.dsThiSinh[i];
        if ((namTuyenSinh > 0 && ts.getNamTuyenSinh() != namTuyenSinh) || !ts.daTrungTuyen()) continue;

        string maKhoa = dmnSvc.layMaKhoaCuaNganh(ts.getNganhTrungTuyen());
        if (maKhoa.empty()) maKhoa = "KHAC";

        KhoaAgg& agg = aggMap[maKhoa];
        double diem = ts.tinhTongDiem();
        if (agg.item.soTrungTuyen == 0) {
            agg.item.maKhoa = maKhoa;
            agg.item.tenKhoa = khoaSvc.layTen(maKhoa);
            agg.item.diemCaoNhat = diem;
            agg.item.diemThapNhat = diem;
            agg.item.dsThuKhoaKhoa.push_back(ts);
        } else {
            if (diem > agg.item.diemCaoNhat + 1e-9) {
                agg.item.diemCaoNhat = diem;
                agg.item.dsThuKhoaKhoa.clear();
                agg.item.dsThuKhoaKhoa.push_back(ts);
            } else if (fabs(diem - agg.item.diemCaoNhat) <= 1e-9) {
                agg.item.dsThuKhoaKhoa.push_back(ts);
            }
            if (diem < agg.item.diemThapNhat) {
                agg.item.diemThapNhat = diem;
            }
        }
        agg.item.soTrungTuyen++;
        agg.sumDiem += diem;
    }

    Vector<ThongKeKhoaItem> result;
    for (auto it = aggMap.begin(); it != aggMap.end(); ++it) {
        ThongKeKhoaItem item = it->second.item;
        if (item.soTrungTuyen > 0) {
            item.diemTrungBinh = it->second.sumDiem / item.soTrungTuyen;
        }
        result.push_back(item);
    }

    // Sắp xếp theo điểm Thủ khoa giảm dần, nếu bằng nhau thì theo số SV trúng tuyển giảm dần
    for (size_t a = 0; a + 1 < result.size(); ++a) {
        for (size_t b = a + 1; b < result.size(); ++b) {
            bool shouldSwap = false;
            if (fabs(result[a].diemCaoNhat - result[b].diemCaoNhat) > 1e-9) {
                shouldSwap = (result[a].diemCaoNhat < result[b].diemCaoNhat);
            } else if (result[a].soTrungTuyen != result[b].soTrungTuyen) {
                shouldSwap = (result[a].soTrungTuyen < result[b].soTrungTuyen);
            } else {
                shouldSwap = (result[a].maKhoa > result[b].maKhoa);
            }
            if (shouldSwap) {
                ThongKeKhoaItem tmp = result[a];
                result[a] = result[b];
                result[b] = tmp;
            }
        }
    }

    return result;
}
