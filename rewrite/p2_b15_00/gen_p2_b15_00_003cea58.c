/* GT PSP EBOOT 0x003cea58 - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003cea58(Arg0Object_258f22 *object, Arg1Object_108a7b *object2)
{
  object->f32_0 = GenBitsF32((u32) GT_LOAD_P(Arg0Object_258f22, object2->ptr_0)->u32_0);
  object->f32_4 = GenBitsF32((u32) GT_LOAD_P(Arg0Object_258f22, object2->ptr_0)->u32_4);
  object->f32_8 = GenBitsF32((u32) GT_LOAD_P(Arg0Object_258f22, object2->ptr_0)->u32_8);
  return;
}
