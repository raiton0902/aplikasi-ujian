#ifndef IDENTITASWIDGET_H
#define IDENTITASWIDGET_H

#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QMessageBox>
#include <QString>
#include "kuis.h"
#include "UjianWidget.h"

class IdentitasWidget : public QWidget {
    Q_OBJECT

public:
    IdentitasWidget(Kuis *k, QStackedWidget *stk, UjianWidget *uj, QWidget *parent = 0) : QWidget(parent)
    {
        kuis = k;
        stack = stk;
        hal_ujian = uj;

        setAttribute(Qt::WA_StyledBackground, true);
        setStyleSheet("IdentitasWidget { background-color: #F3F4F6; }");

        QVBoxLayout* utama = new QVBoxLayout(this);
        utama->setContentsMargins(32,32,32,32);
        utama->addStretch();

        QLabel *judulApp = new QLabel("Aplikasi Ujian & Kuis Luring");
        judulApp->setAlignment(Qt::AlignCenter);
        judulApp->setStyleSheet("font-size: 28px; font-weight: bold; color: #1E293B; background: transparent;");
        utama->addWidget(judulApp);

        QLabel *sub = new QLabel("Sistem Evaluasi Terpadu Berbasis Desktop");
        sub->setAlignment(Qt::AlignCenter);
        sub->setStyleSheet("font-size: 14px; color: #404754; background: transparent; margin-bottom: 18px;");
        utama->addWidget(sub);



        QFrame *kartu = new QFrame();
        kartu->setMaximumWidth(460); kartu->setMinimumWidth(380);
        kartu->setStyleSheet("QFrame { background-color: #FFFFFF; border: 1px solid #D1D5DB; border-radius: 8px; }");

        QVBoxLayout *kLay = new QVBoxLayout(kartu);
        kLay->setContentsMargins(28, 24, 28, 24);
        kLay->setSpacing(12);

        QLabel *jKartu = new QLabel("Masuk sebagai Peserta Ujian");
        jKartu->setStyleSheet("font-size: 18px; font-weight: bold; color: #1E293B; border: none; background: transparent; padding-bottom: 6px;");
        kLay->addWidget(jKartu);

        QLabel *lblNama = new QLabel("Nama Lengkap");
        lblNama->setStyleSheet("font-size: 13px; font-weight: bold; color: #1E293B; border: none; background: transparent;");
        kLay->addWidget(lblNama);

        input_nama = new QLineEdit();
        input_nama->setPlaceholderText("Masukkan nama mahasiswa");
        input_nama->setMinimumHeight(38);
        input_nama->setStyleSheet("QLineEdit { background-color: #FFFFFF; border: 1px solid #D1D5DB; border-radius: 6px; padding: 6px 10px; font-size: 14px; color: #1E293B; } QLineEdit:focus { border: 1px solid #2563EB; }");
        kLay->addWidget(input_nama);

        QLabel * lblNim = new QLabel("NIM");
        lblNim->setStyleSheet("font-size: 13px; font-weight: bold; color: #1E293B; border: none; background: transparent;");
        kLay->addWidget(lblNim);

        nimEdit = new QLineEdit();
        nimEdit->setPlaceholderText("Masukkan nomor induk");
        nimEdit->setMinimumHeight(38);
        nimEdit->setStyleSheet("QLineEdit { background-color: #FFFFFF; border: 1px solid #D1D5DB; border-radius: 6px; padding: 6px 10px; font-size: 14px; color: #1E293B; } QLineEdit:focus { border: 1px solid #2563EB; }");
        kLay->addWidget(nimEdit);

        kLay->addSpacing(8);

        btnMulai = new QPushButton("Mulai Ujian");
        btnMulai->setMinimumHeight(40);
        btnMulai->setStyleSheet("QPushButton { background-color: #2563EB; color: #FFFFFF; border: none; border-radius: 6px; font-size: 14px; font-weight: bold; } QPushButton:hover { background-color: #1E40AF; }");
        kLay->addWidget(btnMulai);

        btn_admin = new QPushButton("Masuk sebagai Pembuat Soal (Admin)");
        btn_admin->setMinimumHeight(38);
        btn_admin->setStyleSheet("QPushButton { background-color: #1E293B; color: #FFFFFF; border: none; border-radius: 6px; font-size: 13px; font-weight: bold; margin-top: 4px; } QPushButton:hover { background-color: #111C2D; }");
        kLay->addWidget(btn_admin);


        QHBoxLayout *tengah = new QHBoxLayout();
        tengah->addStretch(); tengah->addWidget(kartu); tengah->addStretch();
        utama->addLayout(tengah);
        utama->addStretch();

        connect(btnMulai, &QPushButton::clicked, this, &IdentitasWidget::mulaiUjianPeserta);
        connect(btn_admin, &QPushButton::clicked, this, &IdentitasWidget::bukaHalamanAdmin);
    }

    void resetForm() {
        input_nama->clear();
        nimEdit->clear();
    }

public slots:
    void kembaliKeAwal() {
        resetForm();
        stack->setCurrentIndex(0);
    }

    void pindahKeDashboard() {
        stack->setCurrentIndex(4);
    }


private slots:
    void mulaiUjianPeserta() {
        QString nm = input_nama->text().trimmed();
        QString nim_mhs = nimEdit->text().trimmed();


        
        if(nm=="" || nim_mhs=="") {
            QMessageBox::warning(this, "Peringatan", "Nama Lengkap dan NIM wajib diisi!");
            return;
        }

        if(kuis->getTotalSoal()<=0) {
            QMessageBox::warning(this, "Soal Kosong", "Belum ada soal yang tersedia di bank soal.");
            return;
        }

        kuis->mulaiUjian();
        hal_ujian->mulaiSesi(nm.toStdString(), nim_mhs.toStdString());
        stack->setCurrentIndex(1);
    }

    void bukaHalamanAdmin()
    {
        stack->setCurrentIndex(3);
    }

private:
    Kuis *kuis;
    QStackedWidget* stack;
    UjianWidget *hal_ujian;

    QLineEdit *input_nama;
    QLineEdit *nimEdit;
    QPushButton *btnMulai;
    QPushButton * btn_admin;
};

#endif
