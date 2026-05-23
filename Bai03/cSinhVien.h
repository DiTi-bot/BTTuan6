// Mã số sinh viên: 25521731
// Họ và tên sinh viên: Nguyễn Duy Thảo
// Ngày sinh: 12/10/2007
// Lớp: IT002.Q22.CNVN
#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
using namespace std;
class cSinhVien
{
protected:
	string sMSSV;
	string sHoTen;
	string sDiaChi;
	int iTinChi;
	double dGPA;
public:
	virtual ~cSinhVien() {}

	virtual void Nhap() {
		cout << "Nhap MSSV: "; cin >> sMSSV;
		cin.ignore();
		cout << "Nhap ho ten: "; getline(cin, sHoTen);
		cout << "Nhap dia chi: "; getline(cin, sDiaChi);
		cout << "Nhap tong tin chi: "; cin >> iTinChi;
		cout << "Nhap diem trung binh: "; cin >> dGPA;
	}

	virtual void Xuat() {
		cout << left << setw(10) << sMSSV
			<< setw(20) << sHoTen
			<< setw(10) << iTinChi
			<< setw(8) << dGPA;
	}

	virtual bool TotNghiep() = 0;

	double GetGPA() {
		return dGPA;
	}

	string GetHoTen() {
		return sHoTen;
	}
};

class cCaoDang : public cSinhVien {
private:
	double dDiemThiTN;
public:
	void Nhap() override {
		cSinhVien::Nhap();
		cout << "Nhap diem thi tot nghiep: "; cin >> dDiemThiTN;
	}
	bool TotNghiep() override {
		return (iTinChi >= 120 && dGPA >= 5 && dDiemThiTN >= 5);
	}

	void Xuat() override {
		cSinhVien::Xuat();
		cout << left << setw(20) << "Thi TN" << setw(8) << dDiemThiTN << endl;
	}
};

class cDaiHoc : public cSinhVien {
private:
	string sTenLV;
	double dDiemLV;
public:
	void Nhap() override {
		cSinhVien::Nhap();
		cin.ignore();
		cout << "Nhap ten luan van: "; getline(cin, sTenLV);
		cout << "Nhap diem luan van: "; cin >> dDiemLV;
	}

	bool TotNghiep() override {
		return (iTinChi >= 170 && dGPA >= 5 && dDiemLV >= 5);
	}

	void Xuat() override {
		cSinhVien::Xuat();
		cout << setw(20) << sTenLV << setw(8) << dDiemLV << endl; 
	}
};

class cQuanLy {
private:
	vector<cSinhVien*> ds;
public:
	void NhapDS() {
		int n;
		cout << "\n=== NHAP SINH VIEN DAI HOC ===" << endl;
		cout << "Nhap so luong sinh vien: "; cin >> n;
		for (int i = 0; i < n; i++) {
			cDaiHoc* dh = new cDaiHoc();
			dh->Nhap();
			ds.push_back(dh);
		}
		cout << "\n=== NHAP SINH VIEN CAO DANG ===" << endl;
		cout << "Nhap so luong sinh vien: "; cin >> n;
		for (int i = 0; i < n; i++) {
			cCaoDang* cd = new cCaoDang();
			cd->Nhap();
			ds.push_back(cd);
		}
	}

	void XuatDS() {
		cout << "=== DANH SACH SINH VIEN ===" << endl;
		cout << left << setw(10) << "MSSV"
			<< setw(20) << "Ho Ten"
			<< setw(10) << "Tin Chi"
			<< setw(8) << "GPA" 
			<< setw(20) << "Luan Van/Thi TN"
			<< setw(8) << "Diem LV/TN" << endl;
		for (auto sv : ds) sv->Xuat();
		cout << endl;
	}

	void XuatCoDK(bool TN) {
		cout << (TN ? "\n=== DANH SACH SINH VIEN DU DIEU KIEN TOT NGHIEP ===\n"
			: "\n=== DANH SACH SINH VIEN KHONG DU DIEU KIEN TOT NGHIEP ===\n");
		for (auto sv : ds) {
			if (sv->TotNghiep() == TN)
				sv->Xuat();
		}
		cout << endl;
	}

	void GPAMAXDH() {
		cDaiHoc* maxSV = nullptr;
		for (auto sv : ds) {
			cDaiHoc* dh = dynamic_cast<cDaiHoc*>(sv);
			if (dh) {
				if (maxSV == nullptr || dh->GetGPA() > maxSV->GetGPA())
					maxSV = dh;
			}
		}
		if (maxSV) {
			cout << "\nSinh vien Dai Hoc co GPA cao nhat: " << maxSV->GetHoTen();
			cout << endl;
			cout << "GPA: " << maxSV->GetGPA();
		}
		cout << endl;
	}

	void GPAMAXCD() {
		cCaoDang* maxSV = nullptr;
		for (auto sv : ds) {
			cCaoDang* cd = dynamic_cast<cCaoDang*>(sv);
			if (cd) {
				if (maxSV == nullptr || cd->GetGPA() > maxSV->GetGPA())
					maxSV = cd;
			}
		}
		if (maxSV) {
			cout << "\nSinh vien Cao Dang co GPA cao nhat: " << maxSV->GetHoTen();
			cout << endl;
			cout << "GPA: " << maxSV->GetGPA();
		}
	}

};

