/* GT PSP EBOOT 0x000dd5bc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000dd5bc_op(s32 value, GenObj_rem_arg1_5a7a05 *value2)
{
  GenFrame_000dd5bc frame;
  GenObj_rem_000dd5bc_tmp *entry;
  GenObj_rem_000dd5bc_ptr *entry2;
  s32 count;
  entry2 = ((void *) GT_LOAD_P(GenObj_rem_000dd5bc_ptr, value2->f_780)) + (value * 8);
  entry2->f_0 = value;
  GT_STORE_P(entry2->f_4_ptr1 , value2);
  entry = ((void *) GT_LOAD_P(GenObj_rem_000dd5bc_tmp, value2->f_c0)) + (value * 0x2f8);
  gen_callee_a875ed_003304e0(((void *) value2) + 0xc8);
  gen_callee_e3f290_000e3f94(entry, entry->f_1c, 0, 0);
  gen_callee_bdf83c_0033057c(((void *) value2) + 0xc8);
  GT_STORE_P(frame.f_28 , (void *) gen_func_000db4f8);
  GT_STORE_P(frame.f_24 , entry2);
  gen_callee_660620_00316338(frame.f_30, ((void *) value2) + 0x718, &frame.f_28);
  if (GT_LOAD_P(GenObj_rem_000dd5bc_obj1, frame.f_2c) != 0)
  {
    count = GT_LOAD_P(GenObj_rem_000dd5bc_obj1, frame.f_2c)->f_4;
    GT_LOAD_P(GenObj_rem_000dd5bc_obj1, frame.f_2c)->f_4 = count - 1;
    if (count == 1)
    {
      GT_LOAD_FN(GenVfn_000dd5bc_1, GT_LOAD_P(GenVt_000dd5bc_obj1, GT_LOAD_P(GenObj_rem_000dd5bc_obj1, frame.f_2c)->f_0)->f_8)(GT_LOAD_P(GenObj_rem_000dd5bc_obj1, frame.f_2c));
      count = GT_LOAD_P(GenObj_rem_000dd5bc_obj1, frame.f_2c)->f_8;
      GT_LOAD_P(GenObj_rem_000dd5bc_obj1, frame.f_2c)->f_8 = count - 1;
      if (count == 1)
      {
        GT_LOAD_FN(GenVfn_000dd5bc_1, GT_LOAD_P(GenVt_000dd5bc_obj1, GT_LOAD_P(GenObj_rem_000dd5bc_obj1, frame.f_2c)->f_0)->f_c)(GT_LOAD_P(GenObj_rem_000dd5bc_obj1, frame.f_2c));
      }
    }
  }
  return;
}
