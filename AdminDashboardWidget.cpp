#include "AdminDashboardWigdet.h"

#include <QButtonGroup>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QTableWidget>
#include <QVBoxLayout>

AdminDashboardWidget::AdminDashboardWidget(Kuis *kuis, QWidget *parent)
    : QWidget(parent), m_kuis(kuis)
{
    auto *judul = new QLabel("Dashboard Pembuat Soal");
    judul->setStyleSheet("font-size:20px; font-weight:bold; color:#111827;");

    auto *btnKeluar = new QPushButton("Keluar");
    btnKeluar->setStyleSheet(
        "QPushButton { color:#DC2626; border:1px solid #DC2626; border-radius:4px; padding:6px 14px; }"
        "QPushButton:hover { background:#FEE2E2; }");
    connect(btnKeluar, &QPushButton::clicked, this, &AdminDashboardWidget::keluar);

    auto *header = new QHBoxLayout;
    header->addWidget(judul);
    header->addStretch();
    header->addWidget(btnKeluar);

    auto *grupTambah = new QGroupBox("Tambah Soal Baru"); // Tambah Soal Baru 
    auto *form = new QFormLayout(grupTambah);

    m_editPertanyaan = new QPlainTextEdit;
    m_editPertanyaan->setPlaceholderText("Tulis pertanyaan di sini...");
    m_editPertanyaan->setFixedHeight(90);
    form->addRow("Pertanyaan", m_editPertanyaan);

    for (int i = 0; i < 4; ++i) {
        const QString huruf(QChar::fromLatin1(char('A' + i)));
        m_editOpsi[i] = new QLineEdit;
        m_editOpsi[i]->setPlaceholderText("Masukkan pilihan jawaban " + huruf + "...");
        form->addRow("Pilihan " + huruf, m_editOpsi[i]);
    }

    m_grupKunci = new QButtonGroup(this);
    auto *barisKunci = new QHBoxLayout;
    for (int i = 0; i < 4; ++i) {
        auto *rb = new QRadioButton(QString(QChar::fromLatin1(char('A' + i))));
        m_grupKunci->addButton(rb, i);          
        barisKunci->addWidget(rb);
    }
    m_grupKunci->button(0)->setChecked(true);
    barisKunci->addStretch();
    form->addRow("Kunci Jawaban", barisKunci);

    m_btnSimpan = new QPushButton("Simpan Soal Baru");
    m_btnSimpan->setMinimumHeight(36);
    m_btnSimpan->setStyleSheet(
        "QPushButton { background:#2563EB; color:white; border-radius:4px; font-weight:bold; }"
        "QPushButton:hover { background:#1D4ED8; }");
    connect(m_btnSimpan, &QPushButton::clicked, this, &AdminDashboardWidget::onSimpanClicked);
    form->addRow(m_btnSimpan);

    auto *grupDaftar = new QGroupBox("Daftar Soal"); // Daftar Soal
    auto *isiDaftar = new QVBoxLayout(grupDaftar);

    m_lblJumlah = new QLabel;
    isiDaftar->addWidget(m_lblJumlah);

    m_tabel = new QTableWidget(0, 3);
    m_tabel->setHorizontalHeaderLabels({"No", "Pertanyaan", "Kunci"});
    m_tabel->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tabel->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tabel->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tabel->verticalHeader()->setVisible(false);
    m_tabel->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_tabel->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_tabel->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    isiDaftar->addWidget(m_tabel);

    m_btnHapus = new QPushButton("Hapus Soal");
    m_btnHapus->setStyleSheet(
        "QPushButton { color:#DC2626; border:1px solid #DC2626; border-radius:4px; padding:6px 14px; }"
        "QPushButton:hover { background:#FEE2E2; }");
    connect(m_btnHapus, &QPushButton::clicked, this, &AdminDashboardWidget::onHapusClicked);
    isiDaftar->addWidget(m_btnHapus, 0, Qt::AlignRight);

    auto *isi = new QHBoxLayout;
    isi->addWidget(grupTambah, 45);
    isi->addWidget(grupDaftar, 55);

    auto *utama = new QVBoxLayout(this);
    utama->addLayout(header);
    utama->addLayout(isi);

    refreshTabel();
}

void AdminDashboardWidget::refreshTabel() // refres tabel daftar soal
{
    const int total = m_kuis->getTotalSoal();
    m_tabel->setRowCount(total);

    for (int i = 0; i < total; ++i) {
        const Soal s = m_kuis->getSoal(i);
        m_tabel->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        m_tabel->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(s.pertanyaan)));
        m_tabel->setItem(i, 2, new QTableWidgetItem(QString(QChar::fromLatin1(s.kunciJwbn))));
    }
    m_lblJumlah->setText(QString("Total: %1 soal").arg(total));
}

void AdminDashboardWidget::onSimpanClicked() // nyimpan soal baru dari form
{
    QString pertanyaan = m_editPertanyaan->toPlainText().trimmed();
    // soal.txt nyimpan satu soal perbaris
    pertanyaan.replace(QLatin1Char('\n'), QLatin1Char(' ')).replace(QLatin1Char('\r'), QLatin1Char(' '));

    bool lengkap = !pertanyaan.isEmpty();
    for (int i = 0; i < 4; ++i)
        if (m_editOpsi[i]->text().trimmed().isEmpty())
            lengkap = false;

    if (!lengkap) {
        QMessageBox::warning(this, "Data belum lengkap",
                             "Pertanyaan dan semua pilihan jawaban (A sampai D) harus diisi.");
        return;
    }

    bool adaPemisah = pertanyaan.contains(QLatin1Char('|'));
    for (int i = 0; i < 4; ++i)
        if (m_editOpsi[i]->text().contains(QLatin1Char('|')))
            adaPemisah = true;
    if (adaPemisah) {
        QMessageBox::warning(this, "Karakter tidak diizinkan",
                             "Karakter | tidak boleh dipakai di pertanyaan maupun pilihan jawaban.");
        return;
    }
    
    Soal baru;
    baru.pertanyaan = pertanyaan.toStdString();
    for (int i = 0; i < 4; ++i)
        baru.opsi[i] = m_editOpsi[i]->text().trimmed().toStdString();
    baru.kunciJwbn = char('A' + m_grupKunci->checkedId());

    m_kuis->tambahSoal(baru); // otomatis tersimpan ke soal.txt

    kosongkanForm();
    refreshTabel();
    QMessageBox::information(this, "Berhasil", "Soal baru berhasil disimpan.");
}

void AdminDashboardWidget::onHapusClicked() // menghapus soal yang dipilih di tabel.
{
    const int baris = m_tabel->currentRow();
    if (baris < 0) {
        QMessageBox::information(this, "Pilih soal", "Klik salah satu baris soal terlebih dahulu.");
        return;
    }

    const auto jawab = QMessageBox::question(
        this, "Hapus soal",
        QString("Yakin ingin menghapus soal nomor %1?").arg(baris + 1));
    if (jawab != QMessageBox::Yes)
        return;

    m_kuis->hapusSoal(baris);   // otomatis memperbarui soal.txt    
    refreshTabel();
}

void AdminDashboardWidget::kosongkanForm() // untuk mengosongkan pertanyaan dan pilihan 
{
    m_editPertanyaan->clear();
    for (int i = 0; i < 4; ++i)
        m_editOpsi[i]->clear();
    m_grupKunci->button(0)->setChecked(true);
}
