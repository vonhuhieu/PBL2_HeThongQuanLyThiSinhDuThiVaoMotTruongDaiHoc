#include "backend/controller/QuanLyThiSinh.h"

// ==============================================================================
// THIN CONTROLLER: 100% ủy quyền sang tầng Service (0 SQL, 0 thuật toán)
// ==============================================================================

QuanLyThiSinh::QuanLyThiSinh()
    : store(),
      tinhThanhService(store),
      gioiTinhService(store),
      khoaService(store),
      danhMucNganhService(store),
      nganhTheoKhoaHocService(store),
      cauHinhService(store),
      nguyenVongService(store),
      thiSinhService(store),
      xetTuyenService(store),
      baoCaoService(store) {
    if (ketNoiMySQL()) {
        docDuLieuTuMySQL();
    }
}

QuanLyThiSinh::~QuanLyThiSinh() {
    ngatKetNoiMySQL();
}

// 1. Kết nối & Đồng bộ CSDL MySQL
bool QuanLyThiSinh::ketNoiMySQL() { return thiSinhService.ketNoiMySQL(); }
void QuanLyThiSinh::ngatKetNoiMySQL() { thiSinhService.ngatKetNoiMySQL(); }
bool QuanLyThiSinh::isMySQLConnected() const { return store.db.isConnected(); }
MySQLConnector& QuanLyThiSinh::getDB() { return store.db; }
const MySQLConnector& QuanLyThiSinh::getDB() const { return store.db; }
bool QuanLyThiSinh::docDuLieuTuMySQL() { return thiSinhService.docDuLieuTuMySQL(); }
bool QuanLyThiSinh::luuDuLieuVaoMySQL() { return thiSinhService.luuDuLieuVaoMySQL(); }
bool QuanLyThiSinh::khoiTaoDuLieuMauMySQL() { return thiSinhService.khoiTaoDuLieuMauMySQL(); }
bool QuanLyThiSinh::importDuLieuMau100(const string& filePath) { return thiSinhService.importDuLieuMau100(filePath); }

// 2. Tra cứu & Sinh mã tự động
string QuanLyThiSinh::sinhSoBaoDanhMoi() const { return thiSinhService.sinhSoBaoDanhMoi(); }
int QuanLyThiSinh::timViTriTheoSBD(const string& sbd) const { return thiSinhService.timViTriTheoSBD(sbd); }
int QuanLyThiSinh::timViTriTheoCCCD(const string& cccd) const { return thiSinhService.timViTriTheoCCCD(cccd); }
Vector<ThiSinh> QuanLyThiSinh::timTheoTen(const string& ten) const { return thiSinhService.timTheoTen(ten); }
Vector<ThiSinh> QuanLyThiSinh::timTheoQueQuan(const string& que) const { return thiSinhService.timTheoQueQuan(que); }

string QuanLyThiSinh::layTenTinhThanh(const string& maHoacTen) const { return tinhThanhService.layTen(maHoacTen); }
string QuanLyThiSinh::layMaTinhThanh(const string& tenHoacMa) const { return tinhThanhService.layMa(tenHoacMa); }
string QuanLyThiSinh::layTenGioiTinh(const string& maHoacTen) const { return gioiTinhService.layTen(maHoacTen); }
string QuanLyThiSinh::layMaGioiTinh(const string& tenHoacMa) const { return gioiTinhService.layMa(tenHoacMa); }

int QuanLyThiSinh::timViTriKhoa(const string& maKhoa) const { return khoaService.timViTri(maKhoa); }
int QuanLyThiSinh::timViTriDanhMucNganh(const string& maNganh) const { return danhMucNganhService.timViTri(maNganh); }
int QuanLyThiSinh::timViTriNganhTheoKhoaHoc(int nam, const string& maNganh) const { return nganhTheoKhoaHocService.timViTri(nam, maNganh); }
int QuanLyThiSinh::timViTriTinhThanh(const string& maTinh) const { return tinhThanhService.timViTri(maTinh); }
int QuanLyThiSinh::timViTriGioiTinh(const string& maGioiTinh) const { return gioiTinhService.timViTri(maGioiTinh); }

