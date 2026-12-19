#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef i8 b8;
typedef i32 b32;

#define KiB(n) ((u64) << 10)
#define MiB(n) ((u64) << 20)
#define GiB(n) ((u64) << 30)

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

#define ARENA_BASE_POS (sizeof(Arena))

// these two lines below align the memory in accordance to the word size on a
// machine (4 bytes on 32-bit, 8 bytes on 64-bit)
// having unaligned memory requires the processor to read multiple "words".
// by aligning the memory, the processor reads straight from the new block,
// making it faster than unaligned memory
#define _ALIGN(n, p) (((u64)(n) + ((u64)(p) - 1)) & (~((u64)(p) - 1)))
#define ARENA_ALIGN (sizeof(void *))
