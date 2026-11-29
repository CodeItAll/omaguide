QT += testlib quick quickcontrols2
CONFIG += c++17 testcase
SOURCES += omaguide_tests.cpp ../src/backend.cpp ../src/theme.cpp ../src/translator.cpp
HEADERS += ../src/backend.h ../src/theme.h ../src/translator.h
RESOURCES += ../src/resources.qrc
TARGET = omaguide_tests
