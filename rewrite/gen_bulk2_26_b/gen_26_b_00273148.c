/* GT PSP EBOOT 0x00273148 - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_00273148(GenObj_26_b_arg0_90fa50 *object, GenObj_26_b_arg1_682b06 *object2, void *value3)
{
  GenFrame_00273148 frame;
  s32 state;
  GenFp_00273148_ptr word;
  GenObj_26_b_00273148_ptr2 *entry;
  s32 offset;
  state = gen_callee_002719bc(value3);
  if (0 < state)
  {
    word = GT_LOAD_FN(GenFp_00273148_ptr, GT_LOAD_P(GenVt_00273148_object, object->f_0)->f_18);
    gen_callee_002719e0(frame.f_48, value3, 0);
    (*word)(object, object2, frame.f_48);
    gen_callee_00265d68(frame.f_48);
    if (object2->f_0 != 0)
    {
      gen_callee_00257ab8(&frame.f_44, gen_arrs32_004f2ed8);
      gen_callee_00272aa0(frame.f_40);
      if (1 < state)
      {
        entry = (void *) GT_LOAD_P(void, object2->f_0_ptr);
        offset = 1;
        do
        {
          if (entry == 0)
          {
            gen_callee_00257b7c(gen_str_004ace6c);
          }
          word = GT_LOAD_FN(GenFp_00273148_ptr, GT_LOAD_P(GenVt_00273148_ptr2, entry->f_0)->f_1c);
          gen_callee_00272aa0(frame.f_4c);
          (*word)(entry, frame.f_40, frame.f_4c);
          gen_callee_002579ec(frame.f_4c);
          gen_callee_0027828c(&frame.f_44, frame.f_40);
          entry = GT_LOAD_P(GenObj_26_b_00273148_ptr2, frame.f_44);
          if (GT_LOAD_P(GenObj_26_b_00273148_ptr2, frame.f_44) == 0)
          {
            gen_callee_00257b7c(gen_str_004ace74);
          }
          word = GT_LOAD_FN(GenFp_00273148_ptr, GT_LOAD_P(GenVt_00273148_ptr2, entry->f_0)->f_10c);
          gen_callee_002719e0(frame.f_50, value3, offset);
          (*word)(entry, object2, frame.f_50);
          gen_callee_00265d68(frame.f_50);
          entry = (void *) GT_LOAD_P(void, object2->f_0_ptr);
          offset = offset + 1;
        }
        while ((entry != 0) && (state != offset));
      }
      gen_callee_002579ec(frame.f_40);
      gen_callee_002579ec(&frame.f_44);
    }
  }
  return;
}
