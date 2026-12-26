/* GT PSP EBOOT 0x000d476c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d476c_op(GenObj_rem_arg0_8f3694 *value, u32 value2)
{
  GenFrame_000d476c frame;
  s32 offset;
  void *handle;
  GenObj_rem_000d476c_ptr *entry;
  offset = gen_callee_000fa2a4(GT_LOAD_P(void, value->f_14));
  if ((offset == 0) && ((offset = gen_callee_000fa2ac(GT_LOAD_P(void, value->f_14)), offset == 0)))
  {
    entry = (void *) GT_LOAD_P(void, value->f_6b8_ptr);
    value->f_650 = value2;
    value->f_6b4 = 0;
    value->f_6b8 = 0;
    if (entry == 0)
    {
      handle = GT_LOAD_P(void, value->f_14);
    }
    else
    {
      offset = entry->f_4;
      entry->f_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_000d476c_1, GT_LOAD_P(GenVt_000d476c_ptr, entry->f_0)->f_8)(entry);
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_000d476c_1, GT_LOAD_P(GenVt_000d476c_ptr, entry->f_0)->f_c)(entry);
          handle = GT_LOAD_P(void, value->f_14);
        }
        else
        {
          handle = GT_LOAD_P(void, value->f_14);
        }
      }
      else
      {
        handle = GT_LOAD_P(void, value->f_14);
      }
    }
    gen_callee_000fab9c(handle, ((void *) value) + 0x6a4);
    if (value->f_6c8 == 0)
    {
      value->f_6f8 = 0;
      handle = gen_callee_0032a314(2, 0);
      handle = gen_callee_0032a134(handle);
      GT_STORE_P(frame.f_20 , gen_code_000d4764);
      GT_STORE_P(frame.f_1c , value);
      handle = gen_callee_0031796c(&frame.f_20, handle, 0);
      GT_STORE_P(value->f_6c8_ptr2 , (void *) handle);
    }
    value->f_700 = 0;
    value->f_704 = 0;
  }
  return;
}
