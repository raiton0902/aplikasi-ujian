QT += widgets

CONFIG += c++17
TEMPLATE = app
TARGET = aplikasi-ujian
DESTDIR = $$OUT_PWD

win32 {
    QMAKE_POST_LINK += $$QMAKE_COPY $$shell_quote($$shell_path($$PWD/soal.txt)) $$shell_quote($$shell_path($$OUT_PWD/soal.txt))
}

SOURCES += \
    main.cpp \
    AdminLoginWidget.cpp \
    AdminDashboardWidget.cpp

HEADERS += \
    AdminDashboardWidget.h \
    HasilWidget.h \
    IdentitasWidget.h \
    kuis.h \
    AdminLoginWidget.h \
    soal.h \
    UjianWidget.h
