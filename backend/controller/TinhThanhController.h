#ifndef CTRL_TINH_THANH_H
#define CTRL_TINH_THANH_H

#include "backend/controller/QuanLyThiSinh.h"

class TinhThanhController {
private:
    QuanLyThiSinh& core;
public:
    explicit TinhThanhController(QuanLyThiSinh& ql) : core(ql) {}
    QuanLyThiSinh& backend() { return core; }
};

#endif // CTRL_TINH_THANH_H