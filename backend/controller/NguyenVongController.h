#ifndef CTRL_NGUYEN_VONG_H
#define CTRL_NGUYEN_VONG_H

#include "backend/controller/QuanLyThiSinh.h"

class NguyenVongController {
private:
    QuanLyThiSinh& core;
public:
    explicit NguyenVongController(QuanLyThiSinh& ql) : core(ql) {}
    QuanLyThiSinh& backend() { return core; }
};

#endif // CTRL_NGUYEN_VONG_H