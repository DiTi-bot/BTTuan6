// Mã số sinh viên: 25521731
// Họ và tên sinh viên: Nguyễn Duy Thảo
// Ngày sinh: 12/10/2007
// Lớp: IT002.Q22.CNVN
#pragma once
#include "cGiaSuc.h"
class cBo : public cGiaSuc
{
public:
	cBo();
	string TiengKeu() override;
	int TinhSoLitSua() override;
};

