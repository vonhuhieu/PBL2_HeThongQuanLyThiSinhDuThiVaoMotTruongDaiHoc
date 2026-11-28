#ifndef SERVICE_BAO_CAO_H
#define SERVICE_BAO_CAO_H

#include "backend/common/DataStore.h"
#include "backend/query/ThiSinhQuery.h"
#include <string>

using namespace std;

class BaoCaoService {
private:
    DataStore& store;

public:
    explicit BaoCaoService(DataStore& s) : store(s) {}

    bool xuatBaoCaoExcel(const string& filePath, const FilterThiSinhParams& params, const string& tenKhoaFilter = "", const string& tenNganhFilter = "") const;
    bool xuatBangDuLieuExcel(const string& filePath, const string& title, const Vector<string>& headers, const Vector<Vector<string>>& rows) const;
    bool xuatBangDuLieuExcel(const string& filePath, const string& title, const Vector<string>& headers, const Vector<int>& colWidths, const Vector<Vector<string>>& rows, const Vector<string>& filterLines = Vector<string>(), const string& unitLabel = "ban ghi") const;
    bool xuatBaoCaoXetTuyen(const string& path = "data/ketqua_xettuyen.txt", double diemChuan = 22.0, const string& keyword = "") const;
    bool xuatBaoCaoThuKhoa(const string& path = "data/thukhoa.txt") const;
    bool xuatBaoCaoPhoDiem(const string& path = "data/thongke_phodiem.txt") const;
    bool xuatBaoCaoTrungTuyenDUT(const string& path = "data/danhsach_trungtuyen_dut.txt", int nam = 2026) const;
    bool xuatTatCaBaoCao() const;
};

#endif // SERVICE_BAO_CAO_H
