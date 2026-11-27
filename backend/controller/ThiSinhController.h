#ifndef CTRL_THI_SINH_H
#define CTRL_THI_SINH_H

#include "backend/controller/QuanLyThiSinh.h"

class ThiSinhController {
private:
    QuanLyThiSinh& core;
public:
    explicit ThiSinhController(QuanLyThiSinh& ql) : core(ql) {}
    QuanLyThiSinh& backend() { return core; }
};

#endif // CTRL_THI_SINH_H