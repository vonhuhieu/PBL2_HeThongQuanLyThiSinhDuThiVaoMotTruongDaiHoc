#ifndef QUAN_LY_THI_SINH_H
#define QUAN_LY_THI_SINH_H

#include "backend/common/DataStore.h"
#include "backend/query/ThiSinhQuery.h"
#include "backend/service/TinhThanhService.h"
#include "backend/service/GioiTinhService.h"
#include "backend/service/KhoaService.h"
#include "backend/service/DanhMucNganhService.h"
#include "backend/service/NganhTheoKhoaHocService.h"
#include "backend/service/CauHinhService.h"
#include "backend/service/NguyenVongService.h"
#include "backend/service/ThiSinhService.h"
#include "backend/service/XetTuyenService.h"
#include "backend/service/BaoCaoService.h"
#include <string>
#include <cstdlib>

using namespace std;

/**
 * @brief Thin Controller / Facade điều phối các yêu cầu từ Giao diện (GUI / Console)
 *        tới đúng tầng Service nghiệp vụ tương ứng (Thin Controller - Fat Service - SRP).
 *        Tuyệt đối không chứa SQL hay logic tính toán nghiệp vụ.
 */
class QuanLyThiSinh {
private:
    DataStore               store;
    TinhThanhService        tinhThanhService;
    GioiTinhService         gioiTinhService;
    KhoaService             khoaService;
    DanhMucNganhService     danhMucNganhService;
    NganhTheoKhoaHocService nganhTheoKhoaHocService;
    CauHinhService          cauHinhService;
    NguyenVongService       nguyenVongService;
    ThiSinhService          thiSinhService;
    XetTuyenService         xetTuyenService;
    BaoCaoService           baoCaoService;

public:
    QuanLyThiSinh();
    ~QuanLyThiSinh();

    // 1. Kết nối & Đồng bộ CSDL MySQL
    bool ketNoiMySQL();
    void ngatKetNoiMySQL();
    bool isMySQLConnected() const;
    MySQLConnector& getDB();
    const MySQLConnector& getDB() const;

    bool docDuLieuTuMySQL();
    bool luuDuLieuVaoMySQL();
    bool dongBoTuMySQL() { return docDuLieuTuMySQL(); }
    bool dongBoLenMySQL() { return luuDuLieuVaoMySQL(); }
    bool taiTatCaDuLieuTuDatabase() { return docDuLieuTuMySQL(); }
    bool khoiTaoDuLieuMauMySQL();
    bool importDuLieuMau100(const string& filePath = "sql/05_seed_sample_data.sql");

    // 2. Tra cứu & Sinh mã tự động
    string sinhSoBaoDanhMoi() const;
    int timViTriTheoSBD(const string& sbd) const;
    int timViTriTheoCCCD(const string& cccd) const;
    Vector<ThiSinh> timTheoTen(const string& ten) const;
    Vector<ThiSinh> timTheoQueQuan(const string& que) const;

    string layTenTinhThanh(const string& maHoacTen) const;
    string layMaTinhThanh(const string& tenHoacMa) const;
    string layTenGioiTinh(const string& maHoacTen) const;
    string layMaGioiTinh(const string& tenHoacMa) const;

    int timViTriKhoa(const string& maKhoa) const;
    int timViTriDanhMucNganh(const string& maNganh) const;
    int timViTriNganhTheoKhoaHoc(int nam, const string& maNganh) const;
    int timViTriTinhThanh(const string& maTinh) const;
    int timViTriGioiTinh(const string& maGioiTinh) const;
    string layTenKhoa(const string& maKhoa) const;
    string layMaKhoaTheoChuanDUT(const string& maKhoa) const;
    string layTenNganh(const string& maNganh) const;
    string layTienToLop(const string& maNganh) const;
    string layMaKhoaCuaNganh(const string& maNganh) const;
    int    layChiTieuNganh(int nam, const string& maNganh) const;
    int    laySoLopCuaNganh(int nam, const string& maNganh) const;
    double layDiemChuanNganh(int nam, const string& maNganh) const;

    bool kiemTraHopLeQueQuan(const string& maHoacTen) const;
    bool kiemTraHopLeGioiTinh(const string& maHoacTen) const;

    // 3. CRUD Thí sinh & Nguyện vọng
    bool themThiSinh(const ThiSinh& ts);
    bool capNhatThiSinh(const ThiSinh& ts);
    bool xoaThiSinh(const string& sbdHoacCCCD);
    bool capNhatNguyenVongThiSinh(const string& sbd, const Vector<NguyenVong>& dsNV);
    Vector<NguyenVong> layNguyenVongCuaThiSinh(const string& sbd) const;

    // 4. CRUD Danh mục Hệ thống
    bool themTinhThanh(const TinhThanh& tt);
    bool capNhatTinhThanh(const TinhThanh& tt);
    bool xoaTinhThanh(const string& ma);

    bool themGioiTinh(const GioiTinh& gt);
    bool capNhatGioiTinh(const GioiTinh& gt);
    bool xoaGioiTinh(const string& ma);

    bool themKhoa(const Khoa& k);
    bool capNhatKhoa(const Khoa& k);
    bool xoaKhoa(const string& maKhoa);

    bool themDanhMucNganh(const DanhMucNganh& dmn);
    bool capNhatDanhMucNganh(const DanhMucNganh& dmn);
    bool xoaDanhMucNganh(const string& maNganh);

