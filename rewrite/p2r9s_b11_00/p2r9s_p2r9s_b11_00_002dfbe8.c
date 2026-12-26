/* GT PSP EBOOT 0x002dfbe8 - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002dfbe8(u32 value, u32 *object2)
{
  s32 state;
  u32 index;
  index = *object2;
  state = fn_sgxseq_002dec98(value, gen_str_0048d518);
  if ((state != 0) && (index < 0x16))
  {
    ((u32 (*)(u32, void *)) ((__INTPTR_TYPE__) (*((GenCode ) GT_LOAD_P(u8, gen_tbl_004dbca0[index])))))(state, object2);
  }
  return;
}
