#ifndef CTRL_DANH_MUC_NGANH_H
#define CTRL_DANH_MUC_NGANH_H

#include "backend/controller/QuanLyThiSinh.h"

class DanhMucNganhController {
private:
    QuanLyThiSinh& core;
public:
    explicit DanhMucNganhController(QuanLyThiSinh& ql) : core(ql) {}
    QuanLyThiSinh& backend() { return core; }
};

#endif // CTRL_DANH_MUC_NGANH_H