// Mã số sinh viên: 25521731
// Họ và tên sinh viên: Nguyễn Duy Thảo
// Ngày sinh: 12/10/2007
// Lớp: IT002.Q22.CNVN
#pragma once
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
using namespace std;
class cGiaSuc
{
protected:
	int iSoLuong;
	int iSoLuongConSinhRa;
	int iSoLitSua;
	int iGioiHanSinh;
public:
	cGiaSuc() : iSoLuong(0), iSoLuongConSinhRa(0), iSoLitSua(0), iGioiHanSinh(0) {}
	virtual ~cGiaSuc() {}
	void SetSoLuong(int n);
	int GetSoLuong();
	int GetSoLitSua();
	virtual int TinhSoLuongConSinhRa();
	virtual int TinhSoLitSua() = 0;
	virtual string TiengKeu() = 0;
};

