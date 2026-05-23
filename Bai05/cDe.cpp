// Mã số sinh viên: 25521731
// Họ và tên sinh viên: Nguyễn Duy Thảo
// Ngày sinh: 12/10/2007
// Lớp: IT002.Q22.CNVN
#include "cDe.h"

string cDe::TiengKeu()
{
	return "meeeeehhhh";
}

int cDe::TinhSoLitSua()
{
	iSoLitSua = 0;
	for (int i = 0; i < iSoLuong; i++) {
		iSoLitSua += rand() % 11;
	}
	return iSoLitSua;
}

cDe::cDe() {
	iGioiHanSinh = 3;
}