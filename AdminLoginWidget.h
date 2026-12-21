#ifndef ADMINLOGINWIDGET_H
#define ADMINLOGINWIDGET_H

#include <QWidget>
#include "kuis.h"

class QLineEdit;
class QLabel;
class QPushButton;


class AdminLoginWidget : public QWidget {
    Q_OBJECT
public:
    explicit AdminLoginWidget(Kuis *kuis, QWidget *parent = nullptr); // Membuat halaman login
    void kosongkan();   
    // mengosongkan kolom password dan hide pesan error           

signals:
    void loginBerhasil();

private slots: 
    void onMasukClicked(); // jalan saat "Masuk Dashboard" ditekan
    void onTogglePassword();// jalan saat tombol "Tampilkan/Sembunyikan" ditekan

private:
    Kuis        *m_kuis; // objek backend
    QLineEdit   *m_editPassword; // kolom input password
    QPushButton *m_btnToggle; // tampilkan/sembunyikan password
    QPushButton *m_btnMasuk; // masuk dashboard
    QLabel      *m_lblError; // pesan error merah yg awalnya tersembunyi
};

#endif 
