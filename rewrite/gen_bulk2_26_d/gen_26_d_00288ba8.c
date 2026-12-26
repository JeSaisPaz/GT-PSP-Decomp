/* GT PSP EBOOT 0x00288ba8 - leaf helper */
#include "gen_bulk2_26_d.h"

void gen_26_d_00288ba8(GenObj_26_d_arg0_d1f5d7 *object, GenObj_26_d_arg1_9eba0d *object2)
{
  GenFrame_00288ba8 frame;
  GenObj_26_d_00288ba8_tmp *entry;
  void *handle;
  GenObj_26_d_00288ba8_ptr *entry2;
  u32 *handle2;
  GenObj_26_d_00288ba8_ptr3 *entry3;
  if (GT_LOAD_P(void, object2->f_0) == GT_LOAD_P(void, gen_ptr_004f2fdc))
  {
    if (GT_LOAD_P(void, object->f_34) == (&object->f_34))
    {
      GT_LOAD_FN(GenVfn_00288ba8_1, GT_LOAD_P(GenVt_00288ba8_object, object->f_0)->f_108)(object, gen_str_004add38);
      return;
    }
    entry = (void *) GT_LOAD_P(GenObj_26_d_00288ba8_ptr, object->f_38);
    entry3 = ((void *) entry) + 0xc;
    handle = gen_callee_00261a54(0);
    frame.f_20 = gen_callee_00288628(object, handle);
    handle2 = GT_LOAD_P(void, entry->f_10);
    if (handle2 == GT_LOAD_P(void, entry->f_14))
    {
      frame.f_1c[0] = frame.f_20;
      gen_callee_004270d4(entry3, handle2, frame.f_1c);
      return;
    }
  }
  else
  {
    if ((&object->f_34) == GT_LOAD_P(void, object->f_34))
    {
      return;
    }
    entry2 = GT_LOAD_P(GenObj_26_d_00288ba8_ptr, object->f_38);
    entry = GT_LOAD_P(GenObj_26_d_00288ba8_tmp, entry2->f_8);
    while (GT_LOAD_P(void, object2->f_0) != entry)
    {
      if (GT_LOAD_P(void, object->f_34) == entry2)
      {
        return;
      }
      entry2 = GT_LOAD_P(GenObj_26_d_00288ba8_ptr, entry2->f_4);
      entry = GT_LOAD_P(GenObj_26_d_00288ba8_tmp, entry2->f_8);
    }

    entry3 = ((void *) entry2) + 0xc;
    handle = gen_callee_00261a54(0);
    frame.f_20 = gen_callee_00288628(object, handle);
    handle2 = GT_LOAD_P(void, entry2->f_10);
    if (handle2 == GT_LOAD_P(void, entry2->f_14))
    {
      gen_callee_004270d4(entry3, handle2, &frame.f_20);
      return;
    }
  }
  if (handle2 == 0)
  {
    entry = 0;
  }
  else
  {
    *handle2 = frame.f_20;
    entry = GT_LOAD_P(GenObj_26_d_00288ba8_tmp, entry3->f_4);
  }
  GT_STORE_P(entry3->f_4 , ((void *) entry) + 4);
  return;
}
