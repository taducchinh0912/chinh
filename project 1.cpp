#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
struct Taikhoan {
	string username;
	string password;
};
struct Phim {
	string maPhim;
	string tenPhim;
	double giaVe;
};
struct Ve {
	string maVe;
	string tenKhachHang;
	string maPhim;
	int hangGhe;
	int cotGhe;
	bool daHuy;
};
//hàm đăng nhập
bool dangnhap(Taikhoan taikhoan){
	int count = 0;
	string username;
	string password;
	cout << "======== Dang nhap ========" << endl;
	do {
		cout << "Nhập username : ";
		getline(cin, username);
		cout << "Nhập password : ";
		getline(cin, password);
		if (username == taikhoan.username && password == taikhoan.password) {
			cout << "Đăng nhập thành công !!!" << endl;
			return true;
		}
		count++;
		if (count == 3) {
			cout << "bạn đã nhập sai 3 lần !!!" << endl;
			return false;
		}
	} while (username != taikhoan.username || password != taikhoan.password);
	return false;
}
//hàm tìm vị trí của bộ phim dựa vào mã
int timvitriphim(Phim* dsphim, int sophim, string maphim) {
	for (int i = 0;i < sophim;i++) {
		if ((*(dsphim + i)).maPhim == maphim) {
			return i;
		}
	}
	return -1;
}
//nhập danh sách phim
void nhapdanhsach(Phim* dsphim, int& sophim) {
	int n;
	if (sophim >= 20) {
		cout << "Danh sach phim da day." << endl;
		return;
	}
	do {
		cout << "nhập số phim muốn thêm : ";
		cin >> n;
		cin.ignore();
		if (n <= 0 || n > 20 - sophim) {
			cout << "Nhap thong tin khong hop le" << endl;
			cout << "Nhap lai di boi vi hien chi co the them " << 20 - sophim << " phim vao danh sach." << endl;
		}
	} while (n <= 0 || n > 20 - sophim);
	for (int i = 0;i < n;i++) {
		cout << "\nNHAP THONG TIN PHIM THU " << i + 1 << ": " << endl;
		string maphim;
		do {
			cout << "nhập mã phim : ";
			getline(cin, maphim);
			if (timvitriphim(dsphim, sophim, maphim)!=-1) {
				cout << "mã phim trùng, vui lòng nhập lại !!!" << endl;
			}
		} while (timvitriphim(dsphim, sophim, maphim) != -1);
		dsphim[sophim].maPhim = maphim;
		cout << "Nhap ten phim: ";
		getline(cin, dsphim[sophim].tenPhim);
		do {
			cout << "nhập giá vé : ";
			cin >> dsphim[sophim].giaVe;
			cin.ignore();
			if (dsphim[sophim].giaVe <= 0) {
				cout << "vui lòng nhập lại giá vé >= 0 !!!" << endl;
			}
		} while (dsphim[sophim].giaVe <= 0);
		sophim++;
		cout<<"Them phim vao danh sach thanh cong." << endl;
	}
}
//hiển thị danh sách phim
void hienthidanhsach(Phim* dsphim, int sophim) {
	if (sophim == 0) {
		cout << "Danh sach phim dang trong." << endl;
		return;
	}
	cout << "======================DANH SACH PHIM====================" << endl;

	cout << left << setw(15) << "Ma phim " << setw(30) << "Ten phim " << setw(15) << " Gia ve " << endl;

	cout << "------------------------------------------------------------" << endl;

	for (int i = 0; i < sophim; i++) {
		cout << left << setw(15) << dsphim[i].maPhim << setw(30) << dsphim[i].tenPhim << setw(15) << fixed << setprecision(0) << dsphim[i].giaVe << " VND" << endl;
	}

	cout << "------------------------------------------------------------" << endl;
}
//tìm kiếm phim
void timkiemphim(Phim* dsphim, int sophim) {
	string maphim;
	cout << "nhập mã phim cần tìm : ";
	getline(cin, maphim);
	bool timthay = false;
	for (int i = 0;i < sophim;i++) {
		if (dsphim[i].maPhim == maphim) {
			if (!timthay) {
				cout << "======================DANH SACH PHIM====================" << endl;
				cout << left << setw(15) << "Ma phim " << setw(30) << "Ten phim " << setw(15) << " Gia ve " << endl;
				cout << "------------------------------------------------------------" << endl;
				cout << left << setw(15) << dsphim[i].maPhim << setw(30) << dsphim[i].tenPhim << setw(15) << fixed << setprecision(0) << dsphim[i].giaVe << " VND" << endl;
			}
		}
		timthay = true;
	}
	if (!timthay) {
		cout << "không tìm thấy phim phù hợp !!!" << endl;
	}
}
//khởi tạo ghế
void khoiTaoSoDoGhe(int ghe[][10]) {
	for (int i = 0;i < 5;i++) {
		for (int j = 0;j < 10;j++) {
			ghe[i][j] = 0;
		}
	}
}
void hienthighe(int ghe[][10]) {
	cout << "sơ đồ ghế : " << endl;
	cout << "cột";
	for (int i = 0;i < 10;i++) {
		cout << setw(4) << i + 1;
	}
	cout << endl;
	for (int i = 0;i < 5;i++) {
		cout << "hàng " << i + 1 << " : ";
		for (int j = 0;j < 10;j++) {
			if (ghe[i][j] == 0) {
				cout << setw(4) << "0";
			}
			else {
				cout << setw(4) << "X";
			}
		}
		cout << endl;
	}
	cout << "0 : ghế trống " << endl;
	cout << "X : ghế đã được đặt " << endl;
}
//kiểm tra ghế trống
bool kiemtraghetrong(int ghe[][10], int hang, int cot) {
	if (ghe[hang - 1][cot - 1] == 0) {
		return true;
	}
		return false;
}
//đếm ghế trống
int demghetrong(int ghe[][10]) {
	int dem = 0;
	for (int i = 0;i < 5;i++) {
		for (int j = 0;j < 10;j++) {
			if (ghe[i][j] == 0) {
				dem++;
			}
		}
	}
	return dem;
}
//kiem tra ma ve
int timvitrimave(Ve* dsve, int sove, string mave) {
	for (int i = 0;i < sove;i++) {
		if (dsve[i].maVe == mave) {
			return i;
		}
	}
	return -1;
}
//tạo mã vé
string taomave(int sothutu) {
	string mave = "ve";
	if (sothutu < 10) {
		mave += "00";
	}
	else if (sothutu < 100) {
		mave += "0";
	}
	mave += to_string(sothutu);
	return mave;
}
void inthongtinve(Ve ve, Phim* dsphim, int sophim) {
	int vitriphim = timvitriphim(dsphim, sophim, ve.maPhim);
	cout << "\n==============THONG TIN VE===============" << endl;
	cout << "Ma ve : " << ve.maVe << endl;
	cout << "Ten khach hang : " << ve.tenKhachHang << endl;
	cout << "Ma phim : " << ve.maPhim << endl;
	if (vitriphim != -1) {
		cout << "Ten phim : " << dsphim[vitriphim].tenPhim << endl;
		cout << "Gia ve : " << dsphim[vitriphim].giaVe << " VND" << endl;
	}
	cout << "hàng ghế : " << ve.hangGhe << endl;
	cout << "cột ghế : " << ve.cotGhe << endl;
	if (ve.daHuy==false) {
		cout << "vé đang có hiệu lực " << endl;
	}
	else {
		cout << "vé đã bị hủy " << endl;
	}
}
void menuchinh() {
	cout << "========== RAP CHIEU PHIM ==========" << endl;
	cout << "1. Dang nhap" << endl;
	cout << "0. Thoat chuong trinh" << endl;
}
//đặt vé
void datve(Phim* dsphim, int sophim, Ve* dsve, int& sove, int ghe[][10], int& sothutu) {
	if (sophim == 0) {
		cout << "chưa có phim trong hệ thống " << endl;
		return;
	}
	if (sove >= 500) {
		cout << "số vé đã đạt giới hạn " << endl;
		return;
	}
	if (demghetrong(ghe) == 0) {
		cout << "không còn ghế " << endl;
		return;
	}
	string maphim;
	cout << "nhập mã phim muốn xem : ";
	getline(cin, maphim);
	int vitriphim = timvitriphim(dsphim, sophim, maphim);
	if (vitriphim == -1) {
		cout << "phim không tồn tại " << endl;
		return;
	}
	cout << "phim đang chọn : " << dsphim[vitriphim].tenPhim << endl;
	cout << "giá vé của phim là : " << fixed << setprecision(0) << dsphim[vitriphim].giaVe << endl;
	hienthighe(ghe);
	string tenkhachhang;
	cout << "nhập tên khách hàng : ";
	getline(cin, tenkhachhang);
	while (tenkhachhang.empty()) {
		cout << "Ten khach hang khong duoc de trong." << endl;
		cout << "\nNhap ten khach hang : ";
		getline(cin, tenkhachhang);
	}
	int hang, cot;
	do {
		cout << "nhập hàng : ";cin >> hang;
		cout << "nhập cột : ";cin >> cot;
		cin.ignore();
		if (!kiemtraghetrong(ghe, hang, cot)) {
			cout << "vị trí đã được đặt " << endl;
		}
	} while (!kiemtraghetrong(ghe, hang, cot));
	string mave = taomave(sothutu);
	dsve[sove].maVe = mave;
	dsve[sove].tenKhachHang = tenkhachhang;
	dsve[sove].maPhim = maphim;
	dsve[sove].hangGhe = hang;
	dsve[sove].cotGhe = cot;
	dsve[sove].daHuy =false;
	ghe[hang - 1][cot - 1] = 1;
	sove++;
	sothutu++;
	cout << "vé đặt thành công " << endl;
	inthongtinve(dsve[sove - 1], dsphim, sophim);
	hienthighe(ghe);
}
// hủy vé
void huyve(Ve* dsve, int& sove, int ghe[][10]) {
	if (sove == 0) {
		cout << "chưa có vé đã đặt " << endl;
		return;
	}
	string mave;
	cout << "Nhập mã vé cần hủy : ";
	getline(cin, mave);
	int vitrive = timvitrimave(dsve, sove, mave);
	if (vitrive == -1) {
		cout << "không tìm thấy vé !!!" << endl;
		return;
	}
	if (dsve[vitrive].daHuy == true) {
		cout << "vé đã được hủy !!!" << endl;
		return;
	}
	dsve[vitrive].daHuy = true;
	int hang = dsve[vitrive].hangGhe;
	int cot = dsve[vitrive].cotGhe;
	ghe[hang - 1][cot - 1] = 0;
	cout << "hủy vé thành công !!!" << endl;
	hienthighe(ghe);
}
//tìm vé
void timvephim(Ve* dsve, int sove,Phim* dsphim, int sophim) {
	if (sove == 0) {
		cout << "chưa có vé đã đặt " << endl;
		return;
	}
	string mave;
	cout << "Nhập mã vé cần tìm : ";
	getline(cin, mave);
	int vitrive = timvitrimave(dsve, sove, mave);
	if (vitrive == -1) {
		cout << "không tìm thấy vé !!!" << endl;
		return;
	}
	inthongtinve(dsve[vitrive], dsphim, sophim);
}
//thống kê doanh thu
void thongkedoanhthu(Phim* dsphim, int sophim, Ve* dsve, int sove,int ghe[][10]) {
	cout << "==== thống kê doanh thu =====" << endl;
	cout << "tổng số phim đang quản lý : " << sophim<<endl;
	int dem1 = 0;
	double tongdoanhthu = 0;
	double doanhthu[20];
	for (int i = 0;i < 20;i++) {
		doanhthu[i] = 0;
	}
	for (int i = 0;i < sove;i++) {
		if (dsve[i].daHuy == false) {
			dem1++;
			int vitriphim = timvitriphim(dsphim, sophim, dsve[i].maPhim);
			if (vitriphim != -1) {
				double giave = dsphim[vitriphim].giaVe;
				doanhthu[vitriphim] += giave;
				tongdoanhthu += giave;
			}
		}
	}
	cout << "tổng số vé đã đặt (chưa bị hủy ) : " << dem1 << endl;
	cout << "tổng số ghế còn trống : " << demghetrong(ghe) << endl;
	cout << "Tong doanh thu la : " << fixed << setprecision(0) << tongdoanhthu << " VND." << endl;
	if (tongdoanhthu == 0) {
		return;
	}
	int vitrimax = 0;
	for (int i = 1; i < sophim; i++) {
		if (doanhthu[i] > doanhthu[vitrimax]) {
			vitrimax = i;
		}
	}

	cout << "phim có doanh thu cao nhất là : " << endl;
	cout << "tên phim : " << dsphim[vitrimax].tenPhim << endl;
	cout << "doanh thu : " <<fixed << setprecision(0) << doanhthu[vitrimax] << endl;
}
int quanlymenu(Phim* dsphim,int& sophim, Ve* dsve, int& sove, int ghe[][10], int& sothutu) {
	int choice;
	do {
		cout << "\n==============QUAN LY RAP PHIM=============" << endl;
		cout << "1.Nhap danh sach phim" << endl;
		cout << "2.Hien thi danh sach phim" << endl;
		cout << "3.Tim kiem phim" << endl;
		cout << "4.Hien thi so do ghe" << endl;
		cout << "5.Dat ve" << endl;
		cout << "6.Huy ve" << endl;
		cout << "7.Tim kiem ve" << endl;
		cout << "8.Thong ke doanh thu" << endl;
		cout << "9.Dang xuat" << endl;
		cout << "0.Thoat chuong trinh" << endl;
		cout << "==============================================" << endl;

		cout << "Nhap lua chon : ";cin >> choice;
		cin.ignore();
		switch (choice) {
		case 1:
			nhapdanhsach(dsphim, sophim);
			break;
		case 2:
			hienthidanhsach(dsphim, sophim);
			break;
		case 3:
			timkiemphim(dsphim, sophim);
			break;
		case 4:
			hienthighe(ghe);
			break;
		case 5:
			datve(dsphim, sophim, dsve, sove, ghe, sothutu);
			break;
		case 6:
			huyve(dsve, sove, ghe);
			break;
		case 7:
			timvephim(dsve, sove, dsphim, sophim);
			break;
		case 8:
			thongkedoanhthu(dsphim, sophim, dsve, sove, ghe);
			break;

		case 9:
			cout << "đăng xuất thành công !!!" << endl;
			return 0;
		case 0:
			return 1;
		}
	} while (true);
	return 0;
}
int main() {
	Taikhoan taikhoan;
	taikhoan.username = "admin";
	taikhoan.password = "123456";
	Phim dsPhim[20];// tối đa 20 bộ phim
	Ve dsVe[500]; // tối đa 500 vé
	int ghe[5][10];// 5 hàng 10 cột

	// Biến lưu số lượng phần tử
	int soPhim = 0;
	int soVe = 0;

	int soThuTuVe = 1;

	// khởi tạo sơ đồ ghế
	khoiTaoSoDoGhe(ghe);


	int choice;
	do {
		menuchinh();
		cout << "nhập lựa chọn : ";
		cin >> choice;
		cin.ignore();
		switch (choice) {
		case 1: {

			bool dadangnhap = dangnhap(taikhoan);
			if (dadangnhap) {
				cout << "bạn đã đăng nhập thành công !!!" << endl;
				int ketqua = quanlymenu(dsPhim,soPhim,dsVe,soVe,ghe,soThuTuVe);
				if (ketqua == 1) {
					return 0;
				}
			}
			break;
		}
		case 0:
			return 0;
		default:
			cout << "vui lòng nhập lại !!!" << endl;
			break;
		}
	} while (choice != 0);
	
	return 0;
}