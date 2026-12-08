# aplikasi-ujian

# Aplikasi Kuis Desktop C++ (Offline)

Aplikasi ujian pilihan ganda berbasis desktop (C++ & Qt) dengan sistem penyimpanan file teks (`soal.txt` dan `hasil.txt`).

## Pembagian Tugas Tim
- **Anggota 1 (Backend & Data):** `Soal.h`, `Kuis.h`, `soal.txt` 
- **Anggota 2 (GUI Modul Admin):** Halaman Login Admin & Dashboard Kelola Soal
- **Anggota 3 (GUI Modul Peserta & Integrasi):** Halaman Identitas, Lembar Ujian, Skor Akhir, & `main.cpp`

---

## Panduan Pemanggilan Fungsi Backend (`Kuis.h`)
Tim GUI **tidak perlu mengubah isi `Soal.h` dan `Kuis.h`**. Cukup tulis `#include "Kuis.h"`, buat objek `Kuis kuis;`, lalu panggil fungsi berikut saat tombol diklik:

### A. Untuk Modul Admin (Anggota 2)
| Aksi di Tombol GUI | Fungsi yang Dipanggil | Keterangan |
| :--- | :--- | :--- |
| Klik **Masuk Dashboard** | `kuis.cekPassword(inputPass)` | Mengembalikan `true` jika password benar (`admin123`), `false` jika salah. |
| Tampilkan jumlah soal | `kuis.getTotalSoal()` | Mengembalikan jumlah total soal (`int`). |
| Isi baris tabel soal | `kuis.getSoal(index)` | Mengembalikan 1 paket `Soal` (`.pertanyaan`, `.opsi[0..3]`, `.kunciJawaban`). |
| Klik **Simpan Soal Baru** | `kuis.tambahSoal(soalBaru)` | Menambah soal ke memori dan otomatis menyimpannya ke `soal.txt`. |
| Klik **Hapus Soal** | `kuis.hapusSoal(index)` | Menghapus soal pada baris `index` dan memperbarui `soal.txt`. |

### B. Untuk Modul Peserta (Anggota 3)
| Aksi di Tombol GUI | Fungsi yang Dipanggil | Keterangan |
| :--- | :--- | :--- |
| Klik **Mulai Ujian** | `kuis.mulaiUjian()` | Mereset jawaban sementara & membuka kunci ujian. |
| Klik opsi **A / B / C / D** | `kuis.jawabSoal(index, 'A')` | Menyimpan pilihan peserta pada nomor soal `index`. |
| Klik **Berikutnya / Sebelumnya** | `kuis.getJawabanPeserta(index)` | Mengecek huruf yang sudah dipilih peserta di soal `index` (`'-'` jika belum). |
| Klik **Selesai & Kumpulkan** | `kuis.selesaikanUjian(nama, nim)` | Mengunci ujian, menyimpan nilai ke `hasil.txt`, dan mengembalikan struct `HasilPeserta`. |

---

## Aturan Kolaborasi Git
1. Jangan mengedit `Soal.h` dan `Kuis.h` tanpa diskusi.
2. Buat file terpisah untuk masing-masing tampilan (misal: `AdminWidget.h` , `UjianWidget.h` ) agar tidak bentrok saat `git pull` / `git push`.
