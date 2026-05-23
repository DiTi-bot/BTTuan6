// Mã số sinh viên: 25521731
// Họ và tên sinh viên: Nguyễn Duy Thảo
// Ngày sinh: 12/10/2007
// Lớp: IT002.Q22.CNVN
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

class cNhanVien
{
protected:
	string sMaNhanVien;
	string sHoTen;
	int iTuoi;
	string sSoDienThoai;
	string sEmail;
	double dLuongCoBan;
public:
	virtual ~cNhanVien() {}

	virtual void Nhap() {
		cin.ignore();
		cout << "Nhap ma nhan vien: "; getline(cin, sMaNhanVien);
		cout << "Nhap ho ten nhan vien: "; getline(cin, sHoTen);
		cout << "Nhap tuoi: "; cin >> iTuoi;
		cin.ignore();
		cout << "Nhap so dien thoai: "; getline(cin, sSoDienThoai);
		cout << "Nhap email: "; getline(cin, sEmail);
		cout << "Nhap luoong co ban: "; cin >> dLuongCoBan;
	}

	virtual void Xuat() {
		cout << left << setw(10) << sMaNhanVien
			<< setw(15) << sHoTen
			<< setw(10) << iTuoi
			<< setw(15) << sSoDienThoai
			<< setw(20) << sEmail;
	}

	virtual double TinhLuong() = 0;
};

class cLapTrinhVien : public cNhanVien 
{
private:
	int iGioOverTime;
public:
	void Nhap() override {
		cNhanVien::Nhap();
		cout << "Nhap so gio overtime: "; cin >> iGioOverTime;
	}

	double TinhLuong() override {
		return dLuongCoBan + iGioOverTime * 200000;
	}

	void Xuat() override {
		cNhanVien::Xuat();
		cout << " | So gio lam them " << setw(3) << iGioOverTime
			<< "Luong" << setw(10) << (long long)TinhLuong() << endl;
	}

};

class cKiemChungVien : public cNhanVien 
{
private:
	int iSoLoiPhatHien;
public:
	void Nhap() override {
		cNhanVien::Nhap();
		cout << "Nhap so loi phat hien duoc: "; cin >> iSoLoiPhatHien;
	}

	double TinhLuong() override {
		return dLuongCoBan + iSoLoiPhatHien * 50000;
	}

	void Xuat() override {
		cNhanVien::Xuat();
		cout << " | So loi phat hien" << setw(3) << iSoLoiPhatHien
			<< "Luong" << setw(10) << (long long)TinhLuong() << endl;
	}
};

class cQuanLy {
private:
	vector<cNhanVien*> ds;
public:
	~cQuanLy() { for (auto x : ds) delete x; ds.clear(); }

	void NhapDS() {
		int n;
		cout << "=== NHAP THONG TIN LAP TRINH VIEN ===" << endl;
		cout << "Nhap so luong nhan vien: "; cin >> n;
		for (int i = 0; i < n; i++) {
			cNhanVien* nv = new cLapTrinhVien();
			nv->Nhap();
			ds.push_back(nv);
		}

		cout << "=== NHAP THONG TIN KIEM CHUNG VIEN ===" << endl;
		cout << "Nhap so luong nhan vien: "; cin >> n;
		for (int i = 0; i < n; i++) {
			cNhanVien* nv = new cKiemChungVien();
			nv->Nhap();
			ds.push_back(nv);
		}
	}

	void XuatDS() {
		cout << "=== DANH SACH NHAN VIEN ===" << endl;
		cout << left << setw(10) << "Ma nhan vien"
			<< setw(15) << "Ho ten"
			<< setw(6) << "Tuoi"
			<< setw(12) << "SDT"
			<< setw(20) << "Email"
			<< " | Chi tiet" << endl;
		for (auto x : ds) x->Xuat();
	}
	
	void XuatLuongThapHonTB() {
		double dTongTien = 0;
		for (auto x : ds)
			dTongTien += x->TinhLuong();
		double dTrungBinh = dTongTien / ds.size();

		cout << "=== NHAN VIEN CO LUONG THAP HON LUONG TRUNG BINH ===" << endl;
		cout << "Luong trung binh: " << dTrungBinh << endl;
		for (auto x : ds) {
			if (x->TinhLuong() < dTrungBinh)
				x->Xuat();
		}
	}

	void XuatLuongMaxMin() {
		cNhanVien* MaxNV = ds[0], * MinNV = ds[0];
		for (auto x : ds) {
			if (x->TinhLuong() > MaxNV->TinhLuong()) MaxNV = x;
			if (x->TinhLuong() < MinNV->TinhLuong()) MinNV = x;
		}
		cout << "=== LUONG CAO NHAT VA THAP NHAT ===" << endl;
		cout << "Nhan vien luong cao nhat: "; MaxNV->Xuat();
		cout << endl;
		cout << "Nhan vien luong thap nhat: "; MinNV->Xuat();
	}

	void ThongKe() {
		cNhanVien* LTVMax = nullptr, * KCVMin = nullptr;
		for (auto x : ds) {
			if (dynamic_cast<cLapTrinhVien*>(x)) {
				if (!LTVMax || x->TinhLuong() > LTVMax->TinhLuong())
					LTVMax = x;
			}
			else if (dynamic_cast<cKiemChungVien*>(x)) {	
				if (!KCVMin || x->TinhLuong() < KCVMin->TinhLuong())
					KCVMin = x;
			}
		}
	}
};

