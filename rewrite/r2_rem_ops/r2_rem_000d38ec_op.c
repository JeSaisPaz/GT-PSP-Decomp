/* GT PSP EBOOT 0x000d38ec - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000d38ec_op(GenObj_rem_arg0_f1d407 *value, void *value2, s32 value3)
{
  void *handle;
  s32 state;
  GenObj_rem_000d38ec_ptr *entry;
  s32 word;
  u32 result;
  s32 offset;
  handle = gen_callee_e44bbd_000d5e58(value);
  if (handle == 0)
  {
    return 0;
  }
  if (value->f_30 != 3)
  {
    return 1;
  }
  if (value->f_22 != '\0')
  {
    return 1;
  }
  if (value->f_640 == 0)
  {
    if ((value2 != 0) && ((handle = gen_callee_fcd66c_000d0c9c(value2), handle != 0)))
    {
      return 0;
    }
  }
  else
  {
    handle = gen_callee_6bab32_000e26c0(gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x640))));
    if (handle != 0)
    {
      value2 = 0;
    }
  }
  handle = 0;
  label_1:
  state = gen_callee_eb9453_000d72c8(value, handle);

  offset = 0;
  result = value->f_14c;
  do
  {
    entry = gen_callee_f2482e_000f4cc0(result, handle, offset);
    if (entry != 0)
    {
      if (value3 == 1)
      {
        if (state != 0)
        {
          GT_LOAD_FN(GenVfn_000d38ec_1, GT_LOAD_P(GenVt_000d38ec_ptr, entry->f_0)->f_5c)(entry, 1);
          goto label_2;
        }
        (void) word;
      }
      else
      {
        (void) word;
      }
      GT_LOAD_FN(GenVfn_000d38ec_1, GT_LOAD_P(GenVt_000d38ec_ptr, entry->f_0)->f_5c)(entry, 0);
    }
    label_2:
    offset = offset + 1;

    if (offset == 2)
      break;
    result = value->f_14c;
  }
  while (1);
  handle = ((void *) handle) + 1;
  if (handle == ((void *) 4))
  {
    handle = ((void *) value) + 4;
    if (value2 == 0)
    {
      if (value->f_640 != 0)
      {
        gen_callee_bcb076_000d1108(handle, ((void *) GT_LOAD_P(void, value->f_130)) + 0x5c);
      }
    }
    else
    {
      gen_callee_b0a118_000d0988(handle, value2);
      result = gen_callee_db5949_000d0cdc(handle);
      gen_callee_b04ee9_000d8974(value, result);
      gen_callee_c21ea0_000d1028(handle, ((void *) GT_LOAD_P(void, value->f_130)) + 0x5c);
    }
    gen_callee_54fbe3_000d1ed0(handle, 0, *(u32 *) (void *) (((u8 *) value) + 0x6c0), *(u32 *) (void *) (((u8 *) value) + 0x6c4), 0);
    entry = GT_LOAD_P(GenObj_rem_000d38ec_ptr, value->f_134);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_000d38ec_2, GT_LOAD_P(GenVt_000d38ec_ptr, entry->f_0)->f_28)(entry, handle);
    }
    gen_callee_57dc27_000d3744(value, 0);
    gen_callee_55ddcb_000d376c(value, 1);
    gen_callee_ddf0fb_000d38d8(value, 1);
    value->f_22_u8 = 1;
    return 1;
  }
  goto label_1;
}
