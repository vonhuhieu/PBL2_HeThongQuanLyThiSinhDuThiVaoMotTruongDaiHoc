#ifndef CTRL_KHOA_HOC_H
#define CTRL_KHOA_HOC_H

#include "backend/controller/QuanLyThiSinh.h"

class KhoaHocController {
private:
    QuanLyThiSinh& core;
public:
    explicit KhoaHocController(QuanLyThiSinh& ql) : core(ql) {}
    QuanLyThiSinh& backend() { return core; }
};

#endif // CTRL_KHOA_HOC_H