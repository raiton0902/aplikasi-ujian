#ifndef UJIANWIDGET_H
#define UJIANWIDGET_H

#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QRadioButton>
#include <QButtonGroup>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QMessageBox>
#include <QString>
#include <string>
#include "kuis.h"
#include "HasilWidget.h"

using namespace std;

class UjianWidget : public QWidget {
    Q_OBJECT

public:
    UjianWidget(Kuis *k, QStackedWidget *stk, HasilWidget *hsl, QWidget *parent = 0) : QWidget(parent) {
        kuis = k;
        stack = stk;
        halHasil = hsl;
        idxSoal = 0;
        kunciUjian = false;

        setAttribute(Qt::WA_StyledBackground, true);
        setStyleSheet("UjianWidget { background-color: #F3F4F6; }");

        QVBoxLayout* mainLay = new QVBoxLayout(this);
        mainLay->setContentsMargins(0,0,0,0);
        mainLay->setSpacing(0);

        QFrame *atas = new QFrame();
        atas->setStyleSheet("QFrame { background-color: #FFFFFF; border-bottom: 1px solid #D1D5DB; }");
        QHBoxLayout *topLay = new QHBoxLayout(atas);
        topLay->setContentsMargins(24, 12, 24, 12);

        QLabel *st = new QLabel("Ujian Berlangsung");
        st->setStyleSheet("font-size: 16px; font-weight: bold; color: #1E293B; border: none; background: transparent;");

        lblProgres = new QLabel("Soal 1 dari 1");
        lblProgres->setStyleSheet("font-size: 13px; font-weight: bold; color: #1E40AF; background-color: #EFF6FF; border: 1px solid #2563EB; border-radius: 12px; padding: 4px 14px;");

        lbl_info = new QLabel("Peserta: - | NIM: -");
        lbl_info->setStyleSheet("font-size: 13px; color: #4B5563; border: none; background: transparent;");

        topLay->addWidget(st);
        topLay->addStretch();
        topLay->addWidget(lblProgres);
        topLay->addStretch();
        topLay->addWidget(lbl_info);
        mainLay->addWidget(atas);



        QVBoxLayout *tengah = new QVBoxLayout();
        tengah->setContentsMargins(32, 24, 32, 24);
        tengah->addStretch();

        QFrame *card = new QFrame();
        card->setMaximumWidth(820);
        card->setMinimumWidth(620);
        card->setStyleSheet("QFrame { background-color: #FFFFFF; border: 1px solid #D1D5DB; border-radius: 8px; }");

        QVBoxLayout *cLay = new QVBoxLayout(card);
        cLay->setContentsMargins(0,0,0,0);
        cLay->setSpacing(0);

        QVBoxLayout *isi = new QVBoxLayout();
        isi->setContentsMargins(28, 28, 28, 24);
        isi->setSpacing(14);

        lbl_soal = new QLabel("Pertanyaan");
        lbl_soal->setWordWrap(true);
        lbl_soal->setStyleSheet("font-size: 17px; font-weight: bold; color: #1E293B; border: none; background: transparent; margin-bottom: 6px;");
        isi->addWidget(lbl_soal);

        grup = new QButtonGroup(this);
        opsiA = new QRadioButton("A. ");
        opsiB = new QRadioButton("B. ");
        opsiC = new QRadioButton("C. ");
        opsiD = new QRadioButton("D. ");

        grup->addButton(opsiA);
        grup->addButton(opsiB);
        grup->addButton(opsiC); grup->addButton(opsiD);

        isi->addWidget(opsiA);
        isi->addWidget(opsiB);
        isi->addWidget(opsiC);
        isi->addWidget(opsiD);
        cLay->addLayout(isi);


        QFrame* footer = new QFrame();
        footer->setStyleSheet("QFrame { background-color: #FFFFFF; border-top: 1px solid #D1D5DB; border-left: none; border-right: none; border-bottom: none; border-bottom-left-radius: 8px; border-bottom-right-radius: 8px; }");
        QHBoxLayout *fLay = new QHBoxLayout(footer);
        fLay->setContentsMargins(28, 16, 28, 16);

        btn_prev = new QPushButton("Sebelumnya");
        btn_prev->setMinimumHeight(36);
        btn_prev->setStyleSheet("QPushButton { background-color: #E5E7EB; color: #1E293B; border: 1px solid #D1D5DB; border-radius: 6px; font-size: 14px; font-weight: bold; padding: 6px 16px; } QPushButton:hover { background-color: #D1D5DB; } QPushButton:disabled { color: #9CA3AF; }");

        tombolLanjut = new QPushButton("Berikutnya");
        tombolLanjut->setMinimumHeight(36);
        tombolLanjut->setStyleSheet("QPushButton { background-color: #FFFFFF; color: #2563EB; border: 1px solid #2563EB; border-radius: 6px; font-size: 14px; font-weight: bold; padding: 6px 16px; } QPushButton:hover { background-color: #EFF6FF; } QPushButton:disabled { border-color: #D1D5DB; color: #9CA3AF; }");

        btn_selesai = new QPushButton("Akhiri Ujian");
        btn_selesai->setMinimumHeight(36);
        btn_selesai->setStyleSheet("QPushButton { background-color: #16A34A; color: #FFFFFF; border: none; border-radius: 6px; font-size: 14px; font-weight: bold; padding: 6px 18px; } QPushButton:hover { background-color: #15803D; }");

        fLay->addWidget(btn_prev);
        fLay->addStretch();
        fLay->addWidget(tombolLanjut);
        fLay->addSpacing(8);
        fLay->addWidget(btn_selesai);
        cLay->addWidget(footer);

        QHBoxLayout *wrap = new QHBoxLayout();
        wrap->addStretch(); wrap->addWidget(card); wrap->addStretch();
        tengah->addLayout(wrap);
        tengah->addStretch();
        mainLay->addLayout(tengah);


        connect(opsiA, &QRadioButton::clicked, this, &UjianWidget::pilihA);
        connect(opsiB, &QRadioButton::clicked, this, &UjianWidget::pilihB);
        connect(opsiC, &QRadioButton::clicked, this, &UjianWidget::pilihC);
        connect(opsiD, &QRadioButton::clicked, this, &UjianWidget::pilihD);
        connect(btn_prev, &QPushButton::clicked, this, &UjianWidget::soalSebelumnya);
        connect(tombolLanjut, &QPushButton::clicked, this, &UjianWidget::soalBerikutnya);
        connect(btn_selesai, &QPushButton::clicked, this, &UjianWidget::akhiriDanHitungNilai);

        updateWarnaOpsi();
    }



