#ifndef CTRL_NGANH_THEO_KHOA_HOC_H
#define CTRL_NGANH_THEO_KHOA_HOC_H

#include "backend/controller/QuanLyThiSinh.h"

class NganhTheoKhoaHocController {
private:
    QuanLyThiSinh& core;
public:
    explicit NganhTheoKhoaHocController(QuanLyThiSinh& ql) : core(ql) {}
    QuanLyThiSinh& backend() { return core; }
};

#endif // CTRL_NGANH_THEO_KHOA_HOC_H