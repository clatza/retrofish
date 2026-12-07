# Retrofish · Dreamcast (KallistiOS)
# Uso: source /opt/toolchains/dc/kos/environ.sh && make
TARGET = retrofish-bench.elf
SF = ../../engine/sf11
SF_SRCS = $(filter-out $(SF)/main.cpp,$(wildcard $(SF)/*.cpp)) $(SF)/syzygy/tbprobe.cpp
OBJS = main.o $(SF_SRCS:.cpp=.o)

RF_FLAGS = -DRF_PAWN_ENTRIES=1024 -DRF_MATERIAL_ENTRIES=512 -DRF_SINGLE_CONTHIST -DRF_TT_KB=512 \
           -DRF_NO_MAIN -DRF_THREAD_STACK_KB=2048 -DRF_KOS_THREADS -DNDEBUG -DNO_PREFETCH
KOS_CPPFLAGS += -Iinclude -I$(SF) $(RF_FLAGS) -O3 -std=gnu++11 -fno-strict-aliasing

all: rm-elf $(TARGET)

include $(KOS_BASE)/Makefile.rules

clean: rm-elf
	-rm -f $(OBJS)

rm-elf:
	-rm -f $(TARGET)

$(TARGET): $(OBJS)
	kos-c++ -o $(TARGET) $(OBJS)

run: $(TARGET)
	$(KOS_LOADER) $(TARGET)

.PHONY: all clean rm-elf run
