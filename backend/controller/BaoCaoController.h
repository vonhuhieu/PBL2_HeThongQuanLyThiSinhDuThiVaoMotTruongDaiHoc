#ifndef CTRL_BAO_CAO_H
#define CTRL_BAO_CAO_H

#include "backend/controller/QuanLyThiSinh.h"

class BaoCaoController {
private:
    QuanLyThiSinh& core;
public:
    explicit BaoCaoController(QuanLyThiSinh& ql) : core(ql) {}
    QuanLyThiSinh& backend() { return core; }
};

#endif // CTRL_BAO_CAO_H