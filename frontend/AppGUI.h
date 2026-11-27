#ifndef APP_GUI_H
#define APP_GUI_H

#include "backend/controller/QuanLyThiSinh.h"
#include <string>

namespace AppGUI {
    // Khởi chạy ứng dụng giao diện đồ họa Dear ImGui
    int run(QuanLyThiSinh& ql);
}

#endif // APP_GUI_H
