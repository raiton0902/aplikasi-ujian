#ifndef KUIS_H
#define KUIS_H

#include "soal.h"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

class Kuis {
private:
    vector<Soal> daftarSoal;
    string pwAdmin;
    string fileSoal;
    string fileHasil;
    
    vector<char> jawabanPeserta;
    bool ujianTerkunci;

public:
    Kuis(string namaFileSoal = "soal.txt", string namaFileHasil = "hasil.txt") {
        fileSoal = namaFileSoal;
        fileHasil = namaFileHasil;
        pwAdmin = "glory glory man united";
        ujianTerkunci = false;
        muatSoalDariFile();
    }

    
    void muatSoalDariFile() {
        daftarSoal.clear();
        ifstream file(fileSoal);

        if (!file.is_open()) {
            ofstream buatBaru(fileSoal);
            return;
        }

        string baris;
        while (getline(file, baris)) {
            if (baris.empty()) continue;

            stringstream ss(baris);
            Soal s;
            string teksKunci;

            getline(ss, s.pertanyaan, '|');
            getline(ss, s.opsi[0], '|');
            getline(ss, s.opsi[1], '|');
            getline(ss, s.opsi[2], '|');
            getline(ss, s.opsi[3], '|');
            getline(ss, teksKunci, '|');

            if (!teksKunci.empty()) {
                s.kunciJwbn = teksKunci[0];
                daftarSoal.push_back(s);
            }
        }
        file.close();
    }

    
    void simpanSoalKeFile() {
        ofstream file(fileSoal);
        if (file.is_open()) {
            for (int i = 0; i < (int)daftarSoal.size(); i++) {
                file << daftarSoal[i].pertanyaan << "|"
                     << daftarSoal[i].opsi[0] << "|"
                     << daftarSoal[i].opsi[1] << "|"
                     << daftarSoal[i].opsi[2] << "|"
                     << daftarSoal[i].opsi[3] << "|"
                     << daftarSoal[i].kunciJwbn << "\n";
            }
            file.close();
        }
    }

    // --- MODUL ADMIN ---

    int getTotalSoal() {
        return daftarSoal.size();
    }

    Soal getSoal(int index) {
        return daftarSoal[index];
    }

    bool cekPassword(string input) {
        return input == pwAdmin;
    }

    void tambahSoal(Soal s) {
        daftarSoal.push_back(s);
        simpanSoalKeFile();
    }

    void hapusSoal(int index) {
        if (index >= 0 && index < (int)daftarSoal.size()) {
            daftarSoal.erase(daftarSoal.begin() + index);
            simpanSoalKeFile();
        }
    }

    // --- MODUL PESERTA ---

    void mulaiUjian() {
        ujianTerkunci = false;
        jawabanPeserta.assign(daftarSoal.size(), '-');
    }

    void jawabSoal(int index, char pilihan) {
        if (!ujianTerkunci && index >= 0 && index < (int)jawabanPeserta.size()) {
            jawabanPeserta[index] = pilihan;
        }
    }

    
    char getJawabanPeserta(int index) {
        if (index >= 0 && index < (int)jawabanPeserta.size()) {
            return jawabanPeserta[index];
        }
        return '-';
    }

    HasilPeserta selesaikanUjian(string nama, string nim) {
        ujianTerkunci = true;

        int benar = 0;
        int total = daftarSoal.size();

        for (int i = 0; i < total; i++) {
           
            if (jawabanPeserta[i] == daftarSoal[i].kunciJwbn) {
                benar++;
            }
        }
        

        HasilPeserta hasil;
        hasil.nama = nama;
        hasil.nim = nim;
        hasil.jumlahBenar = benar;
        hasil.totalSoal = total;
        hasil.nilaiAkhir = (total > 0) ? ((float)benar / total) * 100.0f : 0.0f;

        // Simpan ke txt
        ofstream file(fileHasil, ios::app);
        if (file.is_open()) {
            file << hasil.nama << "|"
                 << hasil.nim << "|"
                 << hasil.jumlahBenar << "|"
                 << hasil.totalSoal << "|"
                 << hasil.nilaiAkhir << "\n";
            file.close();
        }
        return hasil;
    }
};

#endif