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
    explicit AdminLoginWidget(Kuis *kuis, QWidget *parent = nullptr);
    void kosongkan();               

signals:
    void loginBerhasil();

private slots:
    void onMasukClicked();
    void onTogglePassword();

private:
    Kuis        *m_kuis;
    QLineEdit   *m_editPassword;
    QPushButton *m_btnToggle;
    QPushButton *m_btnMasuk;
    QLabel      *m_lblError;
};

#endif 
