/* GT PSP EBOOT 0x000eed38 - adapted operation */
#include "r2_leaf_ptr.h"

s32 r2_leafp_000eed38_get_short_0x8(GenObj_mech_lp_arg0_344a52 *arg)
{
  GenObj_mech_lp_000eed38_ptr *item;
  s32 status;
  s32 slot;
  s32 slot_b;
  float fvalue;
  slot_b = 0;
  if ((-1) < arg->f_8)
  {
    fvalue = GenBitsF32(((u32)( 1e+07f)));
    slot = ((s32)( arg->f_8));
    do
    {
      item = (void *)(((u8 *) GT_LOAD_P(void, arg->f_4_ptr)) + (slot * 0x40));
      status = (item->f_0 << 0x13) >> 0x13;
      if (GenMulF((float) item->f_c, (float) item->f_10) < fvalue)
      {
        slot_b = slot;
        fvalue = GenMulF((float) item->f_c, (float) item->f_10);
      }
      slot = status;
    }
    while ((-1) < status);
  }
  return slot_b;
}
