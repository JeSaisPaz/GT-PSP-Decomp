/* GT PSP EBOOT 0x000af01c - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000af01c_op(GenVtObj_rem_004bf0b8 *object, s32 value2, u32 value3)
{
  GenFrame_000af01c frame = {0};
  s32 *handle;
  void *handle2;
  s32 *handle3;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004bf0a0);
  GT_STORE_P(object->f_4 , gen_tbl_004bf0b8);
  object->f_8 = 0;
  GT_STORE_P(object->f_2dc , 0);
  object->f_2e0 = 0;
  if (value2 != 0)
  {
    object->f_2e0 = value2;
    handle = gen_callee_0036061c((value2 * 0x400) + 4);
    *handle = value2;
    if (value2 != 0)
    {
      offset = 0;
      handle3 = ((void *) handle) + 4;
      do
      {
        offset = offset + 1;
        gen_callee_000b0db4(handle3);
        handle3 = ((void *) handle3) + 1024;
      }
      while (value2 != offset);
    }
    GT_STORE_P(object->f_2dc , ((void *) handle) + 4);
  }
  GT_STORE_P(object->f_2e4 , 0);
  object->f_2e8 = 0;
  if (value2 != 0)
  {
    object->f_2e8 = value2;
    handle2 = gen_callee_0036061c(value2 << 2);
    GT_STORE_P(object->f_2e4 , handle2);
  }
  GT_STORE_P(object->f_2f0 , 0);
  object->f_2f4 = 0;
  if (value2 != 0)
  {
    object->f_2f4 = value2;
    handle2 = gen_callee_0036061c(((value2 + 0x1fU) >> 5) << 2);
    GT_STORE_P(object->f_2f0 , handle2);
  }
  object->f_2fc = 1;
  object->f_304 = 0x10000;
  object->f_30c = 0;
  object->f_300 = 0;
  object->f_308 = 0x1330e;
  object->f_2f8 = 0;
  gen_callee_000affc4(((void *) object) + 0x310, value2);
  object->f_329 = 2;
  object->f_324 = value3;
  object->f_328 = 0;
  object->f_32c = 0;
  object->f_330 = 0;
  frame.f_2c[0] = 0;
  gen_callee_003acc58(((void *) object) + 0x2cc, &object->f_2dc, frame.f_2c);
  frame.f_30 = 0;
  gen_callee_003acc78(GT_LOAD_P(u32, object->f_2e4), ((void *) GT_LOAD_P(u32, object->f_2e4)) + (object->f_2e8 * 4), &frame.f_30);
  GT_STORE_P(object->f_2ec , GT_LOAD_P(u32, object->f_2e4));
  gen_callee_00332018(GT_LOAD_P(u32, object->f_2f0), 0, ((object->f_2f4 + 0x1f) >> 5) << 2);
  object->f_32a = 0;
  return;
}
