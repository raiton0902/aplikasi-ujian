#include <QApplication>
#include <QStackedWidget>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QPalette>
#include "kuis.h"
#include "IdentitasWidget.h"
#include "UjianWidget.h"
#include "HasilWidget.h"
#include "AdminLoginWidget.h"
#include "AdminDashboardWidget.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setStyle("Fusion");
    QPalette pal;
    pal.setColor(QPalette::Window, QColor("#F3F4F6"));
    pal.setColor(QPalette::WindowText, QColor("#1E293B"));
    pal.setColor(QPalette::Base, QColor("#FFFFFF"));
    pal.setColor(QPalette::Text, QColor("#1E293B"));
    pal.setColor(QPalette::Button, QColor("#E5E7EB"));
    pal.setColor(QPalette::ButtonText, QColor("#1E293B"));
    app.setPalette(pal);

    Kuis kuis;
    QStackedWidget stk;
    stk.setWindowTitle("Aplikasi Ujian & Kuis Luring");
    stk.resize(960,640);
    stk.setStyleSheet("QStackedWidget { background-color: #F3F4F6; }");

    HasilWidget *hasilPage = new HasilWidget(&stk);
    UjianWidget* ujianPage = new UjianWidget(&kuis, &stk, hasilPage);
    IdentitasWidget *identitasPage = new IdentitasWidget(&kuis, &stk, ujianPage);



    AdminLoginWidget *loginAdminPage = new AdminLoginWidget(&kuis);
    AdminDashboardWidget *adminDashPage = new AdminDashboardWidget(&kuis);


    
    QWidget *halamanLogin = new QWidget();
    halamanLogin->setObjectName("halamanLogin");
    halamanLogin->setAttribute(Qt::WA_StyledBackground, true);
    halamanLogin->setStyleSheet("#halamanLogin { background-color: #F3F4F6; }");
    QVBoxLayout *layLogin = new QVBoxLayout(halamanLogin);
    layLogin->setContentsMargins(0,0,0,24);
    layLogin->addWidget(loginAdminPage, 1);

    QPushButton *btnBalik = new QPushButton("Kembali ke Halaman Peserta");
    btnBalik->setMaximumWidth(240);
    btnBalik->setMinimumHeight(36);
    btnBalik->setStyleSheet("QPushButton { background-color: #E5E7EB; color: #1E293B; border: 1px solid #D1D5DB; border-radius: 6px; padding: 6px 14px; font-weight: bold; } QPushButton:hover { background-color: #D1D5DB; }");
    layLogin->addWidget(btnBalik, 0, Qt::AlignCenter);


    QObject::connect(hasilPage->btnKembali, &QPushButton::clicked, identitasPage, &IdentitasWidget::kembaliKeAwal);

    QObject::connect(btnBalik, &QPushButton::clicked, loginAdminPage, &AdminLoginWidget::kosongkan);
    QObject::connect(btnBalik, &QPushButton::clicked, identitasPage, &IdentitasWidget::kembaliKeAwal);

    QObject::connect(loginAdminPage, &AdminLoginWidget::loginBerhasil, adminDashPage, &AdminDashboardWidget::refreshTabel);
    QObject::connect(loginAdminPage, &AdminLoginWidget::loginBerhasil, identitasPage, &IdentitasWidget::pindahKeDashboard);

    QObject::connect(adminDashPage, &AdminDashboardWidget::keluar, loginAdminPage, &AdminLoginWidget::kosongkan);
    QObject::connect(adminDashPage, &AdminDashboardWidget::keluar, identitasPage, &IdentitasWidget::kembaliKeAwal);

    stk.addWidget(identitasPage);
    stk.addWidget(ujianPage);
    stk.addWidget(hasilPage);
    stk.addWidget(halamanLogin);
    stk.addWidget(adminDashPage);

    stk.setCurrentIndex(0);
    stk.show();

    return app.exec();
}
