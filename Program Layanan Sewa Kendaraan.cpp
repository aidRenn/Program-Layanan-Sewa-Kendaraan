 #include <iostream>
#include <string> //mengontrol string
#include <cstdlib> //membuat angka random
#include <conio.h>
#include <sstream> //konversi ke string
#include <ctime>
#include <iomanip> //manipulator field output
using namespace std;

const int max_pengguna = 5;
const int max_sewaan = 10;

char ch;

class Kendaraan {
	public:
		string brand;
		string model;
		string jenis;
		int tahun;
		int harga;
};

struct Pengguna {
    string username, password, fullName, gender, address;
    int age;
};

struct riwayat {
    string brandKendaraan, jenisKendaraan, modelKendaraan, usernamePengguna;
    int totalHarga, kodeNomor, tahunKendaraan;
    
    string l_sewa;
    
    time_t startTime; 
    time_t endTime;   
};

int perhitunganWaktu() {
    int hariSewa;
    system("cls");
    cout << "===========================================================\n";
    cout << " > Berapa hari Anda ingin menyewa? ";
    cin >> hariSewa;
    cout << "-----------------------------------------------------------\n";
    cout << " > Durasi penyewaan : " << hariSewa << " hari.\n";
    cout << "===========================================================\n";
    
    return hariSewa;
}

double perhitunganHarga(double dailyPrice, int hariSewa) {
    // Fungsi untuk menghitung total harga sewa
    return dailyPrice * hariSewa;
}

