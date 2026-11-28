#include "backend/service/BaoCaoService.h"
#include "backend/service/TinhThanhService.h"
#include "backend/service/GioiTinhService.h"
#include "backend/service/KhoaService.h"
#include "backend/service/DanhMucNganhService.h"
#include "backend/service/ThiSinhService.h"
#include "backend/service/XetTuyenService.h"
#include "backend/common/Utils.h"
#include <fstream>
#include <iomanip>
#include <ctime>

static string escapeXml(const string& str) {
    string res;
    res.reserve(str.size());
    for (char c : str) {
        if (c == '&') res += "&amp;";
        else if (c == '<') res += "&lt;";
        else if (c == '>') res += "&gt;";
        else if (c == '"') res += "&quot;";
        else if (c == '\'') res += "&apos;";
        else res += c;
    }
    return res;
}

bool BaoCaoService::xuatBaoCaoExcel(const string& filePath, const FilterThiSinhParams& params, const string& tenKhoaFilter, const string& tenNganhFilter) const {
    FilterThiSinhParams exportParams = params;
    exportParams.pageIndex = 1;
    exportParams.pageSize = 100000;
    int totalRecs = 0;
    Vector<ThiSinh> list = ThiSinhService(store).layDanhSachPhanTrang(exportParams, totalRecs);

    ofstream fout(filePath);
    if (!fout.is_open()) return false;

    TinhThanhService tinhSvc(store);
    GioiTinhService gtSvc(store);
    KhoaService khoaSvc(store);
    DanhMucNganhService nganhSvc(store);

    time_t now = time(nullptr);
    tm* ltm = localtime(&now);
    char dtBuf[64];
    strftime(dtBuf, sizeof(dtBuf), "%d/%m/%Y %H:%M:%S", ltm);

    string strKeyword = params.keyword.empty() ? "(Tat ca)" : params.keyword;
    string strNam = (params.filterNam == 0)
        ? "Tat ca cac nam"
        : (to_string(params.filterNam) + " (Khoa K" + to_string(params.filterNam % 100) + ")");

    string strKetQua;
    if (params.filterStatus == 1) strKetQua = "Trung tuyen";
    else if (params.filterStatus == 2) strKetQua = "Khong dat";
    else strKetQua = "Tat ca";

    string strKhoa;
    if (params.filterStatus == 2) strKhoa = "(Khong ap dung)";
    else if (!tenKhoaFilter.empty()) strKhoa = tenKhoaFilter;
    else if (!params.filterKhoa.empty()) strKhoa = khoaSvc.layTen(params.filterKhoa);
    else strKhoa = "Tat ca khoa";

    string strNganh;
    if (params.filterStatus == 2) strNganh = "(Khong ap dung)";
    else if (!tenNganhFilter.empty()) strNganh = tenNganhFilter;
    else if (!params.filterNganh.empty()) strNganh = nganhSvc.layTen(params.filterNganh);
    else strNganh = "Tat ca nganh";

    string strLop;
    if (params.filterStatus == 2) strLop = "(Khong ap dung)";
    else if (!params.filterLop.empty()) strLop = params.filterLop;
    else strLop = "Tat ca lop";

    fout << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    fout << "<?mso-application progid=\"Excel.Sheet\"?>\n";
    fout << "<Workbook xmlns=\"urn:schemas-microsoft-com:office:spreadsheet\"\n";
    fout << " xmlns:o=\"urn:schemas-microsoft-com:office:office\"\n";
    fout << " xmlns:x=\"urn:schemas-microsoft-com:office:excel\"\n";
    fout << " xmlns:ss=\"urn:schemas-microsoft-com:office:spreadsheet\"\n";
    fout << " xmlns:html=\"http://www.w3.org/TR/REC-html40\">\n";

    fout << " <Styles>\n";
    fout << "  <Style ss:ID=\"Default\" ss:Name=\"Normal\">\n";
    fout << "   <Alignment ss:Vertical=\"Center\"/>\n";
    fout << "   <Font ss:FontName=\"Calibri\" ss:Size=\"11\" ss:Color=\"#000000\"/>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"TitleUni\">\n";
    fout << "   <Font ss:FontName=\"Calibri\" ss:Size=\"15\" ss:Bold=\"1\" ss:Color=\"#1F4E79\"/>\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"TitleReport\">\n";
    fout << "   <Font ss:FontName=\"Calibri\" ss:Size=\"12\" ss:Bold=\"1\" ss:Color=\"#333333\"/>\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"FilterInfoCenter\">\n";
    fout << "   <Font ss:FontName=\"Calibri\" ss:Size=\"11\" ss:Italic=\"1\" ss:Color=\"#333333\"/>\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"FilterTotalCenter\">\n";
    fout << "   <Font ss:FontName=\"Calibri\" ss:Size=\"11\" ss:Bold=\"1\" ss:Color=\"#1F4E79\"/>\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"HeaderCol\">\n";
    fout << "   <Font ss:FontName=\"Calibri\" ss:Size=\"11\" ss:Bold=\"1\" ss:Color=\"#FFFFFF\"/>\n";
    fout << "   <Interior ss:Color=\"#1F4E79\" ss:Pattern=\"Solid\"/>\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\" ss:WrapText=\"1\"/>\n";
    fout << "   <Borders>\n";
    fout << "    <Border ss:Position=\"Bottom\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#000000\"/>\n";
    fout << "    <Border ss:Position=\"Left\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#000000\"/>\n";
    fout << "    <Border ss:Position=\"Right\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#000000\"/>\n";
    fout << "    <Border ss:Position=\"Top\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#000000\"/>\n";
    fout << "   </Borders>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"DataCenter\">\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/>\n";
    fout << "   <Borders>\n";
    fout << "    <Border ss:Position=\"Bottom\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Left\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Right\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Top\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "   </Borders>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"DataCenterBold\">\n";
    fout << "   <Font ss:FontName=\"Calibri\" ss:Size=\"11\" ss:Bold=\"1\" ss:Color=\"#002060\"/>\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/>\n";
    fout << "   <Borders>\n";
    fout << "    <Border ss:Position=\"Bottom\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Left\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Right\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Top\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "   </Borders>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"DataLeft\">\n";
    fout << "   <Alignment ss:Horizontal=\"Left\" ss:Vertical=\"Center\"/>\n";
    fout << "   <Borders>\n";
    fout << "    <Border ss:Position=\"Bottom\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Left\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Right\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Top\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "   </Borders>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"DataScore\">\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/>\n";
    fout << "   <NumberFormat ss:Format=\"0.00\"/>\n";
    fout << "   <Borders>\n";
    fout << "    <Border ss:Position=\"Bottom\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Left\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Right\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Top\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "   </Borders>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"DataScoreTotal\">\n";
    fout << "   <Font ss:FontName=\"Calibri\" ss:Size=\"11\" ss:Bold=\"1\" ss:Color=\"#C00000\"/>\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/>\n";
    fout << "   <NumberFormat ss:Format=\"0.00\"/>\n";
    fout << "   <Borders>\n";
    fout << "    <Border ss:Position=\"Bottom\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Left\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Right\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Top\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "   </Borders>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"DataPass\">\n";
    fout << "   <Font ss:FontName=\"Calibri\" ss:Size=\"10\" ss:Bold=\"1\" ss:Color=\"#006100\"/>\n";
    fout << "   <Interior ss:Color=\"#C6EFCE\" ss:Pattern=\"Solid\"/>\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/>\n";
    fout << "   <Borders>\n";
    fout << "    <Border ss:Position=\"Bottom\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Left\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Right\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Top\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "   </Borders>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"DataFail\">\n";
    fout << "   <Font ss:FontName=\"Calibri\" ss:Size=\"10\" ss:Color=\"#9C0006\"/>\n";
    fout << "   <Interior ss:Color=\"#FFC7CE\" ss:Pattern=\"Solid\"/>\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/>\n";
    fout << "   <Borders>\n";
    fout << "    <Border ss:Position=\"Bottom\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Left\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Right\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Top\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "   </Borders>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"DataPending\">\n";
    fout << "   <Font ss:FontName=\"Calibri\" ss:Size=\"10\" ss:Color=\"#9C6500\"/>\n";
    fout << "   <Interior ss:Color=\"#FFEB9C\" ss:Pattern=\"Solid\"/>\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/>\n";
    fout << "   <Borders>\n";
    fout << "    <Border ss:Position=\"Bottom\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Left\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Right\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "    <Border ss:Position=\"Top\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D9D9D9\"/>\n";
    fout << "   </Borders>\n";
    fout << "  </Style>\n";
    fout << " </Styles>\n";

    fout << " <Worksheet ss:Name=\"DanhSachThiSinh\">\n";
    fout << "  <Table>\n";
    fout << "   <Column ss:Width=\"35\"/>\n";
    fout << "   <Column ss:Width=\"75\"/>\n";
    fout << "   <Column ss:Width=\"105\"/>\n";
    fout << "   <Column ss:Width=\"160\"/>\n";
    fout << "   <Column ss:Width=\"80\"/>\n";
    fout << "   <Column ss:Width=\"115\"/>\n";
    fout << "   <Column ss:Width=\"60\"/>\n";
    fout << "   <Column ss:Width=\"65\"/>\n";
    fout << "   <Column ss:Width=\"65\"/>\n";
    fout << "   <Column ss:Width=\"65\"/>\n";
    fout << "   <Column ss:Width=\"75\"/>\n";
    fout << "   <Column ss:Width=\"140\"/>\n";
    fout << "   <Column ss:Width=\"150\"/>\n";
    fout << "   <Column ss:Width=\"220\"/>\n";
    fout << "   <Column ss:Width=\"110\"/>\n";
    fout << "   <Column ss:Width=\"95\"/>\n";

    fout << "   <Row ss:Height=\"28\">\n";
    fout << "    <Cell ss:StyleID=\"TitleUni\" ss:MergeAcross=\"15\"><Data ss:Type=\"String\">" << escapeXml(store.tenTruong) << "</Data></Cell>\n";
    fout << "   </Row>\n";
    fout << "   <Row ss:Height=\"22\">\n";
    fout << "    <Cell ss:StyleID=\"TitleReport\" ss:MergeAcross=\"15\"><Data ss:Type=\"String\">BAO CAO HO SO THI SINH &amp; KET QUA XET TUYEN DAI HOC</Data></Cell>\n";
    fout << "   </Row>\n";
    fout << "   <Row ss:Height=\"6\"/>\n";
    fout << "   <Row ss:Height=\"18\"><Cell ss:StyleID=\"FilterInfoCenter\" ss:MergeAcross=\"15\"><Data ss:Type=\"String\">Nam tuyen sinh: " << escapeXml(strNam) << "</Data></Cell></Row>\n";
    fout << "   <Row ss:Height=\"18\"><Cell ss:StyleID=\"FilterInfoCenter\" ss:MergeAcross=\"15\"><Data ss:Type=\"String\">Ket qua xet tuyen: " << escapeXml(strKetQua) << "</Data></Cell></Row>\n";
    fout << "   <Row ss:Height=\"18\"><Cell ss:StyleID=\"FilterInfoCenter\" ss:MergeAcross=\"15\"><Data ss:Type=\"String\">Khoa dao tao: " << escapeXml(strKhoa) << "</Data></Cell></Row>\n";
    fout << "   <Row ss:Height=\"18\"><Cell ss:StyleID=\"FilterInfoCenter\" ss:MergeAcross=\"15\"><Data ss:Type=\"String\">Nganh trung tuyen: " << escapeXml(strNganh) << "</Data></Cell></Row>\n";
    fout << "   <Row ss:Height=\"18\"><Cell ss:StyleID=\"FilterInfoCenter\" ss:MergeAcross=\"15\"><Data ss:Type=\"String\">Lop sinh hoat: " << escapeXml(strLop) << "</Data></Cell></Row>\n";
    fout << "   <Row ss:Height=\"18\"><Cell ss:StyleID=\"FilterInfoCenter\" ss:MergeAcross=\"15\"><Data ss:Type=\"String\">Tu khoa tim kiem: " << escapeXml(strKeyword) << "</Data></Cell></Row>\n";
    fout << "   <Row ss:Height=\"18\"><Cell ss:StyleID=\"FilterInfoCenter\" ss:MergeAcross=\"15\"><Data ss:Type=\"String\">Ngay xuat bao cao: " << dtBuf << "</Data></Cell></Row>\n";
    fout << "   <Row ss:Height=\"22\"><Cell ss:StyleID=\"FilterTotalCenter\" ss:MergeAcross=\"15\"><Data ss:Type=\"String\">Tong so ho so phu hop: " << to_string(list.size()) << " thi sinh</Data></Cell></Row>\n";
    fout << "   <Row ss:Height=\"8\"/>\n";

    fout << "   <Row ss:Height=\"26\">\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">STT</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">So Bao Danh</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">So CCCD</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Ho va Ten</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Ngay Sinh</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Que Quan</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Gioi Tinh</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Toan</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Ly</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Hoa</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Tong Diem</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Ket Qua</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Khoa</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Nganh Trung Tuyen</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Lop Sinh Hoat</Data></Cell>\n";
    fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">Ma SV DUT</Data></Cell>\n";
    fout << "   </Row>\n";

    for (size_t i = 0; i < list.size(); ++i) {
        const ThiSinh& ts = list[i];
        fout << "   <Row ss:Height=\"20\">\n";
        fout << "    <Cell ss:StyleID=\"DataCenter\"><Data ss:Type=\"Number\">" << (i + 1) << "</Data></Cell>\n";
        fout << "    <Cell ss:StyleID=\"DataCenterBold\"><Data ss:Type=\"String\">" << escapeXml(ts.getSoBaoDanh()) << "</Data></Cell>\n";
        fout << "    <Cell ss:StyleID=\"DataCenter\"><Data ss:Type=\"String\">" << escapeXml(ts.getSoCCCD()) << "</Data></Cell>\n";
        fout << "    <Cell ss:StyleID=\"DataLeft\"><Data ss:Type=\"String\">" << escapeXml(ts.getHoTen()) << "</Data></Cell>\n";
        fout << "    <Cell ss:StyleID=\"DataCenter\"><Data ss:Type=\"String\">" << escapeXml(ts.getNgaySinh()) << "</Data></Cell>\n";
        fout << "    <Cell ss:StyleID=\"DataLeft\"><Data ss:Type=\"String\">" << escapeXml(tinhSvc.layTen(ts.getQueQuan())) << "</Data></Cell>\n";
        fout << "    <Cell ss:StyleID=\"DataCenter\"><Data ss:Type=\"String\">" << escapeXml(gtSvc.layTen(ts.getGioiTinh())) << "</Data></Cell>\n";
        fout << "    <Cell ss:StyleID=\"DataScore\"><Data ss:Type=\"Number\">" << fixed << setprecision(2) << ts.getDiemToan() << "</Data></Cell>\n";
        fout << "    <Cell ss:StyleID=\"DataScore\"><Data ss:Type=\"Number\">" << fixed << setprecision(2) << ts.getDiemLy() << "</Data></Cell>\n";
        fout << "    <Cell ss:StyleID=\"DataScore\"><Data ss:Type=\"Number\">" << fixed << setprecision(2) << ts.getDiemHoa() << "</Data></Cell>\n";
        fout << "    <Cell ss:StyleID=\"DataScoreTotal\"><Data ss:Type=\"Number\">" << fixed << setprecision(2) << ts.tinhTongDiem() << "</Data></Cell>\n";

        string kqStyle = "DataCenter";
        string kqText = "Dang xet tuyen";
        double minSanExcel = store.diemSanMacDinh;
        XetTuyenService xtSvcExcel(store);
        if (ts.daTrungTuyen()) {
            kqStyle = "DataPass";
            kqText = "TRUNG TUYEN (NV" + to_string(ts.getNguyenVongTrungTuyen()) + ")";
        } else if (ts.kiemTraDiemLiet(store.diemLietHienTai)) {
            kqStyle = "DataFail";
            kqText = "Diem liet";
        } else if (!xtSvcExcel.kiemTraDatDiemSanThiSinh(ts, minSanExcel)) {
            kqStyle = "DataFail";
            kqText = "Khong dat diem san";
        } else {
            kqStyle = "DataPending";
            kqText = "Khong trung tuyen";
        }
        fout << "    <Cell ss:StyleID=\"" << kqStyle << "\"><Data ss:Type=\"String\">" << escapeXml(kqText) << "</Data></Cell>\n";

        string maKhoaTs = nganhSvc.layMaKhoaCuaNganh(ts.getNganhTrungTuyen());
        string tenKhoaTs = ts.daTrungTuyen() ? khoaSvc.layTen(maKhoaTs) : "-";
        fout << "    <Cell ss:StyleID=\"DataLeft\"><Data ss:Type=\"String\">" << escapeXml(tenKhoaTs) << "</Data></Cell>\n";

        string tenNganhTs = ts.daTrungTuyen() ? nganhSvc.layTen(ts.getNganhTrungTuyen()) : "-";
        fout << "    <Cell ss:StyleID=\"DataLeft\"><Data ss:Type=\"String\">" << escapeXml(tenNganhTs) << "</Data></Cell>\n";

        string lopTs = ts.daTrungTuyen() ? ts.getLopSinhHoat() : "-";
        fout << "    <Cell ss:StyleID=\"DataCenter\"><Data ss:Type=\"String\">" << escapeXml(lopTs) << "</Data></Cell>\n";

        string msvTs = ts.daTrungTuyen() ? ts.getMaSinhVien() : "-";
        fout << "    <Cell ss:StyleID=\"DataCenterBold\"><Data ss:Type=\"String\">" << escapeXml(msvTs) << "</Data></Cell>\n";
        fout << "   </Row>\n";
    }

    fout << "  </Table>\n";
    fout << " </Worksheet>\n";
    fout << "</Workbook>\n";
    fout.close();

    ifstream src(filePath, ios::binary);
    ofstream dst("data/BaoCao_DanhSach_ThiSinh_DUT_MoiNhat.xls", ios::binary);
    if (src.is_open() && dst.is_open()) dst << src.rdbuf();

    return true;
}

