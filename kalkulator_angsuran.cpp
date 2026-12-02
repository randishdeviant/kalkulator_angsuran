#include <iomanip>
#include <iostream>
#include <tuple>

std::tuple<double, double, double> hitungBungaFlat(const double pinjamanPokok,
                                                   const double bungaBulanan,
                                                   const int tenorBulan) {
  double angsuranPokok = pinjamanPokok / tenorBulan;
  double bungaPerBulan = pinjamanPokok * bungaBulanan;
  double totalAngsuranPerBulan = angsuranPokok + bungaPerBulan;

  return {angsuranPokok, bungaPerBulan, totalAngsuranPerBulan};
}

int main() {
  double pinjamanPokok, bungaBulanan, tenorBulanan;
  std::cout << "Masukan pinjaman/Angsuran Anda: ";
  std::cin >> pinjamanPokok;
  std::cout << "Masukan bunga perbulannya (persen, contoh: 12): ";
  std::cin >> bungaBulanan;
  std::cout << "Masukan tenonta: ";
  std::cin >> tenorBulanan;

  auto [angsuranPokok, bungaPerBulan, totalAngsuranPerBulan] =
      hitungBungaFlat(pinjamanPokok, bungaBulanan, tenorBulanan);

  std::cout << std::fixed << std::setprecision(2);
  std::cout << angsuranPokok << "\n"
            << bungaPerBulan << "\n"
            << totalAngsuranPerBulan;
}
