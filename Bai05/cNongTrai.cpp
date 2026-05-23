// Mã số sinh viên: 25521731
// Họ và tên sinh viên: Nguyễn Duy Thảo
// Ngày sinh: 12/10/2007
// Lớp: IT002.Q22.CNVN
#include "cNongTrai.h"
#include "cBo.h"
#include "cDe.h"
#include "cCuu.h"

cNongTrai::cNongTrai() {
	ds.push_back(new cBo());
	ds.push_back(new cDe());
	ds.push_back(new cCuu());
}

cNongTrai::~cNongTrai() {
	for (auto& x : ds) {
		delete x;
	}
}

void cNongTrai::Nhap() {
	int n;
	cout << "Nhap so luong bo ban dau: "; cin >> n;	ds[0]->SetSoLuong(n);
	cout << "Nhap so luong de ban dau: "; cin >> n;	ds[1]->SetSoLuong(n);
	cout << "Nhap so luong cuu ban dau: "; cin >> n; ds[2]->SetSoLuong(n);
}

void cNongTrai::TiengKeuDoi() {
	for (auto x : ds) {
		for (int i = 0; i < x->GetSoLuong(); i++) {
			cout << x->TiengKeu() << " ";
		}
		cout << endl;
	}
}

void cNongTrai::ThongKe() {
	int TongSua = 0;
	for (auto x : ds) {

		TongSua += x->TinhSoLitSua();
		x->TinhSoLuongConSinhRa();
	}


	cout << "Tong so con bo: " << ds[0]->GetSoLuong() << endl;
	cout << "Tong so con de: " << ds[1]->GetSoLuong() << endl;
	cout << "Tong so con cuu: " << ds[2]->GetSoLuong() << endl;

	cout << "Tong so lit sua sau mot lua: " << TongSua << endl;
}