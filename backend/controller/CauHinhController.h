#ifndef CTRL_CAU_HINH_H
#define CTRL_CAU_HINH_H

#include "backend/controller/QuanLyThiSinh.h"

class CauHinhController {
private:
    QuanLyThiSinh& core;
public:
    explicit CauHinhController(QuanLyThiSinh& ql) : core(ql) {}
    QuanLyThiSinh& backend() { return core; }
};

#endif // CTRL_CAU_HINH_H