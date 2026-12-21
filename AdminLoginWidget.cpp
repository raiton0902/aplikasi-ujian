#include "AdminLoginWidget.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

AdminLoginWidget::AdminLoginWidget(Kuis *kuis, QWidget *parent)
    : QWidget(parent), m_kuis(kuis)
{
    auto *judul = new QLabel("Masuk sebagai Pembuat Soal");
    judul->setStyleSheet("font-size:20px; font-weight:bold; color:#1E293B;");

    auto *keterangan = new QLabel("Akses khusus dosen atau asisten untuk mengelola bank soal.");
    keterangan->setWordWrap(true);
    keterangan->setStyleSheet("color:#404754;");

    auto *lblPassword = new QLabel("Password Admin");

    m_editPassword = new QLineEdit;
    m_editPassword->setEchoMode(QLineEdit::Password);
    m_editPassword->setPlaceholderText("Masukkan password");

    m_btnToggle = new QPushButton("Tampilkan");
    m_btnToggle->setCursor(Qt::PointingHandCursor);

    auto *barisPassword = new QHBoxLayout;
    barisPassword->addWidget(m_editPassword);
    barisPassword->addWidget(m_btnToggle);

    m_lblError = new QLabel;
    m_lblError->setStyleSheet("color:#BA1A1A;");
    m_lblError->hide();

    m_btnMasuk = new QPushButton("Masuk Dashboard");
    m_btnMasuk->setMinimumHeight(38);
    m_btnMasuk->setCursor(Qt::PointingHandCursor);
    m_btnMasuk->setStyleSheet(
        "QPushButton { background:#1E293B; color:white; border-radius:4px; font-weight:bold; }"
        "QPushButton:hover { background:#334155; }");

    auto *kartu = new QFrame; // kartu putih di tengah
    kartu->setObjectName("kartu");
    kartu->setMaximumWidth(420);
    kartu->setStyleSheet("#kartu { background:white; border:1px solid #D1D5DB; border-radius:6px; }");
    auto *isiKartu = new QVBoxLayout(kartu);
    isiKartu->setContentsMargins(24, 24, 24, 24);
    isiKartu->setSpacing(10);
    isiKartu->addWidget(judul);
    isiKartu->addWidget(keterangan);
    isiKartu->addSpacing(8);
    isiKartu->addWidget(lblPassword);
    isiKartu->addLayout(barisPassword);
    isiKartu->addWidget(m_lblError);
    isiKartu->addSpacing(8);
    isiKartu->addWidget(m_btnMasuk);

    auto *tengah = new QHBoxLayout;
    tengah->addStretch();
    tengah->addWidget(kartu);
    tengah->addStretch();

    auto *utama = new QVBoxLayout(this);
    utama->addStretch();
    utama->addLayout(tengah);
    utama->addStretch();
    setStyleSheet("AdminLoginWidget { background:#F3F4F6; }");
    setAutoFillBackground(true);

    connect(m_btnMasuk,     &QPushButton::clicked,       this, &AdminLoginWidget::onMasukClicked);
    connect(m_editPassword, &QLineEdit::returnPressed,   this, &AdminLoginWidget::onMasukClicked);
    connect(m_btnToggle,    &QPushButton::clicked,       this, &AdminLoginWidget::onTogglePassword);
}

void AdminLoginWidget::onMasukClicked()// memeriksa password yang diketik admin
{
    const std::string input = m_editPassword->text().toStdString();

    if (m_kuis->cekPassword(input)) {
        m_lblError->hide();
        emit loginBerhasil();
    } else {
        m_lblError->setText("Password salah. Silakan coba lagi.");
        m_lblError->show();
        m_editPassword->clear();
        m_editPassword->setFocus();
    }
}

void AdminLoginWidget::onTogglePassword() // bergantian menampilkan atau menyembunyikan password.
{
    const bool tersembunyi = (m_editPassword->echoMode() == QLineEdit::Password);
    m_editPassword->setEchoMode(tersembunyi ? QLineEdit::Normal : QLineEdit::Password);
    m_btnToggle->setText(tersembunyi ? "Sembunyikan" : "Tampilkan");
}

void AdminLoginWidget::kosongkan() // mengembalikan halaman ke kondisi awal password kosong, tersembunyi, tanpa pesan error
{
    m_editPassword->clear();
    m_editPassword->setEchoMode(QLineEdit::Password);
    m_btnToggle->setText("Tampilkan");
    m_lblError->hide();
}
