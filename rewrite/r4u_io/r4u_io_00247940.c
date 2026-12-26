/* GT PSP EBOOT 0x00247940 - leaf helper */
#include "r4u_io.h"

void r4u_io_00247940(u32 *object, s32 value2, R4uObj_00247940_object3 *object3)
{
  R4uFrame_00247940 frame;
  s32 state;
  u32 result;
  R4uObj_00247940_ptr *entry;
  u8 result2;
  if (0 < value2)
  {
    result2 = 0;
    if (1 < value2)
    {
      entry = GT_LOAD_P(R4uObj_00247940_ptr, object3->f_4);
      if (entry == 0)
      {
        r4u_callee_00257b7c(r4u_str_004aad38);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R4uVt_00247940_ptr, entry->f_0);
      }
      state = GT_LOAD_FN(R4uVfn_00247940_1, GT_LOAD_P(R4uVt_00247940_ptr, entry->f_0)->f_3c)(entry);
      result2 = state != 0;
    }
    entry = GT_LOAD_P(R4uObj_00247940_ptr, object3->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R4uVt_00247940_ptr, entry->f_0);
    }
    GT_LOAD_FN(R4uVfn_00247940_2, GT_LOAD_P(R4uVt_00247940_ptr, entry->f_0)->f_c)(frame.f_28, entry);
    result = r4u_callee_0030b0e8(GT_LOAD_P(u8, frame.f_28[0]), result2);
    r4u_callee_00281b1c(&frame.f_2c, result);
    if (object != (&frame.f_2c))
    {
      r4u_callee_00257ad8(object, frame.f_2c);
    }
    r4u_callee_002579ec(&frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_30);
    }
  }
  return;
}
