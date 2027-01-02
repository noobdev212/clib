#include "clib/prand.h"

#include <limits.h>

#ifdef __unix__

#include <unistd.h>
#include <pthread.h>

#endif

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
static CLUINT seed = CLIB_DEFAULT_SEED;
static CLUINT mod = CLIB_DEFAULT_MOD;
static CLUINT multiplier = CLIB_DEFAULT_MULTIPLIER;
static CLUINT incrementer = CLIB_DEFAULT_INCREMENTER;

static CLUINT linear_congruence_generator() {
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

CLUINT clib_gen_seed() {
  CLUINT n, pid, seed, tick;

  static CLUINT word_count = 0;
  #ifdef PTHREAD
    static pthread_mutex_t wc_lock = PTHREAD_MUTEX_INITIALIZER;

    CLUINT _word_count;
    pthread_mutex_lock(&wc_lock);
    _word_count = word_count--;
    pthread_mutex_unlock(&wc_lock);
  #endif

  static const CLUINT magic_word = 0xfaceface;
  static const CLUINT half_word_size = CHAR_BIT * sizeof(CLUINT) / 2;

  // bind the range between [1, 15]
  // this shrinks based on the word counter
  // starting from 15 to 1 periods
  #ifdef PTHREAD
    n = 1 | (_word_count & 0x0f);
  #else
    n = 1 | (--word_count & 0x0f);
  #endif

  #ifdef UNISTD
    pid = (CLUINT)getpid();
  #endif
  pid ^= pid << half_word_size;
  pid ^= pid << n;

  tick = (CLUINT)time((time_t*)NULL);
  tick ^= (CLUINT)clock();
  tick ^= tick << half_word_size;
  tick ^= tick << n;

  #ifdef PTHREAD
    seed = tick ^ half_word_size ^ _word_count ^ magic_word;
  #else
    seed = tick ^ half_word_size ^ word_count ^ magic_word;
  #endif

  return seed;
}
