// Mã số sinh viên: 25521731
// Họ và tên sinh viên: Nguyễn Duy Thảo
// Ngày sinh: 12/10/2007
// Lớp: IT002.Q22.CNVN
#include <iostream>
#include"cNhanVien.h"
using namespace std;

int main() {
	cout << "BAI 01" << endl;
	cQuanLy ql;
	ql.NhapDS();
	ql.XuatDS();

	cout << "=== TONG LUONG CONG TY ===" << endl;
	cout << "Tong: " << (long long)ql.TinhTongLuong() << " VND" << endl;

	ql.NhanVienLuongThapNhat();
	ql.NhanVienTuoiCaoNhat();

	return 0;
}