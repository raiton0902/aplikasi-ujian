#ifndef ADMINDASHBOARDWIDGET_H
#define ADMINDASHBOARDWIDGET_H

#include <QWidget>
#include "kuis.h"

class QPlainTextEdit;
class QLineEdit;
class QButtonGroup;
class QTableWidget;
class QLabel;
class QPushButton;

class AdminDashboardWidget : public QWidget {
    Q_OBJECT
public:
    explicit AdminDashboardWidget(Kuis *kuis, QWidget *parent = nullptr);
    void refreshTabel();  // Membaca ulang semua soal dari Kuis           

signals:
    void keluar();                  
private slots:
    void onSimpanClicked();
    void onHapusClicked();

private:
    void kosongkanForm();

    Kuis           *m_kuis; // objek backend untuk tambah/hapus/baca soal
    QPlainTextEdit *m_editPertanyaan; // kolom pertanyaan
    QLineEdit      *m_editOpsi[4]; // kolom pilihan
    QButtonGroup   *m_grupKunci; // tombol kunci
    QPushButton    *m_btnSimpan; // tombol simpan soal baru
    QLabel         *m_lblJumlah; // tulisan "Total: N soal"
    QTableWidget   *m_tabel; // daftar soal
    QPushButton    *m_btnHapus; // apus soal
};

#endif 
