/* GT PSP EBOOT 0x002f4ab0 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f4ab0(GenObj_2c_g_arg0_febbf7 *value)
{
  u16 word;
  s32 offset;
  s32 offset2;
  s32 offset3;
  offset = gen_callee_002f3fec(value);
  if (offset != 0)
  {
    if (value->f_48 == 0)
    {
      offset = value->f_4c;
    }
    else
    {
      gen_callee_002f35a0(gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x48))));
      offset = value->f_4c;
    }
    if (offset == 0)
    {
      offset = value->f_38;
    }
    else
    {
      gen_callee_002f8a04(gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4c))));
      offset = value->f_38;
    }
    if (offset == 0)
    {
      offset = value->f_a8;
    }
    else
      if (value->f_14 == 0)
    {
      offset = value->f_a8;
    }
    else
    {
      offset3 = 0;
      offset2 = 0;
      while (1)
      {
        gen_callee_002f4a50(offset + offset2);
        offset3 = offset3 + 1;
        offset2 = offset2 + 0x30;
        if (((s32) ((u32) value->f_14_u16)) <= offset3)
          break;
        offset = value->f_38;
      }

      offset = value->f_a8;
    }
    if (offset == 0)
    {
      word = value->f_e;
    }
    else
      if (value->f_14 == 0)
    {
      word = value->f_e;
    }
    else
    {
      offset2 = 0;
      while (1)
      {
        gen_callee_0034f7bc(offset + (offset2 * 0x20));
        offset2 = offset2 + 1;
        if (((s32) ((u32) value->f_14_u16)) <= offset2)
          break;
        offset = value->f_a8;
      }

      word = value->f_e;
    }
    value->f_e = word & 0x7fff;
  }
  return;
}
