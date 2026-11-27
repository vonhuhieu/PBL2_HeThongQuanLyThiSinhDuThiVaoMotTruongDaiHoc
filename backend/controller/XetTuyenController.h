#ifndef CTRL_XET_TUYEN_H
#define CTRL_XET_TUYEN_H

#include "backend/controller/QuanLyThiSinh.h"

class XetTuyenController {
private:
    QuanLyThiSinh& core;
public:
    explicit XetTuyenController(QuanLyThiSinh& ql) : core(ql) {}
    QuanLyThiSinh& backend() { return core; }
};

#endif // CTRL_XET_TUYEN_H