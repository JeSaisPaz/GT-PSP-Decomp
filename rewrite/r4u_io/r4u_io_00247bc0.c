/* GT PSP EBOOT 0x00247bc0 - leaf helper */
#include "r4u_io.h"

void r4u_io_00247bc0(u32 *object, s32 value2, R4uObj_00247bc0_object3 *object3)
{
  R4uFrame_00247bc0 frame;
  u32 result;
  R4uObj_00247bc0_ptr *entry;
  R4uObj_00247bc0_ptr2 *entry2;
  s32 word;
  if (0 < value2)
  {
    entry = (void *) GT_LOAD_P(void, object3->f_0_ptr);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
      word = 0;
    }
    else
    {
      (void) word;
    }
    entry = (R4uObj_00247bc0_ptr *) GT_LOAD_FN(R4uVfn_00247bc0_1, GT_LOAD_P(R4uVt_00247bc0_ptr, entry->f_0)->f_dc)(entry, 0);
    entry2 = (void *) GT_LOAD_P(void, object3->f_0_ptr);
    if (entry2 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
    }
    GT_LOAD_FN(R4uVfn_00247bc0_2, GT_LOAD_P(R4uVt_00247bc0_ptr2, entry2->f_0)->f_d8)(entry2);
    if (*(s32 *) (void *) entry == (-0x8113b))
    {
      word = entry->f_4;
      result = r4u_callee_00331da0(-word);
      r4u_callee_00322b74(frame.f_184c, result, entry, 1);
      r4u_callee_00320db4(frame.f_184c);
      r4u_callee_00240d9c(&frame.f_1850, result, -word, 1);
      if (object != (&frame.f_1850))
      {
        r4u_callee_00257ad8(object, frame.f_1850);
      }
      r4u_callee_002579ec(&frame.f_1850);
    }
    else
      if (((void *) object3) != object)
    {
      r4u_callee_00257ad8(object, object3->f_0);
    }
  }
  return;
}
