/* GT PSP EBOOT 0x0033fa38 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0033fa38(Arg0Object_5bfa6a *object, u32 value2)
{
  u8 state;
  s32 status;
  s32 mode;
  u64 result;
  status = FUN_0033abf4(((void *) object) + 0x8dc);
  object->s32_940 = status;
  status = GT_LOAD_FN(Vcall_0033fa38_2, GT_LOAD_P(Vtable_0033fa38_object, object->ptr_0)->ptr_a4)(object);
  if (status == 0)
  {
    state = object->u8_b6;
  }
  else
  {
    result = GT_LOAD_FN(Vcall_0033fa38_1, GT_LOAD_P(Vtable_0033fa38_obj1, ((LocalView_p2_b12_01_0033fa38_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_3c)(((LocalView_p2_b12_01_0033fa38_obj1 *) GT_LOAD_P(void, object->voidptr_b0)));
    status = FUN_b2fe_0033b098(((void *) object) + 0x8dc, value2, (s32) result, (s32) (((u64) result) >> 0x20));
    if (status != 0)
      goto label_1;
    state = object->u8_b6;
  }
  if ((state == '\0') && ((-1) < object->s32_c0))
  {
    FUN_0033c8b0(object);
  }
  label_1:
  status = FUN_0033cdd8(object);

  mode = GT_LOAD_FN(Vcall_0033fa38_2, GT_LOAD_P(Vtable_0033fa38_object, object->ptr_0)->ptr_a4)(object);
  if ((mode == 0) || (status == 0))
  {
    return;
  }
  if (object->u8_936 == '\0')
  {
    GT_LOAD_FN(Vcall_0033fa38_3, GT_LOAD_P(Vtable_0033fa38_object, object->ptr_0)->ptr_40)(object);
    return;
  }
  FUN_0033f9a4(object);
  return;
}
