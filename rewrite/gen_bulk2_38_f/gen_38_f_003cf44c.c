/* GT PSP EBOOT 0x003cf44c - leaf helper */
#include "gen_bulk2_38_f.h"

GenObj_38_f_arg3_e77e6f *gen_38_f_003cf44c(GenObj_38_f_arg3_e77e6f *object, u16 *object2, u16 *object3, GenObj_38_f_arg3_e77e6f *object4)
{
  GenFrame_003cf44c frame;
  u16 word;
  s32 state;
  u32 result;
  GenObj_38_f_003cf44c_tmp3 *entry;
  u32 result2;
  u32 result3;
  void *handle;
  float fvalue;
  frame.f_40 = object4->f_0;
  handle = GT_LOAD_P(void, object4->f_10);
  entry = GT_LOAD_P(GenObj_38_f_003cf44c_tmp3, object4->f_c);
  result3 = object4->f_4;
  result2 = object4->f_8;
  while (object2 != object3)
  {
    word = *object2;
    state = gen_callee_001023a8(entry, result2, (u32) word);
    object2 = ((void *) object2) + 2;
    if (state != 0)
    {
      frame.f_50[0] = word;
      result = gen_callee_003cf2a8(result3, frame.f_50);
      fvalue = gen_callee_00102304(handle, ((void *) (((void *) GT_LOAD_P(void, entry->f_30)) + (((u32) word) * 0x30))) + 4);
      gen_callee_002ed0c4(fvalue, frame.f_40, result);
    }
  }

  GT_STORE_P(object->f_10 , handle);
  object->f_4 = result3;
  object->f_8 = result2;
  object->f_0 = frame.f_40;
  GT_STORE_P(object->f_c , entry);
  return object;
}
