include ../Makefile.inc

all: libanyapplet.so.1.0.0

clean:
	rm anyapplet.o anyappletimpl.o anyapplet.moc.o libanyapplet.so.1.0.0 anyapplet.moc.cpp

anyapplet.moc.cpp: anyapplet.h
	$(MOC) anyapplet.h > anyapplet.moc.cpp

libanyapplet.so.1.0.0: anyapplet.o anyappletimpl.o anyapplet.moc.o
	$(GPLUSPLUS) --shared -o libanyapplet.so.1.0.0 anyapplet.o anyappletimpl.o anyapplet.moc.o -L$(QPEDIR)/lib -lqpe -lqte -lgnokii

anyapplet.o: anyapplet.cpp
	$(GPLUSPLUS) $(CFLAGS) $(LIBS) $(INCS) -o $@ $<

anyappletimpl.o: anyappletimpl.cpp
	$(GPLUSPLUS) $(CFLAGS) $(LIBS) $(INCS) -o $@ $<

anyapplet.moc.o: anyapplet.moc.cpp
	$(GPLUSPLUS) $(CFLAGS) $(LIBS) $(INCS) -o $@ $<