bool BaoCaoService::xuatBangDuLieuExcel(const string& filePath, const string& title, const Vector<string>& headers, const Vector<Vector<string>>& rows) const {
    Vector<int> emptyWidths;
    return xuatBangDuLieuExcel(filePath, title, headers, emptyWidths, rows);
}

bool BaoCaoService::xuatBangDuLieuExcel(const string& filePath, const string& title, const Vector<string>& headers, const Vector<int>& colWidths, const Vector<Vector<string>>& rows) const {
    ofstream fout(filePath);
    if (!fout.is_open()) return false;

    time_t now = time(nullptr);
    tm* ltm = localtime(&now);
    char dateBuf[32];
    strftime(dateBuf, sizeof(dateBuf), "%d/%m/%Y %H:%M:%S", ltm);
    string ngayXuat = dateBuf;

    int colCount = (int)headers.size();
    if (colCount <= 0) colCount = 1;
    int mergeAcross = colCount - 1;

    fout << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    fout << "<?mso-application progid=\"Excel.Sheet\"?>\n";
    fout << "<Workbook xmlns=\"urn:schemas-microsoft-com:office:spreadsheet\"\n";
    fout << " xmlns:o=\"urn:schemas-microsoft-com:office:office\"\n";
    fout << " xmlns:x=\"urn:schemas-microsoft-com:office:excel\"\n";
    fout << " xmlns:ss=\"urn:schemas-microsoft-com:office:spreadsheet\"\n";
    fout << " xmlns:html=\"http://www.w3.org/TR/REC-html40\">\n";
    fout << " <Styles>\n";
    fout << "  <Style ss:ID=\"Default\" ss:Name=\"Normal\"><Alignment ss:Vertical=\"Center\"/><Font ss:FontName=\"Segoe UI\" ss:Size=\"10\" ss:Color=\"#000000\"/></Style>\n";
    fout << "  <Style ss:ID=\"TitleUni\"><Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/><Font ss:FontName=\"Segoe UI\" ss:Size=\"13\" ss:Bold=\"1\" ss:Color=\"#0B4F35\"/></Style>\n";
    fout << "  <Style ss:ID=\"TitleReport\"><Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/><Font ss:FontName=\"Segoe UI\" ss:Size=\"11\" ss:Bold=\"1\" ss:Color=\"#153E75\"/></Style>\n";
    fout << "  <Style ss:ID=\"FilterInfoCenter\"><Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/><Font ss:FontName=\"Segoe UI\" ss:Size=\"9.5\" ss:Italic=\"1\" ss:Color=\"#444444\"/></Style>\n";
    fout << "  <Style ss:ID=\"HeaderCol\">\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\" ss:WrapText=\"1\"/>\n";
    fout << "   <Borders>\n";
    fout << "    <Border ss:Position=\"Bottom\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#0E2A47\"/>\n";
    fout << "    <Border ss:Position=\"Left\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#0E2A47\"/>\n";
    fout << "    <Border ss:Position=\"Right\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#0E2A47\"/>\n";
    fout << "    <Border ss:Position=\"Top\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#0E2A47\"/>\n";
    fout << "   </Borders>\n";
    fout << "   <Font ss:FontName=\"Segoe UI\" ss:Size=\"10\" ss:Bold=\"1\" ss:Color=\"#FFFFFF\"/>\n";
    fout << "   <Interior ss:Color=\"#1A365D\" ss:Pattern=\"Solid\"/>\n";
    fout << "  </Style>\n";
    fout << "  <Style ss:ID=\"DataCenter\">\n";
    fout << "   <Alignment ss:Horizontal=\"Center\" ss:Vertical=\"Center\"/>\n";
    fout << "   <Borders>\n";
    fout << "    <Border ss:Position=\"Bottom\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D1D5DB\"/>\n";
    fout << "    <Border ss:Position=\"Left\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D1D5DB\"/>\n";
    fout << "    <Border ss:Position=\"Right\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D1D5DB\"/>\n";
    fout << "    <Border ss:Position=\"Top\" ss:LineStyle=\"Continuous\" ss:Weight=\"1\" ss:Color=\"#D1D5DB\"/>\n";
    fout << "   </Borders>\n";
    fout << "   <Font ss:FontName=\"Segoe UI\" ss:Size=\"9.5\" ss:Color=\"#111827\"/>\n";
    fout << "  </Style>\n";
    fout << " </Styles>\n";
    fout << " <Worksheet ss:Name=\"DanhSach\">\n";
    fout << "  <Table>\n";

    for (int c = 0; c < colCount; ++c) {
        int w = (c < (int)colWidths.size() && colWidths[c] > 0) ? colWidths[c] : 120;
        fout << "   <Column ss:Width=\"" << w << "\"/>\n";
    }

    fout << "   <Row ss:Height=\"28\"><Cell ss:StyleID=\"TitleUni\" ss:MergeAcross=\"" << mergeAcross << "\"><Data ss:Type=\"String\">" << escapeXml(store.tenTruong) << "</Data></Cell></Row>\n";
    fout << "   <Row ss:Height=\"22\"><Cell ss:StyleID=\"TitleReport\" ss:MergeAcross=\"" << mergeAcross << "\"><Data ss:Type=\"String\">" << escapeXml(title) << "</Data></Cell></Row>\n";
    fout << "   <Row ss:Height=\"18\"><Cell ss:StyleID=\"FilterInfoCenter\" ss:MergeAcross=\"" << mergeAcross << "\"><Data ss:Type=\"String\">Ngay xuat: " << escapeXml(ngayXuat) << " | Tong so: " << rows.size() << " ban ghi</Data></Cell></Row>\n";
    fout << "   <Row ss:Height=\"6\"/>\n";

    fout << "   <Row ss:Height=\"26\">\n";
    for (size_t c = 0; c < headers.size(); ++c) {
        fout << "    <Cell ss:StyleID=\"HeaderCol\"><Data ss:Type=\"String\">" << escapeXml(headers[c]) << "</Data></Cell>\n";
    }
    fout << "   </Row>\n";

    for (size_t r = 0; r < rows.size(); ++r) {
        fout << "   <Row ss:Height=\"20\">\n";
        for (size_t c = 0; c < rows[r].size(); ++c) {
            fout << "    <Cell ss:StyleID=\"DataCenter\"><Data ss:Type=\"String\">" << escapeXml(rows[r][c]) << "</Data></Cell>\n";
        }
        fout << "   </Row>\n";
    }

    fout << "  </Table>\n";
    fout << " </Worksheet>\n";
    fout << "</Workbook>\n";
    fout.close();
    return true;
}

