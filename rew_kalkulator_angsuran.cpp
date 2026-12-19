#include <iostream>
#include <format>

void bunga_flat(const double jumlah_pinjaman, const double persentase_bunga_bulanan,
                const int tenor_bulan) {
  double pokok_angsuran_bulanan = jumlah_pinjaman / tenor_bulan;
  double jumlah_bunga_bulanan = jumlah_pinjaman * persentase_bunga_bulanan;
  double total_pembayaran_bulanan = pokok_angsuran_bulanan + jumlah_bunga_bulanan;

  std::cout << std::format("{:^14} | {:^14} | {:^19} | {:>14}\n",
                           "Pokok Bulanan", "Bunga Bulanan",
                           "Pembayaran Bulanan", "Total Pembayaran");
  std::cout << std::format("{:=<72}\n", "");
  std::cout << std::format("{:^14.2f} | {:^14.2f} | {:^19.2f} | {:>14.2f}\n",
                           pokok_angsuran_bulanan, jumlah_bunga_bulanan,
                           total_pembayaran_bulanan, (total_pembayaran_bulanan * tenor_bulan));
}

void bunga_efektif(const double jumlah_pinjaman, const double persentase_bunga_bulanan,
                   const int tenor_bulan) {
  double pokok_angsuran_bulanan = jumlah_pinjaman / tenor_bulan;
  double total_pembayaran= 0.0;
  std::cout << std::format("{:^14} | {:^14} | {:^14} | {:>19}\n",
                           "Bulan", "Pokok Bulanan",
                           "Bunga Bulanan", "Pembayaran Bulanan");
  std::cout << std::format("{:=<72}\n", "");

  for (int i = 0; i < tenor_bulan; i++) {
    double sisa_jumlah_pinjaman = jumlah_pinjaman - (pokok_angsuran_bulanan * i);
    double jumlah_bunga_bulanan = sisa_jumlah_pinjaman * persentase_bunga_bulanan;
    double total_pembayaran_bulanan = pokok_angsuran_bulanan + jumlah_bunga_bulanan;
    
    std::cout << std::format("{:^14} | {:^14.2f} | {:^14.2f} | {:>19.2f}\n", i+1,
                             pokok_angsuran_bulanan, jumlah_bunga_bulanan,
                             total_pembayaran_bulanan);
    total_pembayaran += total_pembayaran_bulanan;
  }
  std::cout << std::format("{:=<72}\n", "");
  std::cout << std::format("{:>55} {:>14.2f}", "Total Pembayaran: ", total_pembayaran);
}

double konversi_bunga_tahunan_ke_bulanan(double persentase_bunga_tahunan) {
  return (persentase_bunga_tahunan / 12) / 100.0;
}

int menu() {
  int mode_dipilih;

  std::cout << std::format("{:=<20}\n", "");
  std::cout << std::format("{:^20}\n","KALKULATOR ANGSURAN");
  std::cout << std::format("{:=<20}\n", "");

  std::cout << "Program sederhana untuk menghitung angsuran.\n"
            << "Memiliki 2 mode penghitungan angsuran.\n"
            << "Pilih mode dibawah dengan menginputkan nomor.\n"
            << "1. Bunga flat.\n"
            << "2. Bunga efektif.\n"
            << "Mode: ";
  std::cin >> mode_dipilih;
  if (!std::cin || mode_dipilih < 1 || mode_dipilih > 2) {
    std::cerr << "Error (Mode): Mode tidak valid.";
    return 1;
  }
  
  double jumlah_pinjaman, persentase_bunga_tahunan;
  int tenor_bulan;
  std::cout << "Inputkan jumlah pinjaman Anda: ";
  if (!(std::cin >> jumlah_pinjaman) || jumlah_pinjaman <= 0) {
    std::cerr << "Error (Input): Jumlah pinjaman harus berupa angka dan harus lebih dari 0.";
    return 1;
  }
  std::cout << "Inputkan persentase bunga per tahun: ";
  if (!(std::cin >> persentase_bunga_tahunan) || persentase_bunga_tahunan < 0) {
    std::cerr << "Error (Input): Bunga harus berupa angka dan tidak boleh negatif.";
    return 1;
  }
  std::cout << "Inputkan jangka waktu pinjaman (tenor) Anda (bulan): ";
  if (!(std::cin >> tenor_bulan) || tenor_bulan <= 0) {
    std::cerr << "Error (Input): Tenor harus berupa angka dan harus lebih dari 0.";
    return 1;
  }

  if (mode_dipilih == 1) {
    bunga_flat(jumlah_pinjaman, konversi_bunga_tahunan_ke_bulanan(persentase_bunga_tahunan), tenor_bulan);
  } else if (mode_dipilih == 2) {
    bunga_efektif(jumlah_pinjaman, konversi_bunga_tahunan_ke_bulanan(persentase_bunga_tahunan), tenor_bulan);
  } 

  return 0;
}

int main() {
  return menu();
}
