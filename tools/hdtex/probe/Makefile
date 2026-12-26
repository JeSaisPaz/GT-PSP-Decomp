TARGET = hdprobe
OBJS = probe.o
CFLAGS = -O2 -Wall
LIBS = -lpspgu
BUILD_PRX = 1
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = hdprobe
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

# PPSSPP keeps per-game behaviour by disc ID, so the probe runs from a disc image under the game's ID.
UMD.SFO: EBOOT.PBP
	mksfoex -s CATEGORY=UG -s DISC_ID=UCES01245 hdprobe UMD.SFO