string QuanLyThiSinh::layTenKhoa(const string& maKhoa) const { return khoaService.layTen(maKhoa); }
string QuanLyThiSinh::layMaKhoaTheoChuanDUT(const string& maKhoa) const { return khoaService.layMaKhoaTheoChuanDUT(maKhoa); }
string QuanLyThiSinh::layTenNganh(const string& maNganh) const { return danhMucNganhService.layTen(maNganh); }
string QuanLyThiSinh::layTienToLop(const string& maNganh) const { return danhMucNganhService.layTienToLop(maNganh); }
string QuanLyThiSinh::layMaKhoaCuaNganh(const string& maNganh) const { return danhMucNganhService.layMaKhoaCuaNganh(maNganh); }
int QuanLyThiSinh::layChiTieuNganh(int nam, const string& maNganh) const { return nganhTheoKhoaHocService.layChiTieu(nam, maNganh); }
int QuanLyThiSinh::laySoLopCuaNganh(int nam, const string& maNganh) const { return nganhTheoKhoaHocService.laySoLop(nam, maNganh); }
double QuanLyThiSinh::layDiemChuanNganh(int nam, const string& maNganh) const { return nganhTheoKhoaHocService.layDiemChuan(nam, maNganh); }

bool QuanLyThiSinh::kiemTraHopLeQueQuan(const string& maHoacTen) const { return tinhThanhService.kiemTraHopLe(maHoacTen); }
bool QuanLyThiSinh::kiemTraHopLeGioiTinh(const string& maHoacTen) const { return gioiTinhService.kiemTraHopLe(maHoacTen); }

// 3. CRUD Thí sinh & Nguyện vọng
bool QuanLyThiSinh::themThiSinh(const ThiSinh& ts) { return thiSinhService.them(ts); }
bool QuanLyThiSinh::capNhatThiSinh(const ThiSinh& ts) { return thiSinhService.capNhat(ts); }
bool QuanLyThiSinh::xoaThiSinh(const string& sbdHoacCCCD) { return thiSinhService.xoa(sbdHoacCCCD); }
bool QuanLyThiSinh::capNhatNguyenVongThiSinh(const string& sbd, const Vector<NguyenVong>& dsNV) { return nguyenVongService.capNhatChoThiSinh(sbd, dsNV); }
Vector<NguyenVong> QuanLyThiSinh::layNguyenVongCuaThiSinh(const string& sbd) const { return nguyenVongService.layCuaThiSinh(sbd); }

// 4. CRUD Danh mục Hệ thống
bool QuanLyThiSinh::themTinhThanh(const TinhThanh& tt) { return tinhThanhService.them(tt); }
bool QuanLyThiSinh::capNhatTinhThanh(const TinhThanh& tt) { return tinhThanhService.capNhat(tt); }
bool QuanLyThiSinh::xoaTinhThanh(const string& ma) { return tinhThanhService.xoa(ma); }

bool QuanLyThiSinh::themGioiTinh(const GioiTinh& gt) { return gioiTinhService.them(gt); }
bool QuanLyThiSinh::capNhatGioiTinh(const GioiTinh& gt) { return gioiTinhService.capNhat(gt); }
bool QuanLyThiSinh::xoaGioiTinh(const string& ma) { return gioiTinhService.xoa(ma); }

bool QuanLyThiSinh::themKhoa(const Khoa& k) { return khoaService.them(k); }
bool QuanLyThiSinh::capNhatKhoa(const Khoa& k) { return khoaService.capNhat(k); }
bool QuanLyThiSinh::xoaKhoa(const string& maKhoa) { return khoaService.xoa(maKhoa); }

bool QuanLyThiSinh::themDanhMucNganh(const DanhMucNganh& dmn) { return danhMucNganhService.them(dmn); }
bool QuanLyThiSinh::capNhatDanhMucNganh(const DanhMucNganh& dmn) { return danhMucNganhService.capNhat(dmn); }
bool QuanLyThiSinh::xoaDanhMucNganh(const string& maNganh) { return danhMucNganhService.xoa(maNganh); }

bool QuanLyThiSinh::capNhatChiTieuNganh(int nam, const string& maNganh, int chiTieuMoi) { return nganhTheoKhoaHocService.capNhatChiTieu(nam, maNganh, chiTieuMoi); }
bool QuanLyThiSinh::capNhatChiTieuSoLopVaDiemSan(int nam, const string& maNganh, int chiTieuMoi, int soLopMoi, double diemSanMoi) { return nganhTheoKhoaHocService.capNhatChiTieuSoLopVaDiemSan(nam, maNganh, chiTieuMoi, soLopMoi, diemSanMoi); }
bool QuanLyThiSinh::capNhatChiTieuVaDiemSan(int nam, const string& maNganh, int chiTieuMoi, double diemSanMoi) { return nganhTheoKhoaHocService.capNhatChiTieuVaDiemSan(nam, maNganh, chiTieuMoi, diemSanMoi); }
bool QuanLyThiSinh::themNganhTheoKhoaHoc(const NganhTheoKhoaHoc& ntk) { return nganhTheoKhoaHocService.them(ntk); }
bool QuanLyThiSinh::xoaNganhTheoKhoaHoc(int nam, const string& maNganh) { return nganhTheoKhoaHocService.xoa(nam, maNganh); }