bool BaoCaoService::xuatBaoCaoXetTuyen(const string& path, double diemChuan, const string& keyword) const {
    ofstream fout(path);
    if (!fout.is_open()) return false;

    TinhThanhService tinhSvc(store);
    XetTuyenService xtSvc(store);
    string kw = Utils::trim(keyword);
    string kwLower = Utils::toLower(kw);

    fout << "                                  " << store.tenTruong << "\n";
    fout << "                                       BAO CAO KET QUA XET TUYEN DAI HOC\n";
    fout << "                                             (Nam tuyen sinh: " << store.namTuyenSinhHienHanh << ")\n";
    fout << "                                        Diem chuan xet tuyen: " << fixed << setprecision(2) << diemChuan << " diem\n";
    if (!kw.empty()) fout << "                                        Tu khoa tim kiem    : \"" << kw << "\"\n";
    fout << "===================================================================================================================\n";
    fout << " STT |   SBD   |    So CCCD   |      Ho va Ten      | Ngay Sinh |   Que Quan   | Toan |  Ly  | Hoa  | Tong | Ket Qua  |\n";
    fout << "-------------------------------------------------------------------------------------------------------------------\n";

    int soXetTuyen = 0, soTrungTuyen = 0;
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        const ThiSinh& ts = store.dsThiSinh[i];
        string tenQue = tinhSvc.layTen(ts.getQueQuan());
        if (!kwLower.empty()) {
            bool match = Utils::containsIgnoreCase(ts.getSoBaoDanh(), kwLower) ||
                         Utils::containsIgnoreCase(ts.getSoCCCD(), kwLower) ||
                         Utils::containsIgnoreCase(ts.getHoTen(), kwLower) ||
                         Utils::containsIgnoreCase(ts.getQueQuan(), kwLower) ||
                         Utils::containsIgnoreCase(tenQue, kwLower);
            if (!match) continue;
        }

        soXetTuyen++;
        bool pass = ts.xetTrungTuyen(diemChuan, store.diemLietHienTai);
        if (pass) soTrungTuyen++;

        fout << " " << right << setw(3) << soXetTuyen << " | "
             << left  << setw(7) << ts.getSoBaoDanh() << " | "
             << left  << setw(12) << ts.getSoCCCD() << " | "
             << left  << setw(19) << ts.getHoTen().substr(0, 19) << " | "
             << left  << setw(10) << ts.getNgaySinh() << " | "
             << left  << setw(12) << tenQue.substr(0, 12) << " | "
             << right << fixed << setprecision(2)
             << setw(4) << ts.getDiemToan() << " | "
             << setw(4) << ts.getDiemLy() << " | "
             << setw(4) << ts.getDiemHoa() << " | "
             << setw(4) << ts.tinhTongDiem() << " |"
             << left << (pass ? AdmissionConst::KET_QUA_TRUNG_TUYEN : (ts.kiemTraDiemLiet(store.diemLietHienTai) ? "Diem liet  " : AdmissionConst::KET_QUA_KHONG_DAT)) << "\n";
    }

    fout << "===================================================================================================================\n";
    fout << "Tong so thi sinh bao cao : " << soXetTuyen << "\n";
    double tiLe = (soXetTuyen == 0) ? 0.0 : ((double)soTrungTuyen * 100.0 / soXetTuyen);
    fout << "So thi sinh trung tuyen  : " << soTrungTuyen << " (" << fixed << setprecision(1) << tiLe << "%)\n";
    fout << "So thi sinh khong dat    : " << (soXetTuyen - soTrungTuyen) << " (" << fixed << setprecision(1) << (100.0 - tiLe) << "%)\n";

    Vector<ThiSinh> dsTK = xtSvc.getDanhSachThuKhoa();
    if (!dsTK.empty()) {
        fout << "Thu khoa ky thi          : ";
        for (size_t i = 0; i < dsTK.size(); ++i) {
            fout << dsTK[i].getHoTen() << " (" << dsTK[i].getSoBaoDanh() << ")";
            if (i + 1 < dsTK.size()) fout << ", ";
        }
        fout << " - Tong diem: " << fixed << setprecision(2) << dsTK[0].tinhTongDiem() << "\n";
    }
    fout << "===================================================================================================================\n";
    fout.close();
    return true;
}

