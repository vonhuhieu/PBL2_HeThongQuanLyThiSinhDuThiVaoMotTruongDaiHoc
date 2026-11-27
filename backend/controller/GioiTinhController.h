#ifndef CTRL_GIOI_TINH_H
#define CTRL_GIOI_TINH_H

#include "backend/controller/QuanLyThiSinh.h"

class GioiTinhController {
private:
    QuanLyThiSinh& core;
public:
    explicit GioiTinhController(QuanLyThiSinh& ql) : core(ql) {}
    QuanLyThiSinh& backend() { return core; }
};

#endif // CTRL_GIOI_TINH_H