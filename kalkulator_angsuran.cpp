#include <format>
#include <iostream>
#include <numeric>
#include <tuple>
#include <vector>

std::tuple<double, double, double>
hitungBungaFlat(const double pokokPinjaman, const double bungaPersenPerBulan,
                const int tenorBulan) {
  double angsuranPokokPerBulan = pokokPinjaman / tenorBulan;
  double bungaPerBulan = pokokPinjaman * bungaPersenPerBulan;
  double totalAngsuranPerBulan = angsuranPokokPerBulan + bungaPerBulan;

  return {angsuranPokokPerBulan, bungaPerBulan, totalAngsuranPerBulan};
}

std::tuple<double, std::vector<double>, std::vector<double>>
hitungBungaEfektif(const double pokokPinjaman, const double bungaPersenPerBulan,
                   const int tenorBulan) {
  double angsuranPokokPerBulan = pokokPinjaman / tenorBulan;
  std::vector<double> semuaBungaPerBulan;
  std::vector<double> semuaTotalAngsuranPerBulan;

  for (int i = 0; i < tenorBulan; i++) {
    double sisaPokokPinjaman = pokokPinjaman - (i * angsuranPokokPerBulan);
    double bungaPerBulan = sisaPokokPinjaman * bungaPersenPerBulan;
    double totalAngsuranPerBulan = angsuranPokokPerBulan + bungaPerBulan;

    semuaBungaPerBulan.push_back(bungaPerBulan);
    semuaTotalAngsuranPerBulan.push_back(totalAngsuranPerBulan);
  }
  return {angsuranPokokPerBulan, semuaBungaPerBulan,
          semuaTotalAngsuranPerBulan};
}

double bungaPerTahunKePerBulan(double bungaPersenPerTahun) {
  return (bungaPersenPerTahun / 12) / 100.0;
}

void cetakBungaFlat(double pokokPinjaman, double bungaPersenPerTahun,
                    int tenorBulan) {
  auto [angsuranPokokPerBulan, bungaPerBulan, totalAngsuranPerBulan] =
      hitungBungaFlat(pokokPinjaman,
                      bungaPerTahunKePerBulan(bungaPersenPerTahun), tenorBulan);
  std::cout << std::format("{:^16} {:^16} {:^16} {:>12}\n", "Pokok Per Bulan",
                           "Bunga Per Bulan", "Total Per Bulan", "TOTAL");
  std::cout << std::format("{:=<60}\n", "");
  std::cout << std::format("{:^16.2f} {:^16.2f} {:^16.2f} {:>12.2f}\n",
                           angsuranPokokPerBulan, bungaPerBulan,
                           totalAngsuranPerBulan,
                           (totalAngsuranPerBulan * tenorBulan));
}

void cetakBungaEfektif(double pokokPinjaman, double bungaPersenPerTahun,
                       int tenorBulan) {
  auto [angsuranPokokPerBulan, semuaBungaPerBulan, semuaTotalAngsuranPerBulan] =
      hitungBungaEfektif(pokokPinjaman,
                         bungaPerTahunKePerBulan(bungaPersenPerTahun),
                         tenorBulan);
  std::cout << std::format("{:^16} {:^16} {:^16}\n", "Bulan", "Bunga Per Bulan",
                           "Total Per Bulan");
  std::cout << std::format("{:=<60}\n", "");
  size_t totalBaris =
      std::min(semuaBungaPerBulan.size(), semuaTotalAngsuranPerBulan.size());

  for (size_t i = 0; i < totalBaris; ++i) {
    std::cout << std::format("{:^16} {:^16.2f} {:^16.2f}\n", i + 1,
                             semuaBungaPerBulan[i],
                             semuaTotalAngsuranPerBulan[i]);
  }
  std::cout << std::format("{:=<60}\n", "");
  double totalAngsuran = std::accumulate(semuaTotalAngsuranPerBulan.begin(),
                                         semuaTotalAngsuranPerBulan.end(), 0.0);
  std::cout << std::format("{:<15} {:12.2f} | {:>15} {:>12.2f}\n",
                           "Pokok Per Bulan:", angsuranPokokPerBulan,
                           "Total Angsuran:", totalAngsuran);
}

int main() {
  double pokokPinjaman, bungaPersenPerTahun;
  int tenorBulan;
  int pilihanMenu;
  std::cout << "kalkulator Angsuran\n"
            << "Mendukung angsuran flat dan efektif\nPilih menu dibawah dengan "
               "masukan nomor, lalu klik ENTER.\n"
            << "1. bunga flat.\n"
            << "2. bunga efektif.\n"
            << "menu: ";
  std::cin >> pilihanMenu;

  if (!std::cin || pilihanMenu < 1 || pilihanMenu > 2) {
    std::cerr << "Error (Menu): pilhan tidak valid.";
    return 1;
  }

  std::cout << "Masukan pinjaman/Angsuran Anda: ";
  std::cin >> pokokPinjaman;
  if (!std::cin || pokokPinjaman <= 0) {
    std::cerr
        << "Error (Input): Pokok pinjaman harus berupa angka dan lebih dari 0.";
    return 1;
  }

  std::cout << "Masukan bunga pertahunnya (persen, contoh: 12): ";
  std::cin >> bungaPersenPerTahun;
  if (!std::cin || bungaPersenPerTahun < 0) {
    std::cerr << "Error (Input): Bunga pertahun harus berupa angka dan tidak "
                 "boleh negatif.";
    return 1;
  }

  std::cout << "Masukan tenor (dalam bulan): ";
  std::cin >> tenorBulan;
  if (!std::cin || tenorBulan <= 0) {
    std::cerr << "Error (input): Tenor harus berupa angka dan lebih dari 0.";
    return 1;
  }

  if (pilihanMenu == 1) {
    cetakBungaFlat(pokokPinjaman, bungaPersenPerTahun, tenorBulan);
  } else if (pilihanMenu == 2) {
    cetakBungaEfektif(pokokPinjaman, bungaPersenPerTahun, tenorBulan);
  }
}
