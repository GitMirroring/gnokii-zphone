OPIEDIR=/opt/Embedix/tools/arm-linux
QTDIR=/opt/Qtopia
QPEDIR=/opt/Qtopia/sharp

GPLUSPLUS=g++
CC=gcc
MOC=moc
UIC=uic

INCS = -I$(OPIEDIR)/include        -I$(QTDIR)/include           -I/usr/include/qte2           -I../gnokii/include            -I$(QPEDIR)/include

LIBS = -L$(QTDIR)/lib

CFLAGS = -c                    -pipe                  -DQWS                   -fno-exceptions          -fno-rtti                 -Wall                      -W                          -O2                          -fno-default-inline           -DNO_DEBUG

all: main

clean:
	/bin/rm -f *.o mainwin.moc.cpp smssend.moc.cpp 

main.o: main.cpp
	$(GPLUSPLUS) $(CFLAGS) $(LIBS) $(INCS) -o main.o main.cpp

mainwin.moc.cpp: mainwin.ui.h
	$(MOC) mainwin.ui.h > mainwin.moc.cpp

smssend.moc.cpp: smssend.ui.h
	$(MOC) smssend.ui.h > smssend.moc.cpp

mainwin.ui.o: mainwin.ui.cpp
	$(GPLUSPLUS) $(CFLAGS) $(LIBS) $(INCS) -o mainwin.ui.o mainwin.ui.cpp

mainwin.moc.o: mainwin.moc.cpp
	$(GPLUSPLUS) $(CFLAGS) $(LIBS) $(INCS) -o mainwin.moc.o mainwin.moc.cpp

smssend.ui.o: smssend.ui.cpp
	$(GPLUSPLUS) $(CFLAGS) $(LIBS) $(INCS) -o smssend.ui.o smssend.ui.cpp

smssend.moc.o: smssend.moc.cpp
	$(GPLUSPLUS) $(CFLAGS) $(LIBS) $(INCS) -o smssend.moc.o smssend.moc.cpp

main: main.o mainwin.ui.o mainwin.moc.o smssend.ui.o smssend.moc.o  
	$(GPLUSPLUS) -o main main.o mainwin.ui.o mainwin.moc.o smssend.ui.o smssend.moc.o  -L$(QPEDIR)/lib -lqpe -lqte -lgnokii
