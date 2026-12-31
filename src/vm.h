#ifndef VM_H
#define VM_H

#include "chunk.h"
#include <stdbool.h>

// runs the bytecode, false = runtime error (alr printed)
// CALLER owns chunk
bool run(const Chunk* chunk);

#endif
