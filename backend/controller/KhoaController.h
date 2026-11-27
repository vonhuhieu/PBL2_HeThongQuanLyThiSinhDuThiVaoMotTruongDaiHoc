#ifndef CTRL_KHOA_H
#define CTRL_KHOA_H

#include "backend/controller/QuanLyThiSinh.h"

class KhoaController {
private:
    QuanLyThiSinh& core;
public:
    explicit KhoaController(QuanLyThiSinh& ql) : core(ql) {}
    QuanLyThiSinh& backend() { return core; }
};

#endif // CTRL_KHOA_H