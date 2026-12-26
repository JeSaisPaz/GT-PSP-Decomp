/* GT PSP EBOOT 0x00279710 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_00279710(u32 value, GenObj_26_c_arg1_323d36 *object2, GenObj_26_c_arg2_682b06 *object3, void *value4)
{
  GenFrame_00279710 frame;
  s32 state;
  u32 result;
  s32 offset;
  GenFp_00279710_ptr word;
  GenObj_26_c_00279710_ptr2 *entry;
  frame.f_40 = value;
  state = gen_callee_002719bc(value4);
  if (0 < state)
  {
    gen_callee_002719e0(&frame.f_50, value4, 0);
    offset = gen_data_004f2f04;
    gen_callee2_00265d68(&frame.f_50);
    if (frame.f_50 == offset)
    {
      gen_callee_002719e0(frame.f_58, value4, 0);
      gen_callee_00299d14(&frame.f_5c);
      if (frame.f_5c == 0)
      {
        gen_callee_00257b7c(gen_str_004ad348);
      }
      result = gen_callee_00297c30(frame.f_5c);
      gen_callee2_00277544(&frame.f_54, frame.f_58, result);
      if (((void *) object3) != (&frame.f_54))
      {
        gen_callee_00257ad8(object3, frame.f_54);
      }
      gen_callee_002579ec(&frame.f_54);
      gen_callee_002579ec(&frame.f_5c);
      gen_callee_00265d68(frame.f_58);
      offset = object3->f_0;
    }
    else
    {
      gen_callee_002719e0(&frame.f_60, value4, 0);
      offset = gen_data_004f2f18;
      gen_callee2_00265d68(&frame.f_60);
      if (frame.f_60 == offset)
      {
        gen_callee_002719e0(frame.f_68, value4, 0);
        GT_STORE_P(frame.f_70 , object2);
        gen_callee2_00257ab8(frame.f_6c, &frame.f_70);
        gen_callee3_00277544(&frame.f_64, frame.f_68, frame.f_6c);
        if (((void *) object3) != (&frame.f_64))
        {
          gen_callee_00257ad8(object3, frame.f_64);
        }
        gen_callee_002579ec(&frame.f_64);
        gen_callee2_002579ec(frame.f_6c);
        gen_callee_00265d68(frame.f_68);
        offset = object3->f_0;
      }
      else
      {
        word = GT_LOAD_FN(GenFp_00279710_ptr, GT_LOAD_P(GenVt_00279710_object2, object2->f_0)->f_10c);
        gen_callee_002719e0(frame.f_74, value4, 0);
        (*word)(object2, object3, frame.f_74);
        gen_callee_00265d68(frame.f_74);
        offset = object3->f_0;
      }
    }
    if (offset != 0)
    {
      GT_STORE_P(frame.f_78 , object2);
      gen_callee2_00257ab8(&frame.f_4c, &frame.f_78);
      gen_callee2_00272aa0(frame.f_48);
      if (1 < state)
      {
        entry = (void *) GT_LOAD_P(void, object3->f_0_ptr);
        offset = 1;
        do
        {
          if (entry == 0)
          {
            gen_callee_00257b7c(gen_str_004ad358);
          }
          word = GT_LOAD_FN(GenFp_00279710_ptr, GT_LOAD_P(GenVt_00279710_ptr2, entry->f_0)->f_1c);
          gen_callee2_00272aa0(frame.f_7c);
          (*word)(entry, frame.f_48, frame.f_7c);
          gen_callee2_002579ec(frame.f_7c);
          gen_callee_0027828c(&frame.f_4c, frame.f_48);
          entry = GT_LOAD_P(GenObj_26_c_00279710_ptr2, frame.f_4c);
          if (GT_LOAD_P(GenObj_26_c_00279710_ptr2, frame.f_4c) == 0)
          {
            gen_callee_00257b7c(gen_str_004ad360);
          }
          word = GT_LOAD_FN(GenFp_00279710_ptr, GT_LOAD_P(GenVt_00279710_ptr2, entry->f_0)->f_10c);
          gen_callee_002719e0(frame.f_80, value4, offset);
          (*word)(entry, object3, frame.f_80);
          gen_callee_00265d68(frame.f_80);
          entry = (void *) GT_LOAD_P(void, object3->f_0_ptr);
          offset = offset + 1;
          if (entry == 0)
          {
            gen_callee3_00257ab8(frame.f_40, gen_arrs32_004f2ed8);
            goto label_1;
          }
        }
        while (state != offset);
      }
      gen_callee3_00257a78(frame.f_40, &frame.f_4c);
      label_1:
      gen_callee3_002579ec(frame.f_48);

      gen_callee2_002579ec(&frame.f_4c);
      return frame.f_40;
    }
  }
  gen_callee3_00257ab8(frame.f_40, gen_arrs32_004f2ed8);
  return frame.f_40;
}
