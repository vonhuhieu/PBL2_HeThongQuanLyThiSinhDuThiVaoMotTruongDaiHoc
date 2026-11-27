#ifndef SERVICE_THI_SINH_H
#define SERVICE_THI_SINH_H

#include "backend/common/DataStore.h"
#include "backend/query/ThiSinhQuery.h"
#include <string>

using namespace std;

class ThiSinhService {
private:
    DataStore& store;

public:
    explicit ThiSinhService(DataStore& s) : store(s) {}

    // 1. Kết nối & đồng bộ CSDL MySQL
    bool ketNoiMySQL();
    void ngatKetNoiMySQL();
    bool docDuLieuTuMySQL();
    bool luuDuLieuVaoMySQL();
    bool khoiTaoDuLieuMauMySQL();
    bool importDuLieuMau100(const string& filePath);

    // 2. Tra cứu & Sinh mã SBD
    string sinhSoBaoDanhMoi() const;
    int timViTriTheoSBD(const string& sbd) const;
    int timViTriTheoCCCD(const string& cccd) const;
    Vector<ThiSinh> timTheoTen(const string& ten) const;
    Vector<ThiSinh> timTheoQueQuan(const string& que) const;

    // 3. CRUD Thí sinh
    bool them(const ThiSinh& ts);
    bool capNhat(const ThiSinh& ts);
    bool xoa(const string& sbdHoacCCCD);

    // 4. Sắp xếp
    void sapXepTheoTongDiemGiamDan();
    void sapXepTheoTenAZ();
    void sapXepTheoSBDTangDan();

    // 5. Phân trang Server-side / In-Memory & Lớp sinh hoạt
    Vector<ThiSinh> layDanhSachPhanTrang(const FilterThiSinhParams& params, int& totalRecords);
    Vector<ThiSinh> layDanhSachPhanTrang(
        int pageIndex, int pageSize, const string& keyword,
        int filterStatus, int sortType, int& totalRecords
    );
    Vector<string> layDanhSachLopSinhHoat(const string& maKhoa = "", const string& maNganh = "") const;
};

#endif // SERVICE_THI_SINH_H