    void mulaiSesi(string nama, string nim)
    {
        nm = nama;
        nim_p = nim;
        idxSoal = 0;
        kunciUjian = false;

        lbl_info->setText("Peserta: " + QString::fromStdString(nm) + " | NIM: " + QString::fromStdString(nim_p));

        opsiA->setEnabled(true); opsiB->setEnabled(true);
        opsiC->setEnabled(true);
        opsiD->setEnabled(true);
        btn_selesai->setEnabled(true);

        tampilSoal();
    }


private slots:
    void pilihA() {
        if(!kunciUjian) {
            kuis->jawabSoal(idxSoal, 'A');
            updateWarnaOpsi();
        }
    }
    void pilihB() {
        if(!kunciUjian) { kuis->jawabSoal(idxSoal, 'B'); updateWarnaOpsi(); }
    }
    void pilihC() {
        if(!kunciUjian) {
            kuis->jawabSoal(idxSoal, 'C');
            updateWarnaOpsi();
        }
    }
    void pilihD() {
        if(!kunciUjian) {
            kuis->jawabSoal(idxSoal, 'D');
            updateWarnaOpsi();
        }
    }

    void soalSebelumnya()
    {
        if (idxSoal > 0) {
            idxSoal--;
            tampilSoal();
        }
    }

    void soalBerikutnya() {
        int tot = kuis->getTotalSoal();
        if(idxSoal < tot-1) {
            idxSoal++;
            tampilSoal();
        }
    }