bool BaoCaoService::xuatBaoCaoThuKhoa(const string& path) const {
    ofstream fout(path);
    if (!fout.is_open()) return false;

    TinhThanhService tinhSvc(store);
    XetTuyenService xtSvc(store);

    fout << "                                  " << store.tenTruong << "\n";
    fout << "                                    BANG VINH DANH THU KHOA KY THI TUYEN SINH\n";
    fout << "                                             (Nam tuyen sinh: " << store.namTuyenSinhHienHanh << ")\n";
    fout << "=========================================================================================================\n";
    fout << " STT |   SBD   |    So CCCD   |       Ho va Ten      | Ngay Sinh |   Que Quan   | Toan |  Ly  | Hoa  | Tong  |\n";
    fout << "---------------------------------------------------------------------------------------------------------\n";

    Vector<ThiSinh> dsTK = xtSvc.getDanhSachThuKhoa();
    for (size_t i = 0; i < dsTK.size(); ++i) {
        const ThiSinh& ts = dsTK[i];
        string tenQue = tinhSvc.layTen(ts.getQueQuan());
        fout << " " << right << setw(3) << (i + 1) << " | "
             << left  << setw(7) << ts.getSoBaoDanh() << " | "
             << left  << setw(12) << ts.getSoCCCD() << " | "
             << left  << setw(20) << ts.getHoTen().substr(0, 20) << " | "
             << left  << setw(10) << ts.getNgaySinh() << " | "
             << left  << setw(12) << tenQue.substr(0, 12) << " | "
             << right << fixed << setprecision(2)
             << setw(4) << ts.getDiemToan() << " | "
             << setw(4) << ts.getDiemLy() << " | "
             << setw(4) << ts.getDiemHoa() << " | "
             << setw(5) << ts.tinhTongDiem() << " |\n";
    }
    fout << "=========================================================================================================\n";
    fout.close();
    return true;
}

