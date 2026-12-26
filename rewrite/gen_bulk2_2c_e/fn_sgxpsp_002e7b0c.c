/* GT PSP EBOOT 0x002e7b0c - leaf helper */
#include "gen_bulk2_2c_e.h"

u32 fn_sgxpsp_002e7b0c(GenObj_2c_e_arg0_4a7493 *object, u32 value2, u32 value3, u32 value4, s32 value5, u32 value6, u32 value7)
{
  s32 offset;
  u32 result;
  s8 *handle;
  object->f_4 = value2;
  object->f_c = 0xffffffff;
  object->f_14 = value4;
  object->f_18 = value6;
  object->f_1c = value7;
  object->f_8 = value3;
  object->f_10 = value5;
  offset = gen_callee_002d44b4((value5 * 8) + 0x40, 1);
  object->f_20 = offset;
  if (offset == 0)
  {
    if ((gen_data_004dbb3c & 1) == 0)
    {
      offset = object->f_20;
      goto label_1;
    }
    handle = (void *) gen_str_0048dfac;
    result = 0x42a;
  }
  else
  {
    object->f_24 = (offset + 0x3fU) & 0xffffffc0;
    offset = sceKernelCreateThread(gen_str_0048dfc8, gen_code_002e7d10, value3, gen_data_0053db64, 0, 0);
    object->f_c = offset;
    if (offset < 0)
    {
      if ((gen_data_004dbb3c & 1) == 0)
      {
        offset = object->f_20;
        goto label_1;
      }
      handle = (void *) gen_str_0048dff4;
      result = 0x43a;
    }
    else
    {
      offset = sceKernelStartThread(offset, 0x28, object);
      if (offset == 0)
      {
        object->f_0 = 1;
        return 1;
      }
      if ((gen_data_004dbb3c & 1) == 0)
      {
        offset = object->f_20;
        goto label_1;
      }
      handle = (void *) gen_str_0048dfd8;
      result = 0x440;
    }
  }
  gen_callee2_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, result, handle);
  offset = object->f_20;
  label_1:
  if (offset != 0)
  {
    gen_callee_002d45c8(offset);
    object->f_24 = 0;
    object->f_20 = 0;
  }

  if ((-1) < ((s32) object->f_c))
  {
    sceKernelDeleteThread(*((u32 *) (((void *) object) + 0xc)));
    object->f_c = 0xffffffff;
  }
  return 0;
}
