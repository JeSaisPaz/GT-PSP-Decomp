/* GT PSP EBOOT 0x000a74a4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000a74a4_op(GenObj_rem_arg0_eb0c50 *value, GenObj_rem_arg1_295ae8 *value2, s32 value3)
{
  s8 state;
  u32 *handle;
  u32 word;
  if (value2 == 0)
  {
    if (value->f_43a == '\0')
    {
      if (value->f_43b == '\0')
      {
        return (u8) (0);
      }
      word = value->f_3dc;
      handle = ((void *) gen_code_00485cf8) + (value3 * 4);
    }
    else
    {
      word = value->f_3e8;
      handle = ((void *) gen_arru32_00485d08) + (value3 * 4);
    }
  }
  else
  {
    if (((u8) value->f_439) == '\0')
    {
      state = ((u8) value2->f_439);
    }
    else
    {
      if (value2 == GT_LOAD_P(void, value->f_3d4))
      {
        word = value->f_3cc;
        handle = ((void *) gen_code_00485cf8) + (value3 * 4);
        goto label_1;
      }
      state = ((u8) value2->f_439);
    }
    if ((state == '\0') || (value != GT_LOAD_P(void, value2->f_3d4)))
    {
      return (u8) (0);
    }
    word = value2->f_3d0;
    handle = ((void *) gen_arru32_00485d08) + (value3 * 4);
  }
  label_1:
  return (u8) (((*handle) & (1 << (word & 0x1f))) != 0);

}