int pembuatKodeRandom(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int gantiDurasiPenyewaan() {
    int durasiBaru;
    system("cls");
    cout << "===========================================================\n";
    cout << "Masukkan durasi penyewaan baru: ";
    cin >> durasiBaru;
    cout << "===========================================================\n";
    return durasiBaru;
}

void sewaKendaraan (Kendaraan kendaraan, const Pengguna pengguna[], riwayat riwayatSewa[], int& jmlSewa, int currentUserIndex) {
	time_t start = time(NULL); // untuk mendapatkan waktu mulai
	
    int randomKode = pembuatKodeRandom(1000000, 9999999);
	
    int hariSewa = perhitunganWaktu();
    int totalHarga = perhitunganHarga(kendaraan.harga, hariSewa);
    	
	double diskon = 0.0;
	int pilihan;
	
	if (hariSewa >= 14) {
    	diskon = 0.25;
    	cout << "===========================================================\n";
    	cout << "||     <!>  Selamat Anda mendapatkan diskon 25%!  <!>    ||" << endl;
    	cout << "===========================================================\n";

    	cout << "       ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    	cout << "       \\\\    <!> Tekan Enter untuk lanjut. <!>    //" << endl;
   		cout << "        ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    	ch = getch(); 
    		
	} else if (hariSewa >= 7) {
    	diskon = 0.1;
    	cout << "===========================================================\n";
    	cout << "||     <!>  Selamat Anda mendapatkan diskon 10%!  <!>    ||" << endl;
    	cout << "===========================================================\n";
    	
    	cout << "       ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    	cout << "       \\\\    <!> Tekan Enter untuk lanjut. <!>    //" << endl;
    	cout << "        ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    	ch = getch(); 
	} else {
		cout << "===========================================================\n";
    	cout << "||<<<<<<<<<<<<<<<<<<<<<<<<<<<!>>>>>>>>>>>>>>>>>>>>>>>>>>>||\n";
    	cout << "||           Dapatkan 10% diskon dengan penyewaan        ||\n";
		cout << "||                    lebih dari 7 hari                  ||\n";
   		cout << "||             dan 25% diskon untuk penyewaan            ||\n";
		cout << "||                   lebih dari 14 hari!                 ||\n";
    	cout << "||<<<<<<<<<<<<<<<<<<<<<<<<<<<!>>>>>>>>>>>>>>>>>>>>>>>>>>>||\n";
   		cout << "||      Apakah Anda ingin mengganti durasi penyewaan?    ||\n";
       	cout << "==============------------------------------===============\n";
    	cout << "              \\\\  [1] Iya      [2] Tidak  //" << endl;
    	cout << "               ============================\n";
        cin >> pilihan;

        if (pilihan == 1) {
            hariSewa = gantiDurasiPenyewaan();
            totalHarga = perhitunganHarga(kendaraan.harga, hariSewa);
            if (hariSewa >= 14) {
    			diskon = 0.25;
    			cout << "===========================================================\n";
    			cout << "||     <!>  Selamat Anda mendapatkan diskon 25%!  <!>    ||" << endl;
    			cout << "===========================================================\n";

			} else if (hariSewa >= 7) {
    			diskon = 0.1;
    			cout << "===========================================================\n";
    			cout << "||     <!>  Selamat Anda mendapatkan diskon 10%!  <!>    ||" << endl;
    			cout << "===========================================================\n";
 
			}
			
    		cout << "       ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    		cout << "       \\\\    <!> Tekan Enter untuk lanjut. <!>    //" << endl;
    		cout << "        ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    		ch = getch(); 
        }
    }
	
	double jmlDiskon = totalHarga * diskon;
	totalHarga -= jmlDiskon;

    riwayat rental;
    rental.usernamePengguna = pengguna[currentUserIndex].username;
    rental.brandKendaraan = kendaraan.brand;
    rental.modelKendaraan = kendaraan.model;
    rental.jenisKendaraan = kendaraan.jenis;
    rental.tahunKendaraan = kendaraan.tahun;
    rental.totalHarga = totalHarga;
    rental.startTime = start;
    rental.endTime = start + hariSewa * 24 * 60 * 60;
    rental.kodeNomor = randomKode;

    stringstream ss;
    ss << hariSewa;
    rental.l_sewa = ss.str() + " hari";

    riwayatSewa[jmlSewa] = rental;
    jmlSewa++;
	
	system("cls");
    cout << "===========================================================\n";
    cout << "||            <!>   Penyewaan berhasil!   <!>            ||\n";
    cout << "===========================================================\n\n";
    cout << "===========================================================\n";
    cout << "||                    Detail Penyewaan                   ||\n";
    cout << "||-------------------------------------------------------||\n";
    cout << "   ~ Kode Penyewaan   | > " << rental.kodeNomor << endl;
    cout << "   ~ Brand            | > " << kendaraan.brand << endl;
    cout << "   ~ Model            | > " << kendaraan.model << endl;
    cout << "   ~ Tahun            | > " << kendaraan.tahun << endl;
    cout << "   ~ Jenis Kendaraan  | > " << kendaraan.jenis << endl;
    cout << "   ~ Total Harga      | > Rp. " << totalHarga << endl;
    cout << "   ~ Durasi           | > " << hariSewa << " hari\n";
    cout << "   ~ Waktu Mulai      | > " << ctime(&rental.startTime);
    cout << "   ~ Waktu Selesai    | > " << ctime(&rental.endTime);
    cout << "||-------------------------------------------------------||\n";
    cout << "||           Apakah anda ingin menyewa lagi?             ||\n";
    cout << "==============------------------------------===============\n";
    cout << "              \\\\  [1] Iya      [2] Tidak  //" << endl;
    cout << "               ============================\n";
}

void menuRiwayat(const riwayat riwayatSewa[], int jmlSewaan, const Pengguna pengguna[], int currentUserIndex) {
    system("cls");
    if (jmlSewaan == 0) {
        cout << "===========================================================\n";
        cout << "||                  < Riwayat Penyewaan >                ||\n";
        cout << "||-------------------------------------------------------||\n";
        cout << "||          <!>  Belum ada riwayat Penyewaan  <!>        ||\n";
        cout << "===========================================================\n";
    } else {
        cout << "===========================================================\n";
        cout << "||                  < Riwayat Penyewaan >                ||\n";
        cout << "||-------------------------------------------------------||\n";
        for (int i = 0; i < jmlSewaan; ++i) {
            // Hanya menampilkan riwayat penyewaan yang terkait dengan pengguna saat ini
            if (riwayatSewa[i].usernamePengguna == pengguna[currentUserIndex].username) {
            	
					cout << "   ~ Kode             | > " << riwayatSewa[i].kodeNomor << endl;
		            cout << "   ~ Brand            | > " << riwayatSewa[i].brandKendaraan << endl;
					cout << "   ~ Model            | > " << riwayatSewa[i].modelKendaraan << endl;
					cout << "   ~ Tahun            | > " << riwayatSewa[i].tahunKendaraan << endl;
					cout << "   ~ Jenis            | > " << riwayatSewa[i].jenisKendaraan << endl;
		            cout << "   ~ Harga            | > Rp. " << riwayatSewa[i].totalHarga << endl;
					cout << "   ~ Durasi           | > " << riwayatSewa[i].l_sewa << endl;
		            cout << "   ~ Waktu Mulai      | > " << ctime(&riwayatSewa[i].startTime);
		            cout << "   ~ Waktu Selesai    | > " << ctime(&riwayatSewa[i].endTime) << endl;
		             cout << "===========================================================\n";            
					 }
        }
    }
}

bool PengecekUsername(const Pengguna pengguna[], int jmlPengguna, const string& newUsername) {
    for (int i = 0; i < jmlPengguna; ++i) {
        if (pengguna[i].username == newUsername) {
            return true;  // Username telah digunakan
        }
    }
    return false;  // Username belum digunakan
}

void registerUser(Pengguna pengguna[], int& jmlPengguna, const string& newUsername, const string& newPassword, const string& newFullName, int newAge, const string& newGender, const string& newAddress) {
    if (jmlPengguna < max_pengguna) {
        if (newAge < 17) {
        	cout << "===========================================================\n";
        	cout << "||             <!>   Registrasi gagal.   <!>             ||\n";
            cout << "||         Maaf, Registrasi hanya diizinkan untuk        ||\n";
            cout << "||                 usia 17 tahun ke atas.                ||\n";
            cout << "===========================================================\n";
        } else if (PengecekUsername(pengguna, jmlPengguna, newUsername)) {
        	cout << "===========================================================\n";
        	cout << "||             <!>   Registrasi gagal.   <!>             ||\n";
            cout << "||                  Maaf, nama pengguna                  ||\n";
            cout << "||           yang Anda masukkan sudah digunakan.         ||\n";
            cout << "||               Pilih nama pengguna lain.               ||\n";
            cout << "===========================================================\n";
        } else {
            pengguna[jmlPengguna].username = newUsername;
            pengguna[jmlPengguna].password = newPassword;
            pengguna[jmlPengguna].fullName = newFullName;
            pengguna[jmlPengguna].age = newAge;
            pengguna[jmlPengguna].gender = newGender;
            pengguna[jmlPengguna].address = newAddress;
            jmlPengguna++;
            cout << "\n===========================================================\n";
            cout << "||           <!>   Registrasi berhasil!   <!>            ||\n";
            cout << "===========================================================\n";
            
        }
    } else {
    	cout << "===========================================================\n";
    	cout << "||             <!>   Registrasi gagal.   <!>             ||\n";
    	cout << "||        Batas maksimal pengguna telah tercapai.        ||\n";
        cout << "||     Tidak dapat mendaftar lebih banyak pengguna.      ||\n";
        cout << "===========================================================\n";
    }
}

bool authenticateUser(const Pengguna pengguna[], int jmlPengguna, const string& inputUsername, const string& inputPassword, int& currentUserIndex) {
    for (int i = 0; i < jmlPengguna; ++i) {
        if (pengguna[i].username == inputUsername && pengguna[i].password == inputPassword) {
        	currentUserIndex = i;
            return true; //Kombinasi username dan password ditemukan
        }
    }
    return false; //Kombinasi username dan password tidak ditemukan
}

void displayProfilPengguna(const Pengguna& user) {
	system("cls");
	cout << "===========================================================\n";
    cout << "||                      < Profil >                       ||\n";
    cout << "||-------------------------------------------------------||\n";
    cout << "|| Nama Pengguna      | > " << setw(24) << left << user.username << "       ||\n";
    cout << "|| Nama Lengkap       | > " << setw(24) << left << user.fullName << "       ||\n";
    cout << "|| Alamat             | > " << setw(24) << left << user.address << "       ||\n";
    cout << "|| Usia               | > " << setw(3) << left << user.age << "Tahun                       ||\n";
    cout << "|| Gender             | > " << setw(24) << left << user.gender << "       ||\n";
    cout << "===========================================================\n";
}

int main() {
    Pengguna pengguna[max_pengguna];
    riwayat riwayatSewa[max_sewaan];
    
    int jmlSewaan = 0;
    int pilihan;
    int jmlPengguna = 0;
    int currentUserIndex = -1;
    
    do {
	Welcome:

    system("cls");
    cout << "===========================================================\n";
    cout << "||      Selamat datang di Layanan Sewa Kendaraan         ||\n";
    cout << "||-------------------------------------------------------||\n";
    cout << "||     [1] Register           |       [2] Login          ||\n";
    cout << "||-------------------------------------------------------||\n";
    cout << "||                                    [3] Keluar         ||";
    cout << "\n===========================================================\n";
    pilihan = getch();
    
    switch (pilihan) {
    	case '1': {
			
    	    string newUsername, newPassword, newFullName, newGender, newAddress;
			int newAge;
			
			system("cls");
			cout << "===========================================================\n";
			cout << "||                   < Registrasi >                      ||\n";
			cout << "-----------------------------------------------------------\n";

            cout << "> Masukkan nama pengguna baru  | > ";
            cin >> newUsername;
                        
            cout << "-----------------------------------------------------------\n";
            cout << "> Masukkan kata sandi baru     | > ";
            cin >> newPassword;
                        
            cout << "-----------------------------------------------------------\n";
            cout << "> Masukkan nama lengkap        | > ";
            cin.ignore();
            getline(cin, newFullName);
            
            cout << "-----------------------------------------------------------\n";
            cout << "> Masukkan Alamat              | > ";
            cin >> newAddress;
            
            
            
            cout << "-----------------------------------------------------------\n";
            cout << "> Masukkan usia                | > ";
            cin >> newAge;
            
            int kelamin;
            cout << "-----------------------------------------------------------\n";
            cout << "> Pilih Gender Anda            | [1] Laki-Laki\n";
            cout << "                               | [2] Perempuan\n";
            cout << "-----------------------------------------------------------\n";

            kelamin = getch();
            switch (kelamin) {
            	case '1':
            		newGender = "Laki-Laki";
            		cout << "  Gender                       | > Laki-Laki\n";
            		cout << "===========================================================\n";

            		break;
            	case '2':
            		newGender = "Perempuan";
            		cout << "  Gender                       | > Perempuan\n";
            		cout << "===========================================================\n";
            		break;
            	case '3':
            		goto Welcome;
            		break;
            	default:
            		newGender = "Tidak diketahui";
            		cout << "  Gender                       | > Tidak diketahui\n";
            		cout << "===========================================================\n";
			}

            registerUser(pengguna, jmlPengguna, newUsername, newPassword, newFullName, newAge, newGender, newAddress);
            
    		cout << "     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    		cout << "     \\\\  <!> Tekan tombol apapun untuk lanjut. <!>  //" << endl;
    		cout << "      ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
			ch = getch(); 
			            
            break;
        } // akhir case 1

        case '2': {
        	
        	system("cls");
        	string inputUsername, inputPassword;
        	cout << "===========================================================\n";
			cout << "||                        < Login >                       ||\n";
			cout << "-----------------------------------------------------------\n";
            cout << "> Masukkan nama pengguna     | > ";
            cin >> inputUsername;
            
            cout << "-----------------------------------------------------------\n";
            cout << "> Masukkan kata sandi        | > ";
            cin >> inputPassword;
            cout << "===========================================================\n" << endl;;
                        
            if (authenticateUser(pengguna, jmlPengguna, inputUsername, inputPassword, currentUserIndex)) {
            	cout << "===========================================================\n";
            	cout << "||            <!>    Login berhasil!    <!>              ||\n";
                cout << "||                   Selamat datang.                     ||\n";
                cout << "===========================================================\n";
                
                cout << "     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    			cout << "     \\\\  <!> Tekan tombol apapun untuk lanjut. <!>  //" << endl;
    			cout << "      ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
				ch = getch(); 
				                
            int pilihMenu;
            
            HomeMenu:
            system("cls");
			cout << "===========================================================\n";
   			cout << "||      Selamat datang di Layanan Sewa Kendaraan         ||\n";
    		cout << "||-------------------------------------------------------||\n";
    		cout << "||     [1] Sewa               |       [2] Profil         ||\n";
    		cout << "||     [3] Riwayat            |       [4] Logout         ||\n";
    		cout << "||-------------------------------------------------------||\n";
    		cout << "||                                    [5] Keluar         ||";
    		cout << "\n===========================================================\n";
    		pilihMenu = getch();
    		
    		switch (pilihMenu) {
    			
    			case '1':
    				
    				MenuKendaraan:
    					
    				int pilihJenis;
    				system("cls");
    	    		cout << "===========================================================\n";
                	cout << "||     Pilih jenis kendaraan yang ingin Anda sewa        ||\n";
                	cout << "||-------------------------------------------------------||\n";
                	cout << "||     [1] Mobil             |       [2] Motor           ||\n";
                	cout << "||-------------------------------------------------------||\n";
                	cout << "||                                   [3] Kembali         ||";
                	cout << "\n===========================================================\n";
                	pilihJenis = getch ();
                	
                	switch (pilihJenis) {
                		case '1': 
                		
                			int pilihKendaraan;
                			MenuMobil:
                			system("cls");
                			cout << "============================================================================\n";
                			cout << "||       Brand      |     Model        |           Spesifikasi            ||\n";
                			cout << "||------------------------------------------------------------------------||\n";
                			cout << "||  [1] Toyota      |  Rush            |  Harga/hari       : Rp. 600.000  ||\n";
                			cout << "||                  |                  |  CC               : 1500 cc      ||\n";
                			cout << "||                  |                  |  Tahun            : 2019         ||\n";
                			cout << "||                  |                  |  Kapasitas Bensin : 45 liter     ||\n";
                			cout << "||                  |                  |  Kapasitas Kursi  : 7 Kursi      ||\n";
                			cout << "||------------------------------------------------------------------------||\n";
                			cout << "||  [2] Mitsubishi  |  Xpander         |  Harga/hari       : Rp. 750.000  ||\n";
                			cout << "||                  |                  |  CC               : 1500 cc      ||\n";
                			cout << "||                  |                  |  Tahun            : 2023         ||\n";
                			cout << "||                  |                  |  Kapasitas Bensin : 45 liter     ||\n";
                			cout << "||                  |                  |  Kapasitas Kursi  : 7 Kursi      ||\n";
                			cout << "||------------------------------------------------------------------------||\n";
                			cout << "||  [3] Honda       |  Hrv             |  Harga/hari       : Rp. 750.000  ||\n";
                			cout << "||                  |                  |  CC               : 1500 cc      ||\n";
                			cout << "||                  |                  |  Tahun            : 2015         ||\n";
                			cout << "||                  |                  |  Kapasitas Bensin : 45 liter     ||\n";
                			cout << "||                  |                  |  Kapasitas Kursi  : 5 Kursi      ||\n";
                			cout << "||------------------------------------------------------------------------||\n";
                			cout << "||  [4] Honda       |  Civic RS Turbo  |  Harga/hari       : Rp. 950.000  ||\n";
                			cout << "||                  |                  |  CC               : 1500 Turbo   ||\n";
                			cout << "||                  |                  |  Tahun            : 2023         ||\n";
                			cout << "||                  |                  |  Kapasitas Bensin : 65 liter     ||\n";
                			cout << "||                  |                  |  Kapasitas Kursi  : 5 Kursi      ||\n";
                			cout << "||------------------------------------------------------------------------||\n";
                			cout << "||                                                 [5] Kembali            ||\n";
                			cout << "============================================================================\n";
                			cout << "                            > Anda memilih no : ";
                			cin >> pilihKendaraan;
                			
                			cout << "              ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    						cout << "              \\\\      Tekan tombol apapun untuk lanjut.      //" << endl;
    						cout << "               ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    						ch = getch();             			
                			
                			if (pilihKendaraan >= 1 && pilihKendaraan <= 5) {
                                    Kendaraan kendaraanPilihan;
                                    if (pilihKendaraan == 1) {
                                        kendaraanPilihan.brand = "Toyota";
                                        kendaraanPilihan.model = "Rush";
                                        kendaraanPilihan.jenis = "Mobil";
                                        kendaraanPilihan.tahun = 2019;
                                        kendaraanPilihan.harga = 600000;
                                    } else if (pilihKendaraan == 2) {
                                        kendaraanPilihan.brand = "Mitsubishi";
                                        kendaraanPilihan.model = "Xpander";
                                        kendaraanPilihan.jenis = "Mobil";
                                        kendaraanPilihan.tahun = 2023;
                                        kendaraanPilihan.harga = 750000;
                                    } else if (pilihKendaraan == 3) {
                                        kendaraanPilihan.brand = "Honda";
                                        kendaraanPilihan.model = "Hrv";
                                        kendaraanPilihan.jenis = "Mobil";
                                        kendaraanPilihan.tahun = 2015;
                                        kendaraanPilihan.harga = 750000;
                                    } else if (pilihKendaraan == 4) {
                                    	kendaraanPilihan.brand = "Honda";
                                        kendaraanPilihan.model = "Hrv";
                                        kendaraanPilihan.jenis = "Mobil";
                                        kendaraanPilihan.tahun = 2015;
                                        kendaraanPilihan.harga = 750000;
									} else if (pilihKendaraan == 5) {
										goto MenuKendaraan;
									} 
                                        
                                        sewaKendaraan(kendaraanPilihan, pengguna, riwayatSewa, jmlSewaan, currentUserIndex);

                                    } else {
                                    	system("cls");
                                    	cout << "\n===========================================================\n";
            							cout << "||     <!>  Pilihan yang Anda tekan tidak valid.  <!>    ||\n";
            							cout << "===========================================================\n";
                                        goto MenuMobil;
                                    }
                                    
                                    char yt;
									cin >> yt;
									
									if (yt != '1') {
										goto HomeMenu;
									} else if (yt == '1'){
										goto MenuKendaraan;
									} else {
										cout << "\n===========================================================\n";
            							cout << "||   <!>  Pilihan yang Anda masukkan tidak valid.  <!>   ||\n";
            							cout << "===========================================================\n";
									}
                			break;
                			
                		case '2':
                			
                			MenuMotor:
                			system("cls");
                			cout << "============================================================================\n";
                			cout << "||       Brand      |      Model       |           Spesifikasi            ||\n";
                			cout << "||------------------------------------------------------------------------||\n";
                			cout << "||  [1] Honda       |  CBR 250 RR      |  Harga/hari       : Rp. 400.000  ||\n";
                			cout << "||                  |                  |  CC               : 250 cc       ||\n";
                			cout << "||                  |                  |  Tahun            : 2023         ||\n";
                			cout << "||                  |                  |  Kapasitas Bensin : 14.5 liter   ||\n";
                			cout << "||                  |                  |  Jumlah Silinder  : 2            ||\n";
                			cout << "||------------------------------------------------------------------------||\n";
                			cout << "||  [2] Kawasaki    |  ER6F            |  Harga/hari       : Rp. 650.000  ||\n";
                			cout << "||                  |                  |  CC               : 650 cc       ||\n";
                			cout << "||                  |                  |  Tahun            : 2012         ||\n";
                			cout << "||                  |                  |  Kapasitas Bensin : 16 liter     ||\n";
                			cout << "||                  |                  |  Jumlah Silinder  : 2            ||\n";
                			cout << "||------------------------------------------------------------------------||\n";
                			cout << "||  [3] Kawasaki    |  Ninja ZX 25R    |  Harga/hari       : Rp. 850.000  ||\n";
                			cout << "||                  |                  |  CC               : 250 cc       ||\n";
                			cout << "||                  |                  |  Tahun            : 2022         ||\n";
                			cout << "||                  |                  |  Kapasitas Bensin : 15 liter     ||\n";
                			cout << "||                  |                  |  Jumlah Silinder  : 4            ||\n";
                			cout << "||------------------------------------------------------------------------||\n";
                			cout << "||  [4] Kawasaki    |  Ninja ZX 6R     |  Harga/hari       : Rp. 950.000  ||\n";
                			cout << "||                  |                  |  CC               : 650 cc       ||\n";
                			cout << "||                  |                  |  Tahun            : 2023         ||\n";
                			cout << "||                  |                  |  Kapasitas Bensin : 17 liter     ||\n";
                			cout << "||                  |                  |  Jumlah Silinder  : 4            ||\n";
                			cout << "||------------------------------------------------------------------------||\n";
                			cout << "||                                                 [5] Kembali            ||\n";
                			cout << "============================================================================\n";
                			cout << "                            > Anda memilih no : ";
                			cin >> pilihKendaraan;
                			
                			cout << "              ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    						cout << "              \\\\      Tekan tombol apapun untuk lanjut.      //" << endl;
    						cout << "               ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    						ch = getch();
                			
                			if (pilihKendaraan >= 1 && pilihKendaraan <= 5) {
                                    Kendaraan kendaraanPilihan;
                                    if (pilihKendaraan == 1) {
                                        kendaraanPilihan.brand = "Honda";
                                        kendaraanPilihan.model = "CBR 250 RR";
                                        kendaraanPilihan.jenis = "Motor";
                                        kendaraanPilihan.tahun = 2023;
                                        kendaraanPilihan.harga = 400000.0;
                                    } else if (pilihKendaraan == 2) {
                                        kendaraanPilihan.brand = "Kawasaki";
                                        kendaraanPilihan.model = "ER6F";
                                        kendaraanPilihan.jenis = "Motor";
                                        kendaraanPilihan.tahun = 2012;
                                        kendaraanPilihan.harga = 650000.0;
                                    } else if (pilihKendaraan == 3) {
                                        kendaraanPilihan.brand = "Kawasaki";
                                        kendaraanPilihan.model = "ZX 25R";
                                        kendaraanPilihan.jenis = "Motor";
                                        kendaraanPilihan.tahun = 2022;
                                        kendaraanPilihan.harga = 850000.0;
                                    } else if (pilihKendaraan == 4) {
                                    	kendaraanPilihan.brand = "Kawasaki";
                                    	kendaraanPilihan.model = "Ninja ZX 6R";
                                    	kendaraanPilihan.jenis = "Motor";
                                    	kendaraanPilihan.tahun = 2023;
                                    	kendaraanPilihan.harga = 950000.0;
									} else if (pilihKendaraan == 5) {
										goto MenuKendaraan;
									} 
                                        
									sewaKendaraan(kendaraanPilihan, pengguna, riwayatSewa, jmlSewaan, currentUserIndex);
                                    } else {
                                    	system("cls");
                                    	cout << "\n===========================================================\n";
            							cout << "||     <!>  Pilihan yang Anda tekan tidak valid.  <!>    ||\n";
            							cout << "===========================================================\n";
                                        goto MenuMotor;
                                    }
                                    
									cin >> yt;
									
									if (yt != '1') {
										goto HomeMenu;
									} else if (yt == '1'){
										goto MenuKendaraan;
									} else {
										cout << "\n===========================================================\n";
            							cout << "||   <!>  Pilihan yang Anda masukkan tidak valid.  <!>   ||\n";
            							cout << "===========================================================\n";
									}
                			break;
                		
                		case '3':
                			goto HomeMenu;
                			break;

                		default:
            				goto MenuKendaraan;
                			break;
					}
					break;
                case '2':
				if (currentUserIndex != -1) 
                    displayProfilPengguna(pengguna[currentUserIndex]);
                    
    				cout << "     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    				cout << "     \\\\      Tekan tombol apapun untuk kembali.      //" << endl;
    				cout << "      ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
					ch = getch(); 
					    				
                    goto HomeMenu;
                    
                	break;
                
                case '3':
                	menuRiwayat(riwayatSewa, jmlSewaan, pengguna, currentUserIndex);

                	
    				cout << "     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    				cout << "     \\\\      Tekan tombol apapun untuk kembali.      //" << endl;
    				cout << "      ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    				ch = getch();
    				
                	goto HomeMenu;
                	break;
                
                case '4':
                	currentUserIndex = -1;
                	system("cls");
                    cout << "\n===========================================================\n";
            		cout << "||   <!>  Anda telah keluar dari profil pengguna.  <!>   ||\n";
            		cout << "===========================================================\n";
                	break;
                case '5':
                	cout << "\n===========================================================\n";
            		cout << "||              <!>   Program berakhir.   <!>             ||\n";
            		cout << "===========================================================\n";
            		exit(0);
                	break;
                default:
                	goto HomeMenu;
                	break;
			} //pilihMenu switch
    	    } else { 
    	    	cout << "===========================================================\n";
    	    	cout << "||             <!>    Login gagal.    <!>                ||\n";
				cout << "||  Kombinasi nama pengguna dan kata sandi tidak cocok.  ||\n";
				cout << "===========================================================\n";
			} //if authenticate
    	    
    		cout << "     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    		cout << "     \\\\      Tekan tombol apapun untuk lanjut.      //" << endl;
    		cout << "      ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
			ch = getch(); 
			    	    
        	break;
	    } // akhir case 2
	    case '3': {
	    	cout << "\n===========================================================\n";
            cout << "||              <!>   Program berakhir.   <!>             ||\n";
            cout << "===========================================================\n";
            exit(0);
			break;
		} // akhir case 3
		default: {

			break;
		} // akhir default
			
    } // akhir swtich pertama
} while (pilihan != 3);
return 0;
}
