/* GT PSP EBOOT 0x00331598 - leaf helper */
#include "gen_bulk2_2c_t.h"

s32 gen_2c_t_00331598(GenObj_2c_t_arg0_b293d0 *object)
{
  GenFrame_00331598 frame;
  s32 state;
  s32 result;
  state = gen_callee_00476930(object->f_0, object->f_4, object->f_8, object->f_c);
  result = state;
  if (0 < state)
  {
    frame.f_20[0] = 0;
    gen_callee_00476950(state, frame.f_20);
    if ((gen_data_005654c4 < (frame.f_20[0] + ((object->f_8 + 0xff) & 0xffffff00))) && (frame.f_20[0] < (gen_data_005654c4 + ((gen_data_005654c0 + 0xffU) & 0xffffff00))))
    {
      result = gen_2c_t_00331598(object);
      gen_callee_00476938(state);
    }
  }
  return result;
}
