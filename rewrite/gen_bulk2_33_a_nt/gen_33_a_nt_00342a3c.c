/* GT PSP EBOOT 0x00342a3c - install the vtable, clear embedded state and release the object */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_00342a3c(GenObj_33_a_nt_arg0_9eba0d *object)
{
  u8 *base = (u8 *)object;
  /* The original touched the range at base+0x489c only through an empty eight-step
     loop with no observable memory or call effect; the initialization calls remain. */
  GT_STORE_P(object->f_0 , gen_tbl_004d6ab8);
  gen_callee_00342880(object);
  gen_callee_00324dc4(base + 0x48);
  gen_callee_003446a8(object);
  gen_callee_00360654(object);
  return;
}
