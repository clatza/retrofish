/* Retrofish: stub de mmap para consolas sin memoria virtual.
   Stockfish solo lo usa para tablas Syzygy, que en consola no existen. */
#ifndef RF_SYS_MMAN_H
#define RF_SYS_MMAN_H
#include <stddef.h>
#include <sys/types.h>
#define PROT_READ 1
#define MAP_SHARED 1
#define MAP_FAILED ((void*)-1)
static inline void* mmap(void*, size_t, int, int, int, off_t) { return MAP_FAILED; }
static inline int munmap(void*, size_t) { return 0; }
#define MADV_RANDOM 1
static inline int madvise(void*, size_t, int) { return 0; }
#endif
