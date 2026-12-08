#ifndef SOAL_H
#define SOAl_H

#include <string>
using namespace std;


//menyimpan butir soal
struct Soal {
    string pertanyaan;
    string opsi[4];
    char kunciJwbn;
};

struct HasilPeserta {
    string nama;
    string nim;
    int jumlahBenar;
    int totalSoal;
    float nilaiAkhir;
};

#endif