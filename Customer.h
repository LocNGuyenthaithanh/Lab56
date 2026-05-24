#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

// Lop co so Customer
class Customer {
protected:
    string tenKhach;      // Ten khach hang
    int soLuong;          // So luong hang
    double donGia;        // Don gia hang

public:
    // Constructor
    Customer();
    Customer(string tenKhach, int soLuong, double donGia);

    // Destructor ao
    virtual ~Customer();

    // Getter
    string getTenKhach() const;
    int getSoLuong() const;
    double getDonGia() const;

    // Setter
    void setTenKhach(string tenKhach);
    void setSoLuong(int soLuong);
    void setDonGia(double donGia);

    // Phuong thuc ao
    virtual double tinhTienPhaiTra() const = 0;
    virtual string getLoaiKhach() const = 0;
};

// Lop KhachHangLoaiA
class KhachHangLoaiA : public Customer {
public:
    // Constructor
    KhachHangLoaiA();
    KhachHangLoaiA(string tenKhach, int soLuong, double donGia);

    // Ghi de phuong thuc ao
    double tinhTienPhaiTra() const override;
    string getLoaiKhach() const override;
};

// Lop KhachHangLoaiB
class KhachHangLoaiB : public Customer {
private:
    int soNamThanThiet; // So nam than thiet

public:
    // Constructor
    KhachHangLoaiB();
    KhachHangLoaiB(string tenKhach, int soLuong, double donGia, int soNamThanThiet);

    // Getter & Setter
    int getSoNamThanThiet() const;
    void setSoNamThanThiet(int soNamThanThiet);

    // Ghi de phuong thuc ao
    double tinhTienPhaiTra() const override;
    string getLoaiKhach() const override;
};

// Lop KhachHangLoaiC
class KhachHangLoaiC : public Customer {
public:
    // Constructor
    KhachHangLoaiC();
    KhachHangLoaiC(string tenKhach, int soLuong, double donGia);

    // Ghi de phuong thuc ao
    double tinhTienPhaiTra() const override;
    string getLoaiKhach() const override;
};

// Lop quan ly danh sach khach hang
class QuanLyKhachHang {
private:
    vector<Customer*> danhSachKhach; // Danh sach con tro Customer
    double tongSoTien;               // Tong so tien cong ty thu duoc

public:
    // Constructor & Destructor
    QuanLyKhachHang();
    ~QuanLyKhachHang();

    // Nhap du lieu
    void docTuFile(string tenFile);
    void themKhachHang(Customer* kh);

    // Tinh toan
    void tinhTienChoTatCa();
    double getTongSoTien() const;

    // Xuat du lieu
    void xuatRaFile(string tenFile);
    void xuatRaManHinh() const;

    // Ho tro
    int getSoLuongKhach() const;
};

#endif // CUSTOMER_H
