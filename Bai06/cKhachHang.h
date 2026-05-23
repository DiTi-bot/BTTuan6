// Mã số sinh viên: 25521731
// Họ và tên sinh viên: Nguyễn Duy Thảo
// Ngày sinh: 12/10/2007
// Lớp: IT002.Q22.CNVN
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
using namespace std;
class cKhachHang
{
protected:
	string sTen;
	int iSoLuongHang = 0;
	double dDonGiaHang = 0.0;
public:
	virtual ~cKhachHang() {}
	
	virtual void Nhap() {
		cin.ignore();
		getline(cin, sTen);
		cin >> iSoLuongHang >> dDonGiaHang;
	}

	string GetTen() {
		return sTen;
	}

	virtual double TinhTien() = 0;
};

class cKhachHangA : public cKhachHang 
{
public:
	double TinhTien() override {
		return iSoLuongHang * dDonGiaHang * 1.1;
	}
};

class cKhachHangB : public cKhachHang
{
private:
	int iSoNamThanThiet = 0;
public:
	void Nhap() override {
		cKhachHang::Nhap();
		cin >> iSoNamThanThiet;
	}

	double TinhTien() override {
		double dKhuyenMai = max(iSoNamThanThiet * 0.05, 0.50);
		return iSoLuongHang * dDonGiaHang * (1.0 - dKhuyenMai) * 1.1;
	}
};

class cKhachHangC : public cKhachHang
{
public:
	double TinhTien() override {
		return (iSoLuongHang * dDonGiaHang * 0.5) * 1.1;
	}
};

class cQuanLy 
{
private:
	vector<cKhachHang*> ds;
	int x = 0, y = 0, z = 0;
public:
	~cQuanLy() {
		for (auto x : ds)
			delete x;
		ds.clear();
	}

	void NhapDS() {
		if (!(cin >> x >> y >> z))	return;
		cout << x << " " << y << " " << z << endl;

		for (int i = 0; i < x; i++) {
			cKhachHang* kh = new cKhachHangA();
			kh->Nhap();
			ds.push_back(kh);
		}

		for (int i = 0; i < y; i++) {
			cKhachHang* kh = new cKhachHangB();
			kh->Nhap();
			ds.push_back(kh);
		}

		for (int i = 0; i < z; i++) {
			cKhachHang* kh = new cKhachHangC();
			kh->Nhap();
			ds.push_back(kh);
		}

	}

	void XuatDS() {
		double dTongTien = 0;
		cout << fixed << setprecision(0);
		for (auto x : ds) {
			double Tien = x->TinhTien();
			cout << x->GetTen() << endl;
			cout << Tien << endl;
			dTongTien += Tien;
		}
		cout << dTongTien;
	}

};