// 5. Sắp xếp
void QuanLyThiSinh::sapXepTheoTongDiemGiamDan() { thiSinhService.sapXepTheoTongDiemGiamDan(); }
void QuanLyThiSinh::sapXepTheoTenAZ() { thiSinhService.sapXepTheoTenAZ(); }
void QuanLyThiSinh::sapXepTheoSBDTangDan() { thiSinhService.sapXepTheoSBDTangDan(); }

// 6. Tuyển sinh & Xếp lớp DUT
bool QuanLyThiSinh::chayThuatToanXetTuyenVaChotDiemChuan(int namTuyenSinh) { return xetTuyenService.chayThuatToanXetTuyenVaChotDiemChuan(namTuyenSinh); }
bool QuanLyThiSinh::tuDongXepLopSinhHoatDUT(int namTuyenSinh) { return xetTuyenService.tuDongXepLopSinhHoatDUT(namTuyenSinh); }
string QuanLyThiSinh::sinhMaSinhVienDUT(const string& maKhoaDUT, int nam, int stt) const { return xetTuyenService.sinhMaSinhVienDUT(maKhoaDUT, nam, stt); }
double QuanLyThiSinh::layDiemSanNganh(int nam, const string& maNganh) const { return nganhTheoKhoaHocService.layDiemSan(nam, maNganh); }
bool QuanLyThiSinh::kiemTraDatDiemSanTheoNganh(int namTuyenSinh, double tongDiem, const Vector<string>& dsMaNganh, double& outMinDiemSan) const { return xetTuyenService.kiemTraDatDiemSanTheoNganh(namTuyenSinh, tongDiem, dsMaNganh, outMinDiemSan); }
bool QuanLyThiSinh::kiemTraDatDiemSanThiSinh(const ThiSinh& ts, double& outMinDiemSan) const { return xetTuyenService.kiemTraDatDiemSanThiSinh(ts, outMinDiemSan); }

// 7. Cấu hình & Thống kê
int QuanLyThiSinh::getNamTuyenSinhHienHanh() const { return cauHinhService.getNamTuyenSinhHienHanh(); }
void QuanLyThiSinh::setNamTuyenSinhHienHanh(int nam) { cauHinhService.setNamTuyenSinhHienHanh(nam); }
int QuanLyThiSinh::getSiSoLopChuan() const { return cauHinhService.getSiSoLopChuan(); }
void QuanLyThiSinh::setSiSoLopChuan(int siSo) { cauHinhService.setSiSoLopChuan(siSo); }
double QuanLyThiSinh::getDiemChuan() const { return cauHinhService.getDiemChuan(); }
void QuanLyThiSinh::setDiemChuan(double dc) { cauHinhService.setDiemChuan(dc); }
double QuanLyThiSinh::getDiemLiet() const { return cauHinhService.getDiemLiet(); }
void QuanLyThiSinh::setDiemLiet(double dl) { cauHinhService.setDiemLiet(dl); }
double QuanLyThiSinh::getDiemSanMacDinh() const { return cauHinhService.getDiemSanMacDinh(); }
void QuanLyThiSinh::setDiemSanMacDinh(double ds) { cauHinhService.setDiemSanMacDinh(ds); }
string QuanLyThiSinh::getTenTruong() const { return cauHinhService.getTenTruong(); }
void QuanLyThiSinh::setTenTruong(const string& truong) { cauHinhService.setTenTruong(truong); }

Vector<ThiSinh> QuanLyThiSinh::getDanhSachTrungTuyen(double diemChuan) const { return xetTuyenService.getDanhSachTrungTuyen(diemChuan); }
Vector<ThiSinh> QuanLyThiSinh::getDanhSachThuKhoa(int namTuyenSinh) const { return xetTuyenService.getDanhSachThuKhoa(namTuyenSinh); }
void QuanLyThiSinh::tinhThongKePhoDiem(int& mucThap, int& mucTB, int& mucKha, int& mucCao, int& mucRatCao) const { xetTuyenService.tinhThongKePhoDiem(mucThap, mucTB, mucKha, mucCao, mucRatCao); }
ThongKeTrungTuyen QuanLyThiSinh::tinhThongKeTrungTuyen(int namTuyenSinh) const { return xetTuyenService.tinhThongKeTrungTuyen(namTuyenSinh); }
Vector<ThongKeKhoaItem> QuanLyThiSinh::tinhThongKeTheoKhoa(int namTuyenSinh) const { return xetTuyenService.tinhThongKeTheoKhoa(namTuyenSinh); }

// 8. Xuất báo cáo
bool QuanLyThiSinh::xuatBaoCaoExcel(const string& filePath, const FilterThiSinhParams& params, const string& tenKhoaFilter, const string& tenNganhFilter) const { return baoCaoService.xuatBaoCaoExcel(filePath, params, tenKhoaFilter, tenNganhFilter); }
bool QuanLyThiSinh::xuatBangDuLieuExcel(const string& filePath, const string& title, const Vector<string>& headers, const Vector<Vector<string>>& rows) const { return baoCaoService.xuatBangDuLieuExcel(filePath, title, headers, rows); }
bool QuanLyThiSinh::xuatBangDuLieuExcel(const string& filePath, const string& title, const Vector<string>& headers, const Vector<int>& colWidths, const Vector<Vector<string>>& rows, const Vector<string>& filterLines, const string& unitLabel) const { return baoCaoService.xuatBangDuLieuExcel(filePath, title, headers, colWidths, rows, filterLines, unitLabel); }
bool QuanLyThiSinh::xuatBaoCaoXetTuyen(const string& path, double diemChuan, const string& keyword) const { return baoCaoService.xuatBaoCaoXetTuyen(path, diemChuan, keyword); }
bool QuanLyThiSinh::xuatBaoCaoThuKhoa(const string& path) const { return baoCaoService.xuatBaoCaoThuKhoa(path); }
bool QuanLyThiSinh::xuatBaoCaoPhoDiem(const string& path) const { return baoCaoService.xuatBaoCaoPhoDiem(path); }
bool QuanLyThiSinh::xuatBaoCaoTrungTuyenDUT(const string& path, int nam) const { return baoCaoService.xuatBaoCaoTrungTuyenDUT(path, nam); }
bool QuanLyThiSinh::xuatTatCaBaoCao() const { return baoCaoService.xuatTatCaBaoCao(); }

// 9. Getters danh sách dữ liệu
Vector<ThiSinh>& QuanLyThiSinh::getDanhSach() { return store.dsThiSinh; }
const Vector<ThiSinh>& QuanLyThiSinh::getDanhSach() const { return store.dsThiSinh; }
Vector<TinhThanh>& QuanLyThiSinh::getDanhSachTinhThanh() { return store.dsTinhThanh; }
const Vector<TinhThanh>& QuanLyThiSinh::getDanhSachTinhThanh() const { return store.dsTinhThanh; }
Vector<GioiTinh>& QuanLyThiSinh::getDanhSachGioiTinh() { return store.dsGioiTinh; }
const Vector<GioiTinh>& QuanLyThiSinh::getDanhSachGioiTinh() const { return store.dsGioiTinh; }
Vector<Khoa>& QuanLyThiSinh::getDanhSachKhoa() { return store.dsKhoa; }
const Vector<Khoa>& QuanLyThiSinh::getDanhSachKhoa() const { return store.dsKhoa; }
Vector<DanhMucNganh>& QuanLyThiSinh::getDanhSachDanhMucNganh() { return store.dsDanhMucNganh; }
const Vector<DanhMucNganh>& QuanLyThiSinh::getDanhSachDanhMucNganh() const { return store.dsDanhMucNganh; }
Vector<KhoaHoc>& QuanLyThiSinh::getDanhSachKhoaHoc() { return store.dsKhoaHoc; }
const Vector<KhoaHoc>& QuanLyThiSinh::getDanhSachKhoaHoc() const { return store.dsKhoaHoc; }
Vector<NganhTheoKhoaHoc>& QuanLyThiSinh::getDanhSachNganhTheoKhoaHoc() { return store.dsNganhTheoKhoaHoc; }
const Vector<NganhTheoKhoaHoc>& QuanLyThiSinh::getDanhSachNganhTheoKhoaHoc() const { return store.dsNganhTheoKhoaHoc; }

// 10. Phân trang & Lớp sinh hoạt
Vector<ThiSinh> QuanLyThiSinh::layDanhSachThiSinhPhanTrang(const FilterThiSinhParams& params, int& totalRecords) {
    return thiSinhService.layDanhSachPhanTrang(params, totalRecords);
}

Vector<ThiSinh> QuanLyThiSinh::layDanhSachThiSinhPhanTrang(
    int pageIndex, int pageSize, const string& keyword,
    int filterStatus, int sortType, int& totalRecords
) {
    return thiSinhService.layDanhSachPhanTrang(pageIndex, pageSize, keyword, filterStatus, sortType, totalRecords);
}

Vector<string> QuanLyThiSinh::layDanhSachLopSinhHoat(const string& maKhoa, const string& maNganh) const {
    return thiSinhService.layDanhSachLopSinhHoat(maKhoa, maNganh);
}
