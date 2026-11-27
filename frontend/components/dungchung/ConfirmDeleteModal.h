#ifndef GUI_CONFIRM_DELETE_MODAL_H
#define GUI_CONFIRM_DELETE_MODAL_H

#include "backend/controller/QuanLyThiSinh.h"

struct AppUIState;

enum DeleteTargetType {
    DEL_NONE = 0,
    DEL_KHOA,
    DEL_NGANH,
    DEL_NTK,
    DEL_TINHTHANH,
    DEL_GIOITINH,
    DEL_THISINH
};

void RenderConfirmDeleteModal(QuanLyThiSinh& ql, AppUIState& st);

#endif // GUI_CONFIRM_DELETE_MODAL_H