    void akhiriDanHitungNilai() {
        QMessageBox::StandardButton tanya = QMessageBox::question(this, "Konfirmasi", "Yakin ingin mengakhiri ujian dan mengumpulkan jawaban?");
        if(tanya != QMessageBox::Yes) return;

        // kunci semua biar ga bisa diganti lagi
        kunciUjian = true;
        opsiA->setEnabled(false);
        opsiB->setEnabled(false);
        opsiC->setEnabled(false);
        opsiD->setEnabled(false);
        btn_prev->setEnabled(false);
        tombolLanjut->setEnabled(false);
        btn_selesai->setEnabled(false);

        HasilPeserta hsl = kuis->selesaikanUjian(nm, nim_p);
        halHasil->tampilkanHasil(hsl);
        stack->setCurrentIndex(2);
    }

private:
    Kuis *kuis;
    QStackedWidget *stack;
    HasilWidget* halHasil;

    string nm;
    string nim_p;
    int idxSoal;
    bool kunciUjian;

    QLabel *lblProgres;
    QLabel *lbl_info;
    QLabel* lbl_soal;

    QButtonGroup *grup;
    QRadioButton *opsiA;
    QRadioButton *opsiB;
    QRadioButton * opsiC;
    QRadioButton *opsiD;

    QPushButton *btn_prev;
    QPushButton *tombolLanjut;
    QPushButton* btn_selesai;

    void tampilSoal() {
        int total=kuis->getTotalSoal();
        if(total<=0) return;

        lblProgres->setText("Soal " + QString::number(idxSoal + 1) + " dari " + QString::number(total));

        Soal s = kuis->getSoal(idxSoal);
        lbl_soal->setText(QString::fromStdString(s.pertanyaan));
        opsiA->setText("A. " + QString::fromStdString(s.opsi[0]));
        opsiB->setText("B. " + QString::fromStdString(s.opsi[1]));
        opsiC->setText("C. " + QString::fromStdString(s.opsi[2]));
        opsiD->setText("D. " + QString::fromStdString(s.opsi[3]));

     
        
        grup->setExclusive(false);
        opsiA->setChecked(false);
        opsiB->setChecked(false);
        opsiC->setChecked(false);
        opsiD->setChecked(false);
        grup->setExclusive(true);

        char jwb_skrg = kuis->getJawabanPeserta(idxSoal);
        if (jwb_skrg == 'A') opsiA->setChecked(true);
        else if (jwb_skrg == 'B') opsiB->setChecked(true);
        else if (jwb_skrg == 'C') opsiC->setChecked(true);
        else if (jwb_skrg == 'D') opsiD->setChecked(true);

        updateWarnaOpsi();

        if(idxSoal > 0) {
            btn_prev->setEnabled(true);
        } else {
            btn_prev->setEnabled(false);
        }

        if(idxSoal < total - 1) tombolLanjut->setEnabled(true);
        else tombolLanjut->setEnabled(false);
    }


    void updateWarnaOpsi() {
        QString biasa = "QRadioButton { background-color: #FFFFFF; border: 1px solid #D1D5DB; border-radius: 6px; padding: 12px 14px; font-size: 15px; color: #1E293B; } QRadioButton:hover { background-color: #F3F4F6; }";
        QString aktif = "QRadioButton { background-color: #EFF6FF; border: 2px solid #2563EB; border-radius: 6px; padding: 12px 14px; font-size: 15px; color: #1E293B; font-weight: bold; }";

        if(opsiA->isChecked()) opsiA->setStyleSheet(aktif);
        else opsiA->setStyleSheet(biasa);

        if(opsiB->isChecked()) {
            opsiB->setStyleSheet(aktif);
        } else {
            opsiB->setStyleSheet(biasa);
        }

        if(opsiC->isChecked()) opsiC->setStyleSheet(aktif);
        else opsiC->setStyleSheet(biasa);

        if(opsiD->isChecked()) {
            opsiD->setStyleSheet(aktif);
        } else opsiD->setStyleSheet(biasa);
    }
};

#endif
