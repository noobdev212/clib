#ifndef CLIB_TEST_MACRO_H
#define CLIB_TEST_MACRO_H

#define LEVEL_1 1
#define LEVEL_2 2

// allow all printf
#ifndef LOG_LEVEL
  #define LOG_LEVEL LEVEL_2
#endif

#if defined(LOG_LEVEL) && (LOG_LEVEL >= LEVEL_1)
  #define info printf
  #if (LOG_LEVEL >= LEVEL_2)
    #define debug printf
  #else
    #define debug //
  #endif
#else
  #define info //
  #define debug //
#endif

// increasing monotone sequence
#define seq(a, b, c) for (int i = a; i < b; i += c)
// decreasing monotone sequence
#define iseq(a, b, c) for (int i = a; i > b; i -= c)

#endif
