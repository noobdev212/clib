#include "clib/prand.h"
#include "macro.h"
#include <stdio.h>
#include <assert.h>

void test_random() {
  // configure changes to psuedo-random
  clib_set_seed(0);
  cn_clib_random();

  CLUINT random[20] = {0};
  info("---Checking of random values---\n");
  seq(0, 20, 1) {
    random[i] = clib_random();
    info("[%d]: %zu\n", i, random[i]);
  }

  clib_set_seed(0);
  cn_clib_random();
  info("used seed: %zu\n", clib_get_seed());
  info("---Verifying sequence ---\n");
  seq(0, 20, 1) { 
    CLUINT num = clib_random();
    info("[%d]: old %zu - new %zu \n", i, random[i], num);
    assert(random[i] == num);
  }

}

void test_seed() {
  // set random seed
  clib_set_seed(clib_gen_seed());
  info("generated seed: %zu\n", clib_get_seed());

  CLUINT seeds[100000] = {0};
  info("---Checking of unique seeds---\n");
  CLUINT dup = 0;
  seq(0, 100000, 1) {
    clib_set_seed(clib_gen_seed());

    if (i > 0) {
      int j = i-1;
      CLUINT seed = clib_get_seed();
      while (j > -1 && seeds[j] != seed) {
        j--;
      }
      if (j > -1) {
        dup++;
      }
    }

    seeds[i] = clib_get_seed();
  }

  info("duplicates: %zu\n", dup);
}

int main() {
  test_seed();
  test_random();
}
