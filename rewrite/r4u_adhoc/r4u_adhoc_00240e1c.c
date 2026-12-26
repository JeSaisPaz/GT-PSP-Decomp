/* GT PSP EBOOT 0x00240e1c - leaf helper */
#include "r4u_adhoc.h"

u32 r4u_adhoc_00240e1c(R4uObj_00240e1c_object *object, u32 *object2, u32 value3, R4uObj_00240e1c_object4 *object4)
{
  R4uFrame_00240e1c frame;
  s32 state;
  s32 state2;
  void *handle;
  void *handle2;
  u32 result;
  R4uObj_00240e1c_ptr *entry;
  (void) value3;
  state = GT_LOAD_FN(R4uVfn_00240e1c_1, GT_LOAD_P(R4uVt_00240e1c_object, object->f_0)->f_d8)(object);
  entry = GT_LOAD_P(R4uObj_00240e1c_ptr, object4->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004a9df4);
  }
  state2 = GT_LOAD_FN(R4uVfn_00240e1c_3, GT_LOAD_P(R4uVt_00240e1c_ptr, entry->f_0)->f_d8)(entry);
  if (state == state2)
  {
    handle = GT_LOAD_FN(R4uVfn_00240e1c_2, GT_LOAD_P(R4uVt_00240e1c_object, object->f_0)->f_dc)(object, 0);
    entry = GT_LOAD_P(R4uObj_00240e1c_ptr, object4->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004a9df4);
    }
    handle2 = GT_LOAD_FN(R4uVfn_00240e1c_2, GT_LOAD_P(R4uVt_00240e1c_ptr, entry->f_0)->f_dc)(entry, 0);
    result = GT_LOAD_FN(R4uVfn_00240e1c_1, GT_LOAD_P(R4uVt_00240e1c_object, object->f_0)->f_d8)(object);
    state = r4u_callee_00332170(handle, handle2, result);
    r4u_callee_00293a6c(frame.f_2c, state == 0);
    if (object2 != frame.f_2c)
    {
      r4u_callee_00257ad8(object2, frame.f_2c[0]);
    }
    return r4u_callee_002579ec(frame.f_2c);
  }
  else
  {
    r4u_callee_00293a6c(&frame.f_30, 0);
    if (object2 != (&frame.f_30))
    {
      r4u_callee_00257ad8(object2, frame.f_30);
    }
    return r4u_callee_002579ec(&frame.f_30);
  }
}
