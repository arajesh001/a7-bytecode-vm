#ifndef COMPILER_H
#define COMPILER_H

#include "ast.h"
#include "chunk.h"
#include <stdbool.h>

// tree --> bytecode, false = error (alr printed)
// CALLER owned tree AND chunk
bool compile(const Node* tree, Chunk* chunk);

#endif
