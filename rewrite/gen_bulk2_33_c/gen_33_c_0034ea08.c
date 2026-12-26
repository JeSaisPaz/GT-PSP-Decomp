/* GT PSP EBOOT 0x0034ea08 - leaf helper */
#include "gen_bulk2_33_c.h"

/* the 32-bit word is forwarded unchanged; the 00354c9c definition keeps the low half */
extern void p2r5_p2r5_b13_00_00354c9c(u32 value, u32 value2, s32 value3, u32 value4);

u32 gen_33_c_0034ea08(GenObj_33_c_arg0_b293d0 *object)
{
  p2r5_p2r5_b13_00_00354c9c(object->f_0, object->f_4, object->f_8, object->f_c);
  gen_callee_0034e958(object);
  return 1;
}
