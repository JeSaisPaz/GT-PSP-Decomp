/* GT PSP EBOOT 0x002bd770 - leaf helper */
#include "r5_up115.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

float r5_up115_002bd770(GenObj_up115_arg0_77443c *source)
{
#if defined(__mips__)
  float outcome;
  __asm__ volatile(
      "lwc1 $f0, 64($4)\n\t"
      "cvt.s.w $f1, $f0\n\t"
      ".set push\n\t"
      ".set noat\n\t"
      "lui $at, 0x3780\n\t"
      "mtc1 $at, $f0\n\t"
      ".set pop\n\t"
      "mul.s %0, $f1, $f0"
      : "=f" (outcome) : : "$f0", "$f1", "$at");
  (void) source;
  return outcome;
#else
  return gt_fpu_mul(gt_fpu_cvt_s_w(source->f_40), 1.5258789e-05f);
#endif
}