bool BaoCaoService::xuatBaoCaoPhoDiem(const string& path) const {
    ofstream fout(path);
    if (!fout.is_open()) return false;

    XetTuyenService xtSvc(store);
    int thap, tb, kha, cao, ratCao;
    xtSvc.tinhThongKePhoDiem(thap, tb, kha, cao, ratCao);
    size_t total = store.dsThiSinh.size();

    fout << "                                  " << store.tenTruong << "\n";
    fout << "                                       BANG PHAN TICH PHO DIEM THI\n";
    fout << "                                             (Nam tuyen sinh: " << store.namTuyenSinhHienHanh << ")\n";
    fout << "=========================================================================================================\n";
    fout << " STT |         Muc Diem Thi         | Khoang Tong Diem (3 Mon) | So Luong Thi Sinh |     Ty Le Phan Tram     |\n";
    fout << "---------------------------------------------------------------------------------------------------------\n";

    auto inDong = [&](int stt, const string& tenMuc, const string& khoang, int soLuong) {
        double pct = total > 0 ? (soLuong * 100.0 / total) : 0.0;
        fout << " " << right << setw(3) << stt << " | "
             << left  << setw(28) << tenMuc << " | "
             << left  << setw(24) << khoang << " | "
             << right << setw(17) << soLuong << " | "
             << right << fixed << setprecision(2) << setw(19) << pct << "% |\n";
    };

    inDong(1, AdmissionConst::TEN_MUC_XUAT_SAC, ">= 27.00 diem", ratCao);
    inDong(2, AdmissionConst::TEN_MUC_GIOI, "24.00 <= Diem < 27.00", cao);
    inDong(3, AdmissionConst::TEN_MUC_KHA, "21.00 <= Diem < 24.00", kha);
    inDong(4, AdmissionConst::TEN_MUC_TRUNG_BINH, "15.00 <= Diem < 21.00", tb);
    inDong(5, AdmissionConst::TEN_MUC_THAP, "< 15.00 diem", thap);

    fout << "=========================================================================================================\n";
    fout << "Tong so thi sinh toan truong: " << total << "\n";
    fout << "Diem chuan xet tuyen hien tai: " << fixed << setprecision(2) << store.diemChuanHienTai << " diem\n";
    Vector<ThiSinh> dsTT = xtSvc.getDanhSachTrungTuyen(store.diemChuanHienTai);
    fout << "So thi sinh dat diem chuan  : " << dsTT.size() << " ("
         << fixed << setprecision(1) << (total > 0 ? (dsTT.size() * 100.0 / total) : 0.0) << "%)\n";
    fout << "=========================================================================================================\n";
    fout.close();
    return true;
}

