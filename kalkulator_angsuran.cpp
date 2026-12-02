#include <iomanip>
#include <iostream>
#include <tuple>
#include <vector>

std::tuple<double, double, double>
    hitungBungaFlat(const double pokokPinjaman, const double bungaPersenPerBulan, const int tenorBulan) {
  double angsuranPokokPerBulan = pokokPinjaman / tenorBulan;
  double bungaPerBulan = pokokPinjaman * bungaPersenPerBulan;
  double totalAngsuranPerBulan = angsuranPokokPerBulan + bungaPerBulan;

  return {angsuranPokokPerBulan, bungaPerBulan, totalAngsuranPerBulan};
}

std::tuple<double, std::vector<double>, std::vector<double>>
    hitungBungaEfektif(const double pokokPinjaman, const double bungaPersenPerBulan, const int tenorBulan) {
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
  return {angsuranPokokPerBulan, semuaBungaPerBulan, semuaTotalAngsuranPerBulan};
}

int main() {
  double pokokPinjaman, bungaPersenPerBulan;
  int tenorBulan;
  int pilihanMenu;
  std::cout << "1. bunga flat.\n"
            << "2. bunga efektif.\n"
            << "menu: ";
  std::cin >> pilihanMenu;

  std::cout << "Masukan pinjaman/Angsuran Anda: ";
  std::cin >> pokokPinjaman;
  std::cout << "Masukan bunga perbulannya (persen, contoh: 12): ";
  std::cin >> bungaPersenPerBulan;
  std::cout << "Masukan tenonta: ";
  std::cin >> tenorBulan;

  if (pilihanMenu == 1) {
    auto [angsuranPokokPerBulan, bungaPerBulan, totalAngsuranPerBulan] =
        hitungBungaFlat(pokokPinjaman, bungaPersenPerBulan, tenorBulan);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << angsuranPokokPerBulan << "\n"
              << bungaPerBulan << "\n"
              << totalAngsuranPerBulan;
  } else {
    auto [angsuranPokokPerBulan, semuaBungaPerBulan, semuaTotalAngsuranPerBulan] =
        hitungBungaEfektif(pokokPinjaman, bungaPersenPerBulan, tenorBulan);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "angsuran pokok per bulan: " << angsuranPokokPerBulan << "\n";
    for (int i = 0; i < (int)semuaBungaPerBulan.size(); i++) {
      std::cout << "bunga bulan ke-" << i+1 << ": " << semuaBungaPerBulan[i]
                << "\n";
    }
    for (int i = 0; i < (int)semuaTotalAngsuranPerBulan.size(); i++) {
      std::cout << "total angsuran ke-" << i+1 << ": "
                << semuaTotalAngsuranPerBulan[i] << "\n";
    }
  }
}
