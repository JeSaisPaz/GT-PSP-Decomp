/* GT PSP EBOOT 0x000a02bc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000a02bc(GenObj_front_08_arg0_40925b *object, GenObj_front_08_arg1_b6dbaa *object2)
{
  GenFrame_000a02bc frame;
  GenObj_front_08_000a02bc_ptr *entry;
  float *handle;
  s32 count;
  float fvalue;
  float fvalue2;
  float fvalue3;
  if (object2 == 0)
  {
    if (object->f_18 == 0)
    {
      gen_callee_ca6122_0034a648(frame.f_60);
      GT_LOAD_FN(GenVfn_000a02bc_1, GT_LOAD_P(GenVt_000a02bc_object, object->f_0)->f_30)(object, frame.f_60);
      object->f_2b8 = GenBitsF32((u32) 0);
      object->f_2c4 = GenBitsF32((u32) 0);
      object->f_2bc = GenBitsF32((u32) 0);
      object->f_2c0 = GenBitsF32((u32) 0);
      object->f_2c8 = GenBitsF32((u32) 0);
      object->f_2d4 = 0;
      object->f_2cc = GenBitsF32((u32) 0);
      object->f_2d0 = GenBitsF32((u32) 0);
    }
    else
    {
      fvalue = gen_callee_af8543_00152184(0, object->f_18);
      object->f_2a8 = fvalue;
      fvalue = gen_callee_752a2c_00152098(0, object->f_18);
      object->f_2ac = fvalue;
      fvalue = gen_callee_61bda8_0015201c(0, object->f_18);
      object->f_2b0 = fvalue;
      fvalue = gen_callee_af8543_00152184(0, object->f_18);
      fvalue2 = gen_callee_752a2c_00152098(0, object->f_18);
      fvalue3 = gen_callee_61bda8_0015201c(0, object->f_18);
      object->f_2b8 = fvalue;
      object->f_2bc = fvalue2;
      object->f_2c4 = GenBitsF32((u32) 0);
      object->f_2c0 = fvalue3;
      fvalue = gen_callee_561a34_00152200(0, object->f_18);
      fvalue2 = gen_callee_d3279e_001522d0(0, object->f_18);
      fvalue3 = gen_callee_6329a8_00152268(0, object->f_18);
      object->f_2c8 = fvalue;
      object->f_2cc = fvalue2;
      object->f_2d0 = fvalue3;
      object->f_2d4 = 0;
    }
  }
  else
  {
    count = 0;
    entry = (void *) object;
    handle = (void *) object2;
    do
    {
      fvalue2 = *handle;
      count = count + 1;
      handle = handle + 1;
      entry->f_278 = fvalue2;
      entry = ((void *) entry) + 4;
    }
    while (count != 0x10);
    fvalue3 = object2->f_34;
    fvalue2 = object2->f_38;
    fvalue = object2->f_3c;
    object->f_2b8 = object2->f_30;
    object->f_2c4 = fvalue;
    object->f_2bc = fvalue3;
    object->f_2c0 = fvalue2;
  }
  return;
}
