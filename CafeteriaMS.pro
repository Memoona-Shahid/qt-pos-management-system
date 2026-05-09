QT       += core gui widgets printsupport
CONFIG   += c++17
TARGET   = CafeteriaMS
TEMPLATE = app

SOURCES += \
    main.cpp \
    models/DataStore.cpp \
    views/LoginWindow.cpp \
    views/MainWindow.cpp \
    views/DashboardWidget.cpp \
    views/MenuWidget.cpp \
    views/OrderWidget.cpp \
    views/BillingWidget.cpp \
    views/CustomerWidget.cpp \
    views/ReportsWidget.cpp

HEADERS += \
    models/Models.h \
    models/DataStore.h \
    views/LoginWindow.h \
    views/MainWindow.h \
    views/DashboardWidget.h \
    views/MenuWidget.h \
    views/OrderWidget.h \
    views/BillingWidget.h \
    views/CustomerWidget.h \
    views/ReportsWidget.h \
    styles/Styles.h
