// Mã số sinh viên: 25521731
// Họ và tên sinh viên: Nguyễn Duy Thảo
// Ngày sinh: 12/10/2007
// Lớp: IT002.Q22.CNVN
#include "cGiaSuc.h"

void cGiaSuc::SetSoLuong(int n)
{
	iSoLuong = n;
}

int cGiaSuc::GetSoLuong()
{
	return iSoLuong;
}

int cGiaSuc::GetSoLitSua()
{
	return iSoLitSua;
}

int cGiaSuc::TinhSoLuongConSinhRa()
{
	iSoLuongConSinhRa = 0;
	int iSoLuongConHienTai = iSoLuong;
	for (int i = 0; i < iSoLuongConHienTai; i++) {
		iSoLuongConSinhRa += rand() % iGioiHanSinh + 1;
	}

	iSoLuong += iSoLuongConSinhRa;
	return iSoLuongConSinhRa;
}