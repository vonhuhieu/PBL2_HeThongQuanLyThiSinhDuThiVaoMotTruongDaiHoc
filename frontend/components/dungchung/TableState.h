#ifndef GUI_TABLE_STATE_H
#define GUI_TABLE_STATE_H

#include <string>

struct PaginationState {
    int currentPage = 1;
    int pageSizeIndex = 0; // 0: 10, 1: 25, 2: 50, 3: 100
    int totalRecords = 0;
    int totalPages = 1;
    int targetJumpPage = 1;
    int sortCol = -1;      // -1: thu tu mac dinh (ngaySua DESC, ngayTao DESC)
    bool sortAsc = true;

    int getPageSize() const {
        static const int SIZES[] = { 10, 25, 50, 100 };
        if (pageSizeIndex < 0 || pageSizeIndex > 3) return 10;
        return SIZES[pageSizeIndex];
    }
    int getOffset() const {
        return (currentPage - 1) * getPageSize();
    }
    void updateTotal(int total) {
        totalRecords = total;
        int pSize = getPageSize();
        totalPages = (totalRecords + pSize - 1) / pSize;
        if (totalPages < 1) totalPages = 1;
        if (currentPage > totalPages) currentPage = totalPages;
        if (currentPage < 1) currentPage = 1;
    }
    void update(int total) { updateTotal(total); }
    void resetToFirstPage() {
        currentPage = 1;
        sortCol = -1;
        sortAsc = true;
    }
    std::string getRangeDisplay() const {
        if (totalRecords <= 0) return "Hien thi 0-0 tren tong 0 ban ghi";
        int start = getOffset() + 1;
        int end = getOffset() + getPageSize();
        if (end > totalRecords) end = totalRecords;
        return "Hien thi " + std::to_string(start) + "-" + std::to_string(end) +
               " tren tong " + std::to_string(totalRecords) + " ban ghi";
    }
};

struct ActionToolbarConfig {
    bool showAdd = true;
    bool showExport = true;
    bool showImport = true;
    std::string addLabel = "[+] Them moi";
    std::string exportLabel = "[ Xuat Excel ]";
    std::string importLabel = "[+] Import du lieu mau";
    std::string addTooltip = "Them moi ban ghi vao he thong";
    std::string exportTooltip = "Xuat toan bo du lieu ra file Excel (.xls) chuan dinh dang";
    std::string importTooltip = "Nap du lieu mau chuan DUT vao he thong";
};

#endif // GUI_TABLE_STATE_H
