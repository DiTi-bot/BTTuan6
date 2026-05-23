// Mã số sinh viên: 25521731
// Họ và tên sinh viên: Nguyễn Duy Thảo
// Ngày sinh: 12/10/2007
// Lớp: IT002.Q22.CNVN
#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

struct sNgay {
	int iDay;
	int iMonth;
	int iYear;

	long long ToValue() const {
		return (long long)iYear * 10000 + iMonth * 100 + iDay;
	}
};

class cNhanVien
{
protected:
	string sHoTen;
	sNgay sNgaySinh = {0, 0, 0};
	double dLuong = 0.0;
public:
	cNhanVien() : sHoTen(), sNgaySinh{0,0,0}, dLuong(0.0) {}
	virtual ~cNhanVien() {}

	virtual void Nhap() {
		cin.ignore();
		cout << "Nhap ho ten: "; getline(cin, sHoTen);
		cout << "Nhap ngay sinh: ";
		cin >> sNgaySinh.iDay >> sNgaySinh.iMonth >> sNgaySinh.iYear;
	}

	virtual void Xuat() {
		cout << left << setw(20) << sHoTen
			<< setw(2) << sNgaySinh.iDay << "/" << setw(2) << sNgaySinh.iMonth << "/" << setw(2) << sNgaySinh.iYear;
	}

	sNgay GetNgaySinh() {
		return sNgaySinh;
	}

	virtual double TinhLuong() = 0;

};

class cVanPhong : public cNhanVien {
private:
	int iSoNgayLamViec;
public:
	void Nhap() override {
		cNhanVien::Nhap();
		cout << "Nhap so ngay lam viec: "; cin >> iSoNgayLamViec;
	}

	double TinhLuong() override {
		return iSoNgayLamViec * 100000;
	}

	void Xuat() override {
		cNhanVien::Xuat();
		cout << right << setw(15) << (long long)TinhLuong() << " VND" << endl;
	}
};

class cSanXuat : public cNhanVien {
private:
	double dLuongCanBan;
	int iSoSanPham;
public:
	void Nhap() override {
		cNhanVien::Nhap();
		cout << "Nhap luong can ban: "; cin >> dLuongCanBan;
		cout << "Nhap so san pham: "; cin >> iSoSanPham;
	}

	double TinhLuong() override {
		return dLuongCanBan + iSoSanPham * 5000;
	}

	void Xuat() override {
		cNhanVien::Xuat();
		cout << right << setw(15) << (long long)TinhLuong() << " VND" << endl;
	}
};

class cQuanLy {
private:
	vector<cNhanVien*> ds;
public:

	~cQuanLy() {
		for (auto nv : ds) {
			delete nv;
		}
		ds.clear();
	}

	void NhapDS() {
		int n, pick;
		cout << "Nhap so luong nhan vien: "; cin >> n;
		for (int i = 0; i < n; i++) {
			cout << "\nChon loai (1: Van phong, 2: San xuat)"; cin >> pick;
			cNhanVien* nv = (pick == 1) ? (cNhanVien*)new cVanPhong() : (cNhanVien*)new cSanXuat();
			nv->Nhap();
			ds.push_back(nv);
		}
	}

	void XuatDS() {
		cout << "=== DANH SACH NHAN VIEN ===" << endl;
		cout << left << setw(20) << "Ho ten" << setw(15) << "Ngay sinh"
			<< right << setw(15) << "Luong" << endl;
		for (auto nv : ds) nv->Xuat();
	}

	double TinhTongLuong() {
		double tong = 0;
		for (auto nv : ds)
			tong += nv->TinhLuong();

		return tong;

	}

	void NhanVienLuongThapNhat() {
		cNhanVien* res = nullptr;
		for (auto x : ds) {
			cSanXuat* sx = dynamic_cast<cSanXuat*>(x);
			if (sx) {
				if (res == nullptr || sx->TinhLuong() < res->TinhLuong())
					res = sx;
			}
		}
		cout << "=== NHAN VIEN SAN XUAT LUONG THAP NHAT ===" << endl;
		if (res) {
			res->Xuat();
		}
		else
			cout << "Khong co nhan vien nao" << endl;
	}

	void NhanVienTuoiCaoNhat() {
		cNhanVien* res = nullptr;
		for (auto x : ds) {
			cVanPhong* vp = dynamic_cast<cVanPhong*>(x);
			if (vp) {
				if (res == nullptr || vp->GetNgaySinh().ToValue() < res->GetNgaySinh().ToValue())
					res = vp;
			}
		}
		cout << "=== NHAN VIEN TUOI CAO NHAT ===" << endl;
		if (res)
			res->Xuat();
		else cout << "Khong co nhan vien van phong nao" << endl;
	}

};

