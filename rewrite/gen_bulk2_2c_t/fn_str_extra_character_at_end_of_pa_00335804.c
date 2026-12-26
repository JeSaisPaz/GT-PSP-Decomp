/* GT PSP EBOOT 0x00335804 - leaf helper */
#include "gen_bulk2_2c_t.h"

GenObj_2c_t_arg0_f56abc *fn_str_extra_character_at_end_of_pa_00335804(GenObj_2c_t_arg0_f56abc *object, GenObj_2c_t_arg1_2a50a9 *value2, u32 value3)
{
  GenFrame_00335804 frame;
  value2->f_4 = value3;
  value2->f_8 = value3;
  frame.f_20 = gen_callee2_00335148(value2);
  gen_callee_003356d4(frame.f_1c, value2, &frame.f_20);
  if (frame.f_20 == 0xd)
  {
    GT_STORE_P(object->f_0 , gen_tbl_004d68f8);
    GT_STORE_P(object->f_4 , GT_LOAD_P(GenObj_2c_t_GenObjNest_00335804_1, frame.f_18));
    if (GT_LOAD_P(GenObj_2c_t_GenObjNest_00335804_1, frame.f_18) != 0)
    {
      GT_STORE_P(GT_LOAD_P(GenObj_2c_t_GenObjNest_00335804_1, frame.f_18)->f_4 , GT_LOAD_P(void, GT_LOAD_P(GenObj_2c_t_GenObjNest_00335804_1, frame.f_18)->f_4) + 1);
    }
    GT_STORE_P(object->f_0 , gen_tbl_004d6908);
  }
  else
  {
    gen_callee_003348d4(gen_str_004b15dc);
    GT_STORE_P(object->f_0 , gen_tbl_004d6908);
    GT_STORE_P(object->f_4 , 0);
  }
  gen_callee2_0044cccc(frame.f_1c);
  return object;
}