bool BaoCaoService::xuatBaoCaoTrungTuyenDUT(const string& path, int nam) const {
    ofstream fout(path);
    if (!fout.is_open()) return false;

    DanhMucNganhService nganhSvc(store);

    fout << "                                  " << store.tenTruong << "\n";
    fout << "                          DANH SACH TAN SINH VIEN TRUNG TUYEN CHINH THUC KHOA " << nam << "\n";
    fout << "========================================================================================================================\n";
    fout << " STT | Ma Sinh Vien |       Ho va Ten      |  Lop Sinh Hoat | Diem | NV |        Nganh Trung Tuyen       |    Khoa    |\n";
    fout << "------------------------------------------------------------------------------------------------------------------------\n";

    int stt = 0;
    for (size_t i = 0; i < store.dsThiSinh.size(); ++i) {
        const ThiSinh& ts = store.dsThiSinh[i];
        if (ts.getNamTuyenSinh() == nam && ts.daTrungTuyen()) {
            stt++;
            string tenNganh = nganhSvc.layTen(ts.getNganhTrungTuyen());
            string maKhoa = nganhSvc.layMaKhoaCuaNganh(ts.getNganhTrungTuyen());

            fout << " " << right << setw(3) << stt << " | "
                 << left  << setw(12) << ts.getMaSinhVien() << " | "
                 << left  << setw(20) << ts.getHoTen().substr(0, 20) << " | "
                 << left  << setw(14) << ts.getLopSinhHoat() << " | "
                 << right << fixed << setprecision(2) << setw(4) << ts.tinhTongDiem() << " | "
                 << right << setw(2) << ts.getNguyenVongTrungTuyen() << " | "
                 << left  << setw(30) << tenNganh.substr(0, 30) << " | "
                 << left  << setw(10) << maKhoa << " |\n";
        }
    }
    fout << "========================================================================================================================\n";
    fout << "Tong so sinh vien trung tuyen Khoa " << nam << ": " << stt << " sinh vien.\n";
    fout.close();
    return true;
}

bool BaoCaoService::xuatTatCaBaoCao() const {
    bool ok1 = xuatBaoCaoXetTuyen("data/ketqua_xettuyen.txt", store.diemChuanHienTai);
    bool ok2 = xuatBaoCaoThuKhoa("data/thukhoa.txt");
    bool ok3 = xuatBaoCaoPhoDiem("data/thongke_phodiem.txt");
    bool ok4 = xuatBaoCaoTrungTuyenDUT("data/danhsach_trungtuyen_dut.txt", store.namTuyenSinhHienHanh);
    return (ok1 && ok2 && ok3 && ok4);
}
