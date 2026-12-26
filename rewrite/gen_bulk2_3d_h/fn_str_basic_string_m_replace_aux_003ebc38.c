/* GT PSP EBOOT 0x003ebc38 - leaf helper */
#include "gen_bulk2_3d_h.h"

GenObj_3d_h_arg0_9eba0d *fn_str_basic_string_m_replace_aux_003ebc38(GenObj_3d_h_arg0_9eba0d *object, s32 value2, s32 value3, u32 value4, u32 value5_word)
{
  s8 value5 = (s8) value5_word;
  if ((0x3ffffffcU - ((*((s32 *) (((void *) GT_LOAD_P(void, object->f_0)) + (-0xc)))) - value3)) < value4)
  {
    gen_callee_00356ddc(gen_str_0049f938);
  }
  gen_callee_0038234c(object, value2, value3, value4);
  if (value4 != 0)
  {
    if (value4 == 1)
    {
      *((s8 *) (((void *) GT_LOAD_P(void, object->f_0)) + value2)) = value5;
    }
    else
    {
      gen_callee_00332018(((void *) GT_LOAD_P(void, object->f_0)) + value2, (s32) value5, value4);
    }
  }
  return object;
}
