// Mã số sinh viên: 25521731
// Họ và tên sinh viên: Nguyễn Duy Thảo
// Ngày sinh: 12/10/2007
// Lớp: IT002.Q22.CNVN
#include "cSinhVien.h"
using namespace std;

int main() {
	cout << "BAI 03" << endl;
	cQuanLy ql;
	ql.NhapDS();
	ql.XuatDS();
	ql.XuatCoDK(true);
	ql.XuatCoDK(false);
	cout << "=== SINH VIEN DAI HOC CO GPA CAO NHAT ===";
	ql.GPAMAXDH();
	cout << "=== SINH VIEN CAO DANG CO GPA CAO NHAT ===";
	ql.GPAMAXCD();
	return 0;
}