#include "clib/prand.h"
#include <stdio.h>

void test_func() {
  // configure changes to psuedo-random
  cn_clib_random();

  for (int i = 0; i < 20; i++) {
    printf("%zu \n", clib_random());
  }

}

int main() {
  test_func();
}
