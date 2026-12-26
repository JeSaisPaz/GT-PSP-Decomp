TARGET = fontprobe
OBJS = main.o
BUILD_PRX = 1
CFLAGS = -O2 -G0 -Wall -mno-abicalls -fno-pic
LIBS = -lpspfont
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
