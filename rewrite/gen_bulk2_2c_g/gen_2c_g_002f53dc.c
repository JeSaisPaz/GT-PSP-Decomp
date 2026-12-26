/* GT PSP EBOOT 0x002f53dc - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f53dc(GenObj_2c_g_arg0_2961b0 *value, GenObj_2c_g_arg1_e9f35b *object2, void *value3, u32 value4)
{
  GenObj_2c_g_002f53dc_tmp *entry;
  s32 offset;
  GT_STORE_P(object2->f_0 , value);
  object2->f_4 = 0;
  object2->f_8 = 0;
  object2->f_18 = 0;
  object2->f_20 = 0;
  object2->f_1c = 0;
  object2->f_28 = 0;
  if (value->f_1e != 0)
  {
    offset = 0;
    entry = GT_LOAD_P(GenObj_2c_g_002f53dc_tmp, value->f_58);
    while (1)
    {
      entry = ((void *) entry) + (offset * 8);
      gen_callee_00332018(GT_LOAD_P(void, object2->f_10) + (((u32) entry->f_6) * 4), 0, ((u32) entry->f_4) << 2);
      offset = offset + 1;
      if (((s32) ((u32) value->f_1e_u16)) <= offset)
        break;
      entry = GT_LOAD_P(GenObj_2c_g_002f53dc_tmp, value->f_58);
    }

  }
  gen_callee_002f40bc(value, 0, object2);
  gen_callee_00332018(GT_LOAD_P(void, object2->f_14), 0, ((u32) value->f_1e_u16) << 2);
  gen_callee_002f52e8(value, object2, value3, value4);
  object2->f_22 = 0;
  return;
}
