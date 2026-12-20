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
    void refreshTabel();            

signals:
    void keluar();                  
private slots:
    void onSimpanClicked();
    void onHapusClicked();

private:
    void kosongkanForm();

    Kuis           *m_kuis;
    QPlainTextEdit *m_editPertanyaan;
    QLineEdit      *m_editOpsi[4];
    QButtonGroup   *m_grupKunci;
    QPushButton    *m_btnSimpan;
    QLabel         *m_lblJumlah;
    QTableWidget   *m_tabel;
    QPushButton    *m_btnHapus;
};

#endif 
