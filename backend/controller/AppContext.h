#ifndef CONTROLLER_APP_CONTEXT_H
#define CONTROLLER_APP_CONTEXT_H

#include "backend/controller/QuanLyThiSinh.h"
#include "backend/controller/ThiSinhController.h"
#include "backend/controller/NguyenVongController.h"
#include "backend/controller/KhoaController.h"
#include "backend/controller/DanhMucNganhController.h"
#include "backend/controller/KhoaHocController.h"
#include "backend/controller/NganhTheoKhoaHocController.h"
#include "backend/controller/TinhThanhController.h"
#include "backend/controller/GioiTinhController.h"
#include "backend/controller/CauHinhController.h"
#include "backend/controller/XetTuyenController.h"
#include "backend/controller/BaoCaoController.h"

struct AppContext {
    QuanLyThiSinh& core;
    ThiSinhController          thiSinh;
    NguyenVongController       nguyenVong;
    KhoaController             khoa;
    DanhMucNganhController     danhMucNganh;
    KhoaHocController          khoaHoc;
    NganhTheoKhoaHocController nganhTheoKhoaHoc;
    TinhThanhController        tinhThanh;
    GioiTinhController         gioiTinh;
    CauHinhController          cauHinh;
    XetTuyenController         xetTuyen;
    BaoCaoController           baoCao;

    explicit AppContext(QuanLyThiSinh& ql)
        : core(ql), thiSinh(ql), nguyenVong(ql), khoa(ql), danhMucNganh(ql),
          khoaHoc(ql), nganhTheoKhoaHoc(ql), tinhThanh(ql), gioiTinh(ql),
          cauHinh(ql), xetTuyen(ql), baoCao(ql) {}
};

#endif // CONTROLLER_APP_CONTEXT_H