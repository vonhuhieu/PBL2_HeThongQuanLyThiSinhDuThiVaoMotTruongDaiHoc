#ifndef QUERY_THI_SINH_QUERY_H
#define QUERY_THI_SINH_QUERY_H

#include <string>

using namespace std;

struct FilterThiSinhParams {
    int pageIndex;
    int pageSize;
    string keyword;
    int filterStatus;      // 0: Tat ca, 1: Trung tuyen, 2: Khong dat
    int filterNam;         // 0: Tat ca cac nam, hoac 2026, 2025...
    string filterKhoa;     // "" (Tat ca), hoac "CNTT", "CKHI"...
    string filterNganh;    // "" (Tat ca), hoac "7480201B"...
    string filterLop;      // "" (Tat ca), hoac "26TCLC_KHDL1"...
    int sortCol;           // 0: ngaySua DESC, 1: SBD, 2: CCCD, 3: Ten...
    bool sortAsc;          // true: Tang dan, false: Giam dan

    FilterThiSinhParams()
        : pageIndex(1), pageSize(10), keyword(""), filterStatus(0),
          filterNam(0), filterKhoa(""), filterNganh(""), filterLop(""),
          sortCol(1), sortAsc(true) {}
};

#endif // QUERY_THI_SINH_QUERY_H