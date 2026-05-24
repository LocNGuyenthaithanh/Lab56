#include "Customer.h"
#include <cmath>
#include <algorithm>

using namespace std;

// ============== LOP CUSTOMER ==============

Customer::Customer() : tenKhach(""), soLuong(0), donGia(0.0) {}

Customer::Customer(string tenKhach, int soLuong, double donGia)
    : tenKhach(tenKhach), soLuong(soLuong), donGia(donGia) {}

Customer::~Customer() {}

string Customer::getTenKhach() const { return tenKhach; }
int Customer::getSoLuong() const { return soLuong; }
double Customer::getDonGia() const { return donGia; }

void Customer::setTenKhach(string tenKhach) { this->tenKhach = tenKhach; }
void Customer::setSoLuong(int soLuong) { this->soLuong = soLuong; }
void Customer::setDonGia(double donGia) { this->donGia = donGia; }

// ============== LOP KHACHHANGLOAIA ==============

KhachHangLoaiA::KhachHangLoaiA() : Customer() {}

KhachHangLoaiA::KhachHangLoaiA(string tenKhach, int soLuong, double donGia)
    : Customer(tenKhach, soLuong, donGia) {}

double KhachHangLoaiA::tinhTienPhaiTra() const {
    double tienHang = soLuong * donGia;
    double thueVAT = tienHang * 0.1;
    return tienHang + thueVAT;
}

string KhachHangLoaiA::getLoaiKhach() const { return "A"; }

// ============== LOP KHACHHANGLOAIB ==============

KhachHangLoaiB::KhachHangLoaiB() : Customer(), soNamThanThiet(0) {}

KhachHangLoaiB::KhachHangLoaiB(string tenKhach, int soLuong, double donGia, int soNamThanThiet)
    : Customer(tenKhach, soLuong, donGia), soNamThanThiet(soNamThanThiet) {}

int KhachHangLoaiB::getSoNamThanThiet() const { return soNamThanThiet; }
void KhachHangLoaiB::setSoNamThanThiet(int soNamThanThiet) { this->soNamThanThiet = soNamThanThiet; }

double KhachHangLoaiB::tinhTienPhaiTra() const {
    // Tinh phan tram khuyen mai: MAX(so nam * 5%, 50%)
    double phanTramKhuyenMai = min(soNamThanThiet * 0.05, 0.5);

    double tienHang = soLuong * donGia;
    double tienSauKhuyenMai = tienHang * (1.0 - phanTramKhuyenMai);
    double thueVAT = tienSauKhuyenMai * 0.1;

    return tienSauKhuyenMai + thueVAT;
}

string KhachHangLoaiB::getLoaiKhach() const { return "B"; }

// ============== LOP KHACHHANGLOAIC ==============

KhachHangLoaiC::KhachHangLoaiC() : Customer() {}

KhachHangLoaiC::KhachHangLoaiC(string tenKhach, int soLuong, double donGia)
    : Customer(tenKhach, soLuong, donGia) {}

double KhachHangLoaiC::tinhTienPhaiTra() const {
    double tienHang = soLuong * donGia;
    double tienSauGiam = tienHang * 0.5;
    double thueVAT = tienSauGiam * 0.1;

    return tienSauGiam + thueVAT;
}

string KhachHangLoaiC::getLoaiKhach() const { return "C"; }

// ============== LOP QUANLYKHACHHANG ==============

QuanLyKhachHang::QuanLyKhachHang() : tongSoTien(0.0) {}

QuanLyKhachHang::~QuanLyKhachHang() {
    for (Customer* kh : danhSachKhach) {
        delete kh;
    }
    danhSachKhach.clear();
}

void QuanLyKhachHang::docTuFile(string tenFile) {
    ifstream file(tenFile);

    if (!file.is_open()) {
        cerr << "Loi: Khong the mo file " << tenFile << endl;
        return;
    }

    int x, y, z;
    file >> x >> y >> z;

    // Doc khach hang loai A
    for (int i = 0; i < x; i++) {
        string tenKhach;
        int soLuong;
        double donGia;

        file >> tenKhach >> soLuong >> donGia;

        KhachHangLoaiA* kh = new KhachHangLoaiA(tenKhach, soLuong, donGia);
        danhSachKhach.push_back(kh);
    }

    // Doc khach hang loai B
    for (int i = 0; i < y; i++) {
        string tenKhach;
        int soLuong;
        double donGia;
        int soNamThanThiet;

        file >> tenKhach >> soLuong >> donGia >> soNamThanThiet;

        KhachHangLoaiB* kh = new KhachHangLoaiB(tenKhach, soLuong, donGia, soNamThanThiet);
        danhSachKhach.push_back(kh);
    }

    // Doc khach hang loai C
    for (int i = 0; i < z; i++) {
        string tenKhach;
        int soLuong;
        double donGia;

        file >> tenKhach >> soLuong >> donGia;

        KhachHangLoaiC* kh = new KhachHangLoaiC(tenKhach, soLuong, donGia);
        danhSachKhach.push_back(kh);
    }

    file.close();
    cout << "Thanh cong: Da doc " << danhSachKhach.size() << " khach hang tu file.\n";
}

void QuanLyKhachHang::themKhachHang(Customer* kh) {
    danhSachKhach.push_back(kh);
}

void QuanLyKhachHang::tinhTienChoTatCa() {
    tongSoTien = 0.0;
    for (Customer* kh : danhSachKhach) {
        tongSoTien += kh->tinhTienPhaiTra();
    }
}

double QuanLyKhachHang::getTongSoTien() const {
    return tongSoTien;
}

void QuanLyKhachHang::xuatRaManHinh() const {
    cout << "\n========== DANH SACH KHACH HANG VA TIEN PHAI TRA ==========\n";
    cout << left << setw(25) << "Ten Khach Hang" << setw(12) << "So Luong"
         << setw(12) << "Don Gia" << setw(10) << "Loai" << setw(20) << "So Tien Phai Tra" << endl;
    cout << string(79, '=') << endl;

    for (const Customer* kh : danhSachKhach) {
        cout << left << setw(25) << kh->getTenKhach()
             << setw(12) << kh->getSoLuong()
             << setw(12) << fixed << setprecision(0) << kh->getDonGia()
             << setw(10) << kh->getLoaiKhach()
             << setw(20) << fixed << setprecision(2) << kh->tinhTienPhaiTra() << endl;
    }

    cout << string(79, '=') << endl;
    cout << "TONG SO TIEN CONG TY THU DUOC: " << fixed << setprecision(2) << tongSoTien << " VND\n";
}

void QuanLyKhachHang::xuatRaFile(string tenFile) {
    ofstream file(tenFile);

    if (!file.is_open()) {
        cerr << "Loi: Khong the tao file " << tenFile << endl;
        return;
    }

    for (const Customer* kh : danhSachKhach) {
        file << kh->getTenKhach() << "\n";
        file << fixed << setprecision(2) << kh->tinhTienPhaiTra() << "\n";
    }

    file << "TongSoTienCongTyThuDuoc\n";
    file << fixed << setprecision(2) << tongSoTien << "\n";

    file.close();
    cout << "\nThanhcong: Da xuat ket qua ra file " << tenFile << endl;
}

int QuanLyKhachHang::getSoLuongKhach() const {
    return danhSachKhach.size();
}
