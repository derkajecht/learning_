/*
   a mix of reading Ryan Fleury's & Ginger Bill's articles and watching
   MagicalBat's and VoxelRift's videos on Arenas
*/
#include "general.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	u8 *backing;
	u64 capacity;
	u64 cur_pos;
	u64 prev_pos;
} Arena;

typedef struct {
	Arena *arena;
	u64 cur_pos;
	u64 prev_pos;
} Temp_Arena;

Arena arena_init(u64 capacity) {
	u8 *buf = malloc(capacity);
	return (Arena){.backing = buf,
				   .capacity = buf ? capacity : 0,
				   .cur_pos = 0,
				   .prev_pos = 0};
}

// allocating memory inside an arena is just moving the pos/offset - this is
// O(1)
void *arena_push(Arena *a, u64 size) {
	// current position rounded to power of 2
	u64 pos_aligned = _ALIGN(a->cur_pos, ARENA_ALIGN);

	if (pos_aligned > a->capacity || size > a->capacity - pos_aligned) {
		return NULL; // out of space in this arena
	}

	void *ptr = a->backing + pos_aligned;
	a->prev_pos = pos_aligned; // track prev_pos - helps with popping
	a->cur_pos = pos_aligned + size;

	// zero new memory by default
	memset(ptr, 0, size);

	return ptr;
}

// an idea to pop from the arena - surely its just moving the cur_pos to
// prev_pos only able to call this once. is there a way around this???
void arena_pop(Arena *a) {
	if (a->prev_pos > 1) {
		a->cur_pos = a->prev_pos;
	}
	a->prev_pos = 0;
}

// keeps the same backing buffer, but resets the pointers
void arena_clear(Arena *a) {
	a->cur_pos = 0;
	a->prev_pos = 0;
}

// destroys the arena - frees the backing buffer and resets all pointers
void arena_destroy(Arena *a) {
	free(a->backing);
	a->backing = NULL;
	a->capacity = 0;
	a->cur_pos = 0;
	a->prev_pos = 0;
}

Temp_Arena temp_arena_init(Arena *a) {
	Temp_Arena temp;
	temp.arena = a;
	temp.cur_pos = a->cur_pos;
	temp.prev_pos = a->prev_pos;
	return temp;
}

void temp_arena_end(Temp_Arena temp) {
	temp.arena->cur_pos = temp.cur_pos;
	temp.arena->prev_pos = temp.prev_pos;
}
