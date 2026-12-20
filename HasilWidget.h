#ifndef HASILWIDGET_H
#define HASILWIDGET_H

#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QString>
#include "kuis.h"

class HasilWidget : public QWidget {
    Q_OBJECT

public:
    QPushButton* btnKembali;

    HasilWidget(QStackedWidget *stk, QWidget *parent = 0) : QWidget(parent)
    {
        setAttribute(Qt::WA_StyledBackground, true);
        setStyleSheet("HasilWidget { background-color: #F3F4F6; }");

        QVBoxLayout *utama=new QVBoxLayout(this);
        utama->setContentsMargins(32,32,32,32);
        utama->addStretch();

        QFrame* kartu = new QFrame();
        kartu->setMaximumWidth(560); kartu->setMinimumWidth(460);
        kartu->setStyleSheet("QFrame { background-color: #FFFFFF; border: 1px solid #D1D5DB; border-radius: 8px; }");


        QVBoxLayout *cLayout = new QVBoxLayout(kartu);
        cLayout->setContentsMargins(28, 28, 28, 28);
        cLayout->setSpacing(14);

        QLabel *t_judul = new QLabel("Hasil Ujian Selesai");
        t_judul->setAlignment(Qt::AlignCenter);
        t_judul->setStyleSheet("font-size: 22px; font-weight: bold; color: #1E293B; border: none; background: transparent;");
        cLayout->addWidget(t_judul);

        lbl_nama = new QLabel("Nama: -");
        lbl_nama->setStyleSheet("font-size: 14px; color: #1E293B; border: none; background: transparent;");
        cLayout->addWidget(lbl_nama);
        lblNim = new QLabel("NIM: -");
        lblNim->setStyleSheet("font-size: 14px; color: #4B5563; border: none; background: transparent;");
        cLayout->addWidget(lblNim);



        QFrame *boxSkor = new QFrame();
        boxSkor->setStyleSheet("QFrame { background-color: #EFF6FF; border: 1px solid #2563EB; border-radius: 8px; }");
        QVBoxLayout* skLayout = new QVBoxLayout(boxSkor);
        skLayout->setContentsMargins(16,16,16,16);

        QLabel *ket = new QLabel("Nilai Akhir");
        ket->setAlignment(Qt::AlignCenter);
        ket->setStyleSheet("font-size: 13px; font-weight: bold; color: #1E40AF; border: none; background: transparent;");
        skLayout->addWidget(ket);

        teksSkor = new QLabel("0.0");
        teksSkor->setAlignment(Qt::AlignCenter);
        teksSkor->setStyleSheet("font-size: 36px; font-weight: bold; color: #2563EB; border: none; background: transparent;");
        skLayout->addWidget(teksSkor);

        cLayout->addWidget(boxSkor);

        QHBoxLayout *r1 = new QHBoxLayout();
        QLabel *l1 = new QLabel("Total Soal");
        l1->setStyleSheet("font-size: 14px; color: #4B5563; border: none; background: transparent;");
        lblTotal = new QLabel("0");
        lblTotal->setAlignment(Qt::AlignRight);
        lblTotal->setStyleSheet("font-size: 14px; font-weight: bold; color: #1E293B; border: none; background: transparent;");
        r1->addWidget(l1); r1->addWidget(lblTotal);
        cLayout->addLayout(r1);

        QHBoxLayout *r2 = new QHBoxLayout();
        QLabel* l2 = new QLabel("Jawaban Benar");
        l2->setStyleSheet("font-size: 14px; color: #4B5563; border: none; background: transparent;");
        lbl_benar = new QLabel("0");
        lbl_benar->setAlignment(Qt::AlignRight);
        lbl_benar->setStyleSheet("font-size: 14px; font-weight: bold; color: #16A34A; border: none; background: transparent;");
        r2->addWidget(l2);
        r2->addWidget(lbl_benar);
        cLayout->addLayout(r2);

        QHBoxLayout *r3 = new QHBoxLayout();
        QLabel * l3 = new QLabel("Jawaban Salah");
        l3->setStyleSheet("font-size: 14px; color: #4B5563; border: none; background: transparent;");
        lbl_salah = new QLabel("0");
        lbl_salah->setAlignment(Qt::AlignRight);
        lbl_salah->setStyleSheet("font-size: 14px; font-weight: bold; color: #DC2626; border: none; background: transparent;");
        r3->addWidget(l3);
        r3->addWidget(lbl_salah);
        cLayout->addLayout(r3);


        QLabel *info = new QLabel("Skor telah tersimpan otomatis ke hasil.txt");
        info->setAlignment(Qt::AlignCenter);
        info->setStyleSheet("font-size: 12px; color: #6B7280; border: none; background: transparent; margin-top: 6px;");
        cLayout->addWidget(info);

        btnKembali = new QPushButton("Kembali ke Halaman Awal");
        btnKembali->setMinimumHeight(40);
        btnKembali->setStyleSheet("QPushButton { background-color: #2563EB; color: #FFFFFF; border: none; border-radius: 6px; font-size: 14px; font-weight: bold; padding: 8px 16px; } QPushButton:hover { background-color: #1E40AF; }");
        cLayout->addWidget(btnKembali);

        QHBoxLayout *tengah = new QHBoxLayout();
        tengah->addStretch();
        tengah->addWidget(kartu);
        tengah->addStretch();
        utama->addLayout(tengah);
        utama->addStretch();
    }


    void tampilkanHasil(HasilPeserta data) {
        lbl_nama->setText("Nama: " + QString::fromStdString(data.nama));
        lblNim->setText("NIM: " + QString::fromStdString(data.nim));

        int salah=data.totalSoal-data.jumlahBenar;
        if(salah<0) salah=0;

        lblTotal->setText(QString::number(data.totalSoal));
        lbl_benar->setText(QString::number(data.jumlahBenar));
        lbl_salah->setText(QString::number(salah));
        teksSkor->setText(QString::number(data.nilaiAkhir, 'f', 1));
    }

private:
    QLabel* lbl_nama;
    QLabel *lblNim;
    QLabel *teksSkor;
    QLabel *lblTotal;
    QLabel * lbl_benar;
    QLabel *lbl_salah;
};

#endif
