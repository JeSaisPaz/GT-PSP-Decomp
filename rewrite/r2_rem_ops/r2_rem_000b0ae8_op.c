/* GT PSP EBOOT 0x000b0ae8 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000b0ae8_op(GenObj_rem_arg0_a8be05 *value, GenObj_rem_arg1_570bc0 *object2)
{
  GenFrame_000b0ae8 frame = {0};
  void *handle;
  s32 state;
  s32 state2;
  GenObj_rem_000b0ae8_ptr *entry;
  void *handle2;
  handle2 = ((void *) value) + 0x3c;
  entry = GT_LOAD_P(GenObj_rem_000b0ae8_ptr, value->f_4);
  handle = gen_callee_000b0384(object2->f_8);
  GT_STORE_P(value->f_38 , handle);
  gen_callee_00332018(handle2, 0, 0xb4);
  value->f_1b8 = 0;
  value->f_1c0 = 0;
  value->f_1c4 = 0;
  value->f_1bc = 0;
  value->f_1c8 = 0;
  value->f_1d0 = 0;
  value->f_1d4 = 0;
  value->f_1cc = 0;
  value->f_1d8 = 0;
  value->f_1dc = 0;
  value->f_1e4 = 0;
  value->f_1e8 = 0;
  value->f_1e0 = 0;
  value->f_1f0 = 0;
  value->f_1f4 = 0;
  value->f_1ec = 0;
  value->f_1fc = 0;
  value->f_200 = 0;
  value->f_1f8 = 0;
  value->f_208 = 0;
  value->f_20c = 0;
  value->f_204 = 0;
  value->f_214 = 0;
  value->f_218 = 0;
  value->f_210 = 0;
  value->f_220 = 0;
  value->f_224 = 0;
  value->f_21c = 0;
  value->f_22c = 0xffff;
  value->f_228 = 0xffff;
  value->f_22a = 0xffff;
  state = object2->f_0;
  state2 = object2->f_4;
  frame.f_38 = gen_callee_000ad99c(entry);
  frame.f_34 = object2->f_8;
  value->f_3fc = (s8) object2->f_c;
  frame.f_40 = state;
  frame.f_3c = state2;
  if (((state != 0) && (state2 != 0)) && (frame.f_38 != 0))
  {
    state = GT_LOAD_FN(GenVfn_000b0ae8_1, GT_LOAD_P(GenVt_000b0ae8_ptr, entry->f_0)->f_5c)(entry, object2->f_c);
    if (state != 0)
    {
      handle = gen_callee_000ad9e8(entry);
      gen_callee_000b744c(handle2, state, &frame.f_40, handle, object2->f_c);
    }
    gen_callee_000b15ec(&value->f_1b8, &frame.f_40);
  }
  gen_callee_000b2664(((void *) value) + 0x260);
  value->f_14 = frame.f_34;
  value->f_c = frame.f_3c;
  value->f_8 = frame.f_40;
  value->f_10 = frame.f_38;
  handle = gen_callee_000ad9e8(entry);
  GT_STORE_P(value->f_30 , &value->f_1b8);
  GT_STORE_P(value->f_1c , handle2);
  GT_STORE_P(value->f_2c , ((void *) value) + 0x260);
  GT_STORE_P(value->f_18 , handle);
  GT_STORE_P(value->f_28 , ((void *) value) + 0xf0);
  gen_callee_000b0894(value);
  return;
}
