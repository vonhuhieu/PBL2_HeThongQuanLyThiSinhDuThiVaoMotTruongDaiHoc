#include "backend/service/XetTuyenService.h"
#include "backend/service/KhoaService.h"
#include "backend/service/NganhTheoKhoaHocService.h"
#include "backend/service/ThiSinhService.h"
#include <sstream>
#include <iomanip>

static bool cmpTongDiemGiamXT(const ThiSinh& a, const ThiSinh& b) {
    if (a.tinhTongDiem() != b.tinhTongDiem()) {
        return a.tinhTongDiem() > b.tinhTongDiem();
    }
    return a.getSoBaoDanh() < b.getSoBaoDanh();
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

    // 2. Thu thập chỉ tiêu từng ngành
    struct NganhQuotaTracker {
        string maNganh;
        int chiTieu;
        int daTuyen;
        double diemChuanChot;
        double diemSanToiThieu;
        Vector<int> tsIndices;
    };

    Vector<NganhQuotaTracker> trackers;
    for (size_t i = 0; i < store.dsNganhTheoKhoaHoc.size(); ++i) {
        if (store.dsNganhTheoKhoaHoc[i].namTuyenSinh == namTuyenSinh) {
            NganhQuotaTracker tr;
            tr.maNganh = store.dsNganhTheoKhoaHoc[i].maNganh;
            tr.chiTieu = store.dsNganhTheoKhoaHoc[i].chiTieu;
            tr.daTuyen = 0;
            tr.diemChuanChot = 0.0;
            tr.diemSanToiThieu = store.dsNganhTheoKhoaHoc[i].diemSanToiThieu;
            trackers.push_back(tr);
        }
    }

    // 3. Sắp xếp tổng điểm giảm dần
    ThiSinhService tsSvc(store);
    tsSvc.sapXepTheoTongDiemGiamDan();

    // 4. Lọc xét lần lượt NV1 -> NV2 -> NV3
    for (int round = 1; round <= AdmissionConst::MAX_NGUYEN_VONG; ++round) {
        for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
            ThiSinh& ts = store.dsThiSinh[i];
            if (ts.getNamTuyenSinh() != namTuyenSinh) continue;
            if (ts.daTrungTuyen()) continue;
            if (ts.kiemTraDiemLiet(store.diemLietHienTai)) continue;
            if (ts.tinhTongDiem() < store.diemSanMacDinh) continue;

            Vector<NguyenVong>& dsNV = ts.getDsNguyenVong();
            for (size_t j = 0; j < dsNV.size(); ++j) {
                if (dsNV[j].thuTuNV == round) {
                    string nganhDangKy = dsNV[j].maNganh;
                    for (size_t k = 0; k < trackers.size(); ++k) {
                        if (trackers[k].maNganh == nganhDangKy) {
                            if (ts.tinhTongDiem() >= trackers[k].diemSanToiThieu &&
                                trackers[k].daTuyen < trackers[k].chiTieu) {
                                dsNV[j].trangThai = AdmissionConst::TT_NV_TRUNG_TUYEN;
                                ts.setNganhTrungTuyen(nganhDangKy);
                                ts.setNguyenVongTrungTuyen(round);
                                trackers[k].daTuyen++;
                                trackers[k].tsIndices.push_back((int)i);
                            } else {
                                dsNV[j].trangThai = AdmissionConst::TT_NV_KHONG_TRUNG;
                            }
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }

    // 5. Đánh dấu nguyện vọng còn lại là KHONG_TRUNG_TUYEN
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

    // 6. Chốt điểm chuẩn
    for (size_t k = 0; k < trackers.size(); ++k) {
        if (trackers[k].daTuyen > 0) {
            double minAdmittedScore = 30.0;
            for (size_t m = 0; m < trackers[k].tsIndices.size(); ++m) {
                int idx = trackers[k].tsIndices[m];
                double s = store.dsThiSinh[idx].tinhTongDiem();
                if (s < minAdmittedScore) minAdmittedScore = s;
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

    // 7. Phân lớp sinh hoạt và sinh MSSV DUT 9 số
    tuDongXepLopSinhHoatDUT(namTuyenSinh);

    // 8. Đồng bộ kết quả lên MySQL
    if (store.db.isConnected()) {
        store.db.beginTransaction();
        for (size_t k = 0; k < trackers.size(); ++k) {
            stringstream ssDC;
            ssDC << fixed << setprecision(2) << trackers[k].diemChuanChot;
            string sqlN = "UPDATE `nganh_theo_khoa_hoc` SET `diemChuanChot`=" + ssDC.str() +
                          " WHERE `namTuyenSinh`=" + to_string(namTuyenSinh) +
                          " AND `maNganh`='" + store.db.escape(trackers[k].maNganh) + "';";
            store.db.execute(sqlN);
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

bool XetTuyenService::tuDongXepLopSinhHoatDUT(int namTuyenSinh) {
    int khoaHaiSo = namTuyenSinh % 100;
    KhoaService khoaSvc(store);
    NganhTheoKhoaHocService ntkSvc(store);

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
            int sttTrongNganh = j + 1;

            int lopIndex = (j < cutoff)
                ? ((j / (baseSize + 1)) + 1)
                : (remainder + ((j - cutoff) / baseSize) + 1);

            string tenLop = to_string(khoaHaiSo) + tienTo + to_string(lopIndex);
            string msv = sinhMaSinhVienDUT(maKhoaDUT, namTuyenSinh, sttTrongNganh);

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
            } else if (ts.tinhTongDiem() < store.diemSanMacDinh) {
                tk.truotDiemSan++;
            } else {
                tk.truotDiemChuan++;
            }
        }
    }
    return tk;
}
