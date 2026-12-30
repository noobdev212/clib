#include "clib/prand.h"

#define CLIB_DEFAULT_SEED 0
#define CLIB_DEFAULT_MOD 0x7fffffff // 2^31 - 1
#define CLIB_DEFAULT_MULTIPLIER 1103515245
#define CLIB_DEFAULT_INCREMENTER 12345

// we do not define parameters to function declaration becuase
// it's my preference :D
_py_CLIBRandom clib_random_payload = {
  .state = CLIB_LINEAR_CONGRUENCE,
  .seed = CLIB_DEFAULT_SEED,
  .mod = CLIB_DEFAULT_MOD,
  .mult = CLIB_DEFAULT_MULTIPLIER,
  .inc = CLIB_DEFAULT_INCREMENTER,
};

// this would be used as constants by all algorithms for
// the next sequence needed of random numbers
static size_t seed = CLIB_DEFAULT_SEED;
static size_t mod = CLIB_DEFAULT_MOD;
static size_t multiplier = CLIB_DEFAULT_MULTIPLIER;
static size_t incrementer = CLIB_DEFAULT_INCREMENTER;

static size_t linear_congruence_generator() {
  seed = (seed * multiplier + incrementer) & mod;
  return seed;
}

clib_random_fn clib_random = &linear_congruence_generator;

// this is to handle scenarios like multithreading
// which would be called by cn_clib_random
void _cn_clib_random_ctx(const _py_CLIBRandom *cfg) {
  // if algorithm is configured, update function pointer accordingly
  switch (cfg->state) {
    case CLIB_LINEAR_CONGRUENCE:
      clib_random = &linear_congruence_generator;
      break;
    default:
      clib_random = &linear_congruence_generator;
  }

  seed = cfg->seed;
  mod = cfg->mod;
  multiplier = cfg->mult;
  incrementer = cfg->inc;
}


void cn_clib_random() {
  _cn_clib_random_ctx(&clib_random_payload);
}

