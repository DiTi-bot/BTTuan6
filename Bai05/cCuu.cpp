// Mã số sinh viên: 25521731
// Họ và tên sinh viên: Nguyễn Duy Thảo
// Ngày sinh: 12/10/2007
// Lớp: IT002.Q22.CNVN
#include "cCuu.h"

string cCuu::TiengKeu()
{
	return "beeeeee";
}

int cCuu::TinhSoLitSua()
{
	iSoLitSua = 0;
	for (int i = 0; i < iSoLuong; i++) {
		iSoLitSua += rand() % 6;
	}
	return iSoLitSua;
}

cCuu::cCuu() {
	iGioiHanSinh = 2;
}