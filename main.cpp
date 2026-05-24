#include "Customer.h"
#include <iostream>

using namespace std;

int main() {
    QuanLyKhachHang qlkh;
    int chon;

    cout << "========== QUAN LY KHACH HANG CONG TY XYZ ==========\n";

    while (true) {
        cout << "\n1. Doc du lieu tu file XYZ.INP\n";
        cout << "2. Xuat ket qua ra man hinh\n";
        cout << "3. Xuat ket qua ra file XYZ.OUT\n";
        cout << "4. Xem thong tin chi tiet\n";
        cout << "0. Thoat\n";
        cout << "Chon chuc nang: ";
        cin >> chon;

        switch (chon) {
        case 1:
            qlkh.docTuFile("XYZ.INP");
            break;

        case 2:
            if (qlkh.getSoLuongKhach() == 0) {
                cout << "\nVui long nhap du lieu tu file truoc!\n";
            } else {
                qlkh.tinhTienChoTatCa();
                qlkh.xuatRaManHinh();
            }
            break;

        case 3:
            if (qlkh.getSoLuongKhach() == 0) {
                cout << "\nVui long nhap du lieu tu file truoc!\n";
            } else {
                qlkh.tinhTienChoTatCa();
                qlkh.xuatRaFile("XYZ.OUT");
            }
            break;

        case 4: {
            cout << "\n========== THONG TIN CHI TIET ==========\n";
            cout << "- Loai A: So tien = So luong * Don gia + VAT 10%\n";
            cout << "- Loai B: So tien = (So luong * Don gia) * (100% - Khuyen mai) + VAT 10%\n";
            cout << "         Khuyen mai = MAX(Nam than thiet * 5%, 50%)\n";
            cout << "- Loai C: So tien = (So luong * Don gia) * 50% + VAT 10%\n";
            break;
        }

        case 0:
            cout << "\nCam on da su dung chuong trinh!\n";
            return 0;

        default:
            cout << "\nLua chon khong hop le!\n";
        }
    }

    return 0;
}