    bool capNhatChiTieuNganh(int nam, const string& maNganh, int chiTieuMoi);
    bool capNhatChiTieuVaDiemSan(int nam, const string& maNganh, int chiTieuMoi, double diemSanMoi);
    bool capNhatChiTieuSoLopVaDiemSan(int nam, const string& maNganh, int chiTieuMoi, int soLopMoi, double diemSanMoi);
    bool themNganhTheoKhoaHoc(const NganhTheoKhoaHoc& ntk);
    bool xoaNganhTheoKhoaHoc(int nam, const string& maNganh);

    // 5. Sắp xếp
    void sapXepTheoTongDiemGiamDan();
    void sapXepTheoTenAZ();
    void sapXepTheoSBDTangDan();

    // 6. Tuyển sinh & Xếp lớp DUT
    bool chayThuatToanXetTuyenVaChotDiemChuan(int namTuyenSinh);
    bool tuDongXepLopSinhHoatDUT(int namTuyenSinh);
    string sinhMaSinhVienDUT(const string& maKhoaDUT, int nam, int stt) const;
    double layDiemSanNganh(int nam, const string& maNganh) const;
    bool kiemTraDatDiemSanTheoNganh(int namTuyenSinh, double tongDiem, const Vector<string>& dsMaNganh, double& outMinDiemSan) const;
    bool kiemTraDatDiemSanThiSinh(const ThiSinh& ts, double& outMinDiemSan) const;

    // 7. Cấu hình & Thống kê
    int    getNamTuyenSinhHienHanh() const;
    void   setNamTuyenSinhHienHanh(int nam);
    string getNamTuyenSinh() const { return to_string(getNamTuyenSinhHienHanh()); }
    void   setNamTuyenSinh(const string& nam) { setNamTuyenSinhHienHanh(atoi(nam.c_str())); }
    int    getSiSoLopChuan() const;
    void   setSiSoLopChuan(int siSo);
    double getDiemChuan() const;
    void   setDiemChuan(double dc);
    double getDiemLiet() const;
    void   setDiemLiet(double dl);
    double getDiemSanMacDinh() const;
    double getDiemSan() const { return getDiemSanMacDinh(); }
    void   setDiemSanMacDinh(double ds);
    string getTenTruong() const;
    void   setTenTruong(const string& truong);

    Vector<ThiSinh> getDanhSachTrungTuyen(double diemChuan) const;
    Vector<ThiSinh> getDanhSachThuKhoa(int namTuyenSinh = 0) const;
    void tinhThongKePhoDiem(int& mucThap, int& mucTB, int& mucKha, int& mucCao, int& mucRatCao) const;
    ThongKeTrungTuyen tinhThongKeTrungTuyen(int namTuyenSinh) const;
    Vector<ThongKeKhoaItem> tinhThongKeTheoKhoa(int namTuyenSinh) const;

    // 8. Xuất báo cáo Excel & Văn bản
    bool xuatBaoCaoExcel(const string& filePath, const FilterThiSinhParams& params, const string& tenKhoaFilter = "", const string& tenNganhFilter = "") const;
    bool xuatBangDuLieuExcel(const string& filePath, const string& title, const Vector<string>& headers, const Vector<Vector<string>>& rows) const;
    bool xuatBangDuLieuExcel(const string& filePath, const string& title, const Vector<string>& headers, const Vector<int>& colWidths, const Vector<Vector<string>>& rows, const Vector<string>& filterLines = Vector<string>(), const string& unitLabel = "ban ghi") const;
    bool xuatBaoCaoXetTuyen(const string& path = "data/ketqua_xettuyen.txt", double diemChuan = 22.0, const string& keyword = "") const;
    bool xuatBaoCaoThuKhoa(const string& path = "data/thukhoa.txt") const;
    bool xuatBaoCaoPhoDiem(const string& path = "data/thongke_phodiem.txt") const;
    bool xuatBaoCaoTrungTuyenDUT(const string& path = "data/danhsach_trungtuyen_dut.txt", int nam = 2026) const;
    bool xuatTatCaBaoCao() const;

    // 9. Getters danh sách dữ liệu
    Vector<ThiSinh>& getDanhSach();
    const Vector<ThiSinh>& getDanhSach() const;
    Vector<TinhThanh>& getDanhSachTinhThanh();
    const Vector<TinhThanh>& getDanhSachTinhThanh() const;
    Vector<GioiTinh>& getDanhSachGioiTinh();
    const Vector<GioiTinh>& getDanhSachGioiTinh() const;
    Vector<Khoa>& getDanhSachKhoa();
    const Vector<Khoa>& getDanhSachKhoa() const;
    Vector<DanhMucNganh>& getDanhSachDanhMucNganh();
    const Vector<DanhMucNganh>& getDanhSachDanhMucNganh() const;
    Vector<KhoaHoc>& getDanhSachKhoaHoc();
    const Vector<KhoaHoc>& getDanhSachKhoaHoc() const;
    Vector<NganhTheoKhoaHoc>& getDanhSachNganhTheoKhoaHoc();
    const Vector<NganhTheoKhoaHoc>& getDanhSachNganhTheoKhoaHoc() const;

    // 10. Phân trang & Lớp sinh hoạt
    Vector<ThiSinh> layDanhSachThiSinhPhanTrang(const FilterThiSinhParams& params, int& totalRecords);
    Vector<ThiSinh> layDanhSachThiSinhPhanTrang(
        int pageIndex, int pageSize, const string& keyword,
        int filterStatus, int sortType, int& totalRecords
    );
    Vector<string> layDanhSachLopSinhHoat(const string& maKhoa = "", const string& maNganh = "") const;
};

#endif // QUAN_LY_THI_SINH_H
