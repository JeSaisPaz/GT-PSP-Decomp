/* GT PSP EBOOT 0x00350474 - leaf helper */
#include "gen_bulk2_33_d.h"

u32 gen_33_d_00350474(const float *corner0, const float *corner1)
{
#if defined(__mips__)
  /* 0x351bc0 takes the corners in VFPU C000 and C010 on the PSP */
  __asm__ volatile("lv.s S000.s, 0(%0)\n\tlv.s S001.s, 4(%0)\n\tlv.s S002.s, 8(%0)\n\t"
                   "lv.s S010.s, 0(%1)\n\tlv.s S011.s, 4(%1)\n\tlv.s S012.s, 8(%1)"
                   : : "r"(corner0), "r"(corner1) : "memory");
#endif
  return gen_callee_00351bc0(gen_arru8_005690e0, corner0, corner1);
}
