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

struct sDate {
    int iDay, iMonth, iYear;
};

class cGiaoDichBDS {
protected:
    string sMaGiaoDich;
    sDate sNgayGiaoDich;
    double dDonGia;
    double dDienTich;
    int iLoai;

public:
    virtual void Nhap() {
        cout << "Nhap ma giao dich: "; cin >> sMaGiaoDich;
        cout << "Nhap ngay giao dich (dd mm yyyy): ";
        cin >> sNgayGiaoDich.iDay >> sNgayGiaoDich.iMonth >> sNgayGiaoDich.iYear;
        cout << "Nhap don gia: "; cin >> dDonGia;
        cout << "Nhap dien tich: "; cin >> dDienTich;
    }

    virtual void Xuat() {
        cout << left << setw(10) << sMaGiaoDich
            << setw(2) << sNgayGiaoDich.iDay << "/" << setw(2) << sNgayGiaoDich.iMonth << "/" << setw(6) << sNgayGiaoDich.iYear
            << right << setw(12) << (long long)dDonGia
            << setw(10) << dDienTich;
    }

    virtual double TinhThanhTien() = 0;

    sDate GetNgay() {
        return sNgayGiaoDich;
    }
    int GetLoai() {
        return iLoai;
    }

};

class cGiaoDichDat : public cGiaoDichBDS {
private:
    char cLoaiDat;
public:
    cGiaoDichDat() { iLoai = 1; }
    void Nhap() override {
        cGiaoDichBDS::Nhap();
        cout << "Nhap loai dat (A/B/C): "; cin >> cLoaiDat;
    }

    double TinhThanhTien() override {
        if (cLoaiDat == 'A' || cLoaiDat == 'a')
            return dDienTich * dDonGia * 1.5;
        return dDienTich * dDonGia;
    }

    void Xuat() override {
        cGiaoDichBDS::Xuat();
        cout << " | Loai dat " << left << setw(5) << cLoaiDat
            << right << setw(15) << "Gia Tien" << (long long)TinhThanhTien() << " VND" << endl;
    }
};

class cGiaoDichNhaPho : public cGiaoDichBDS {
private:
    string sLoaiNha;
    string sDiaChi;
public:
    cGiaoDichNhaPho() { iLoai = 2; }
    void Nhap() override {
        cGiaoDichBDS::Nhap();
        cin.ignore();
        cout << "Nhap loai nha (cao cap/thuong): "; getline(cin, sLoaiNha);
        cout << "Nhap dia chi: "; getline(cin, sDiaChi);
    }

    double TinhThanhTien() override {
        if (sLoaiNha == "cao cap")
            return dDienTich * dDonGia;
        return dDienTich * dDonGia * 0.9;
    }

    void Xuat() override {
        cGiaoDichBDS::Xuat();
        cout << " | Loai Nha" << left << setw(10) << sLoaiNha
            << setw(15) << "Dia chi" << sDiaChi
            << right << setw(15) << "Gia tien" << (long long)TinhThanhTien() << " VND" << endl;
    }
};

class cGiaoDichChungCu : public cGiaoDichBDS {
private:
    string sMaCan;
    int iViTriTang;
public:
    cGiaoDichChungCu() { iLoai = 3; }
    void Nhap() override {
        cGiaoDichBDS::Nhap();
        cout << "Nhap ma can: "; cin >> sMaCan;
        cout << "Nhap vi tri tang: "; cin >> iViTriTang;
    }

    double TinhThanhTien() override {
        if (iViTriTang == 1)
            return dDienTich * dDonGia * 2;
        else if (iViTriTang >= 15)
            return dDienTich * dDonGia * 1.2;
        return dDienTich * dDonGia;
    }

    void Xuat() override {
        cGiaoDichBDS::Xuat();
        cout << " | Ma can" << left << setw(8) << sMaCan
            << "Tang" << setw(4) << iViTriTang
            << right << setw(15) << "Gia tien" << (long long)TinhThanhTien() << " VND" << endl;
    }
};

class cQuanLy {
private:
    vector<cGiaoDichBDS*> ds;
    double dDat = 0, dNha = 0, dChung = 0;
    double dTongTien = 0;
public:
    ~cQuanLy() {
        for (auto x : ds) {
            delete x;
        }
        ds.clear();
    }

    void NhapDS() {
        int n;

        cout << "=== DANH SACH GIAO DICH DAT ===" << endl;
        cout << "Nhap so luong: "; cin >> n;
        for (int i = 0; i < n; i++) {
            cGiaoDichBDS* dat = new cGiaoDichDat();
            dat->Nhap();
            ds.push_back(dat);
            dDat++;
        }

        cout << "=== DANH SACH GIAO DICH NHA PHO ===" << endl;
        cout << "Nhap so luong: "; cin >> n;
        for (int i = 0; i < n; i++) {
            cGiaoDichBDS* dat = new cGiaoDichNhaPho();
            dat->Nhap();
            ds.push_back(dat);
            dNha++;
        }

        cout << "=== DANH SACH GIAO DICH CHUNG CU ===" << endl;
        cout << "Nhap so luong: "; cin >> n;
        for (int i = 0; i < n; i++) {
            cGiaoDichBDS* dat = new cGiaoDichChungCu();
            dat->Nhap();
            dTongTien += dat->TinhThanhTien();
            ds.push_back(dat);
            dChung++;
        }
    }

    void XuatDS() {
        cout << left << setw(10) << "Ma GD"
            << setw(12) << "Ngay"
            << right << setw(12) << "Don gia"
            << setw(10) << " | Chi tiet" << endl;
        for (auto x : ds)
            x->Xuat();
    }

    void ThongKeSoLuong() {
        cout << "=== THONG KE SO LUONG ===" << endl;
        cout << "Dat: " << dDat << endl;
        cout << "Nha dat: " << dNha << endl;
        cout << "Chung cu: " << dChung << endl;
    }

    void TrungBinhGiaChungCu() {
        cout << "=== TRUNG BINH GIA CHUNG CU ===" << endl;
        cout << "Tien: " << (long long)(dTongTien / dChung) << endl;
    }

    void GiaoDichNhaPhoMax() {
        cGiaoDichBDS* Max = nullptr;

        for (auto x : ds) {
            if (x->GetLoai() == 2) {
                if (Max == nullptr || x->TinhThanhTien() > Max->TinhThanhTien()) {
                    Max = x;
                }
            }
        }

        if (Max != nullptr) {
            cout << "\n=== GIAO DICH NHA PHO CO THANH TIEN CAO NHAT ===" << endl;
            Max->Xuat();
        }
        else {
            cout << "Khong co giao dich nha pho nao trong danh sach!" << endl;
        }
    }

    void XuatGD1204() {
        cout << "\n=== GIAO DICH THANG 12/2024 ===\n";
        bool found = false;
        for (auto x : ds) {
            if (x->GetNgay().iMonth == 12 && x->GetNgay().iYear == 2024) {
                x->Xuat();
                found = true;
            }
        }
        if (!found) cout << "Khong tim thay giao dich nao." << endl;
    }
};