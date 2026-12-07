# Retrofish · Dreamcast (KallistiOS)
# Uso: source /opt/toolchains/dc/kos/environ.sh && make
#   retrofish-bench.elf    benchmark de Stockfish 11 lite
#   retrofish-ajedrez.elf  juego de ajedrez con interfaz gráfica
BENCH = retrofish-bench.elf
AJEDREZ = retrofish-ajedrez.elf
SF = ../../engine/sf11
UI = ../../ui
SF_SRCS = $(filter-out $(SF)/main.cpp,$(wildcard $(SF)/*.cpp)) $(SF)/syzygy/tbprobe.cpp
SF_OBJS = $(SF_SRCS:.cpp=.o)
OBJS = main.o ajedrez.o $(UI)/motor.o $(UI)/juego.o $(SF_OBJS)

RF_FLAGS = -DRF_PAWN_ENTRIES=1024 -DRF_MATERIAL_ENTRIES=512 -DRF_SINGLE_CONTHIST -DRF_TT_KB=512 \
           -DRF_NO_MAIN -DRF_THREAD_STACK_KB=2048 -DRF_KOS_THREADS -DNDEBUG -DNO_PREFETCH
KOS_CPPFLAGS += -Iinclude -I$(SF) -I$(UI) $(RF_FLAGS) -O3 -std=gnu++11 -fno-strict-aliasing

all: $(BENCH) $(AJEDREZ)

include $(KOS_BASE)/Makefile.rules

$(UI)/juego.o: $(UI)/recursos.h

clean:
	-rm -f $(BENCH) $(AJEDREZ) $(OBJS)

$(BENCH): main.o $(SF_OBJS)
	kos-c++ -o $@ $^

$(AJEDREZ): ajedrez.o $(UI)/motor.o $(UI)/juego.o $(SF_OBJS)
	kos-c++ -o $@ $^

.PHONY: all clean
