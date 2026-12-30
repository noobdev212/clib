#ifndef CLIB_PRAND_H
#define CLIB_PRAND_H

#include <stddef.h>

typedef size_t (*clib_random_fn)(void);

// a list of all possible const in random for the following:
// - errors
// - configuration
// - options
//
// en prefix stands for enum
typedef enum {
  CLIB_LINEAR_CONGRUENCE
} en_clib_random;

// handles all possible parameters
// to be used by random
//
// py prefix stands for Payload
typedef struct {
  en_clib_random state;
  size_t seed;
  size_t mod;
  size_t mult;
  size_t inc;
} _py_CLIBRandom;

// we do not define parameters to function declaration becuase
// it's my preference :D
extern _py_CLIBRandom clib_random_payload;

// this function utilizes flags defined in prand.c
// with additional steps
//
// cn prefix stands for config
void cn_clib_random();

// this will call the random function algorithm
extern clib_random_fn clib_random;

#endif
