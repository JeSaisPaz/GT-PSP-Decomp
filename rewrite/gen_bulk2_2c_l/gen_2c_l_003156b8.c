/* GT PSP EBOOT 0x003156b8 - leaf helper */
#include "gen_bulk2_2c_l.h"

GenObj_2c_l_arg0_de335a *gen_2c_l_003156b8(GenObj_2c_l_arg0_de335a *object, void *value2, s8 *object3, u32 value4)
{
  GenFrame_003156b8 frame;
  s8 state;
  s8 *cursor;
  u32 result;
  s32 state2;
  u32 result2;
  GenObj_2c_l_003156b8_tmp4 *entry;
  if (object3 == 0)
  {
    label_1:
    gen_callee4_00314a58(object, value2);

    return object;
  }
  label_2:
  state = *object3;

  do
  {
    entry = 0;
    if (state == '\0')
      goto label_1;
    cursor = gen_callee_00314b58(object3);
    if ((cursor == 0) || ((*cursor) != '['))
    {
      result = 0;
    }
    else
    {
      entry = gen_callee_00377a50(cursor + 1, 0x5d);
      if (entry == 0)
        goto label_3;
      result = gen_callee_00314b98(cursor + 1, entry);
    }
    state2 = gen_callee_0031516c(value2, object3, cursor);
    object3 = cursor + 1;
    result2 = value4;
    if ((entry != 0) || (cursor != 0))
    {
      result2 = result;
    }
    if (state2 == 0)
    {
      label_3:
      object->f_0 = 0;

      object->f_4 = 0;
      object->f_8 = 0;
      return object;
    }
    gen_callee2_00315538(frame.f_30, value2, state2, result2);
    gen_callee_00314b18(value2, frame.f_30);
    gen_callee2_00314a98(frame.f_30);
    if (cursor == 0)
      goto label_1;
    if (entry != 0)
      break;
    state = *object3;
  }
  while (1);
  object3 = &entry->f_1;
  if (entry->f_1 == '.')
  {
    object3 = ((void *) entry) + 2;
  }
  goto label_2;
}
