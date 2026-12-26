/* GT PSP EBOOT 0x003905c4 - leaf helper */
#include "p2r5_b14_00.h"
u32 *fn_str_basic_string_assign_003905c4(Arg0Object_9eba0d *object, s8 *object2, u32 value3)
{
  s8 word;
  u32 *aux_ptr;
  s32 offset;
  s32 value;
  s8 *cursor;
  u32 result;
  cursor = GT_LOAD_P(void, object->voidptr_0);
  offset = *((s32 *) (((u8 *) cursor) + (-0xc)));
  if (0x3ffffffc < value3)
  {
    cursor = (void *) gen_str_0049b6dc;
    FUN_00356ddc(gt_u32_from_ptr(gen_str_0049b6dc));
    /* original keeps v1 (offset loaded at 0x3905f0) across the 0x356ddc call */
  }
  if (object2 < cursor)
  {
    result = *((u32 *) (((u8 *) cursor) + (-0xc)));
    label_1:
    aux_ptr = FUN_00390540(object, 0, result, object2, value3);

    return aux_ptr;
  }
  if (((s8 *) (((u8 *) cursor) + offset)) < object2)
  {
    result = *((u32 *) (((u8 *) cursor) + (-0xc)));
    goto label_1;
  }
  if (0 < (*((s32 *) (((u8 *) cursor) + (-4)))))
  {
    result = *((u32 *) (((u8 *) cursor) + (-0xc)));
    goto label_1;
  }
  if ((((u8 *) object2) - ((u8 *) cursor)) < value3)
  {
    if (object2 == cursor)
    {
      cursor[-4] = '\0';
      cursor[-3] = '\0';
      cursor[-2] = '\0';
      cursor[-1] = '\0';
      goto label_2;
    }
    if (value3 == 1)
    {
      word = *object2;
      goto label_3;
    }
    FUN_af41_00375bac((void *) cursor, (void *) object2, value3);
    cursor = GT_LOAD_P(void, object->voidptr_0);
  }
  else
    if (value3 == 1)
  {
    word = *object2;
    label_3:
    *cursor = word;

    cursor = GT_LOAD_P(void, object->voidptr_0);
  }
  else
  {
    FUN_af41_00375a88((void *) cursor, (void *) object2, value3);
    cursor = GT_LOAD_P(void, object->voidptr_0);
  }
  cursor[-4] = '\0';
  cursor[-3] = '\0';
  cursor[-2] = '\0';
  cursor[-1] = '\0';
  label_2:
  *((u32 *) (((u8 *) cursor) + (-0xc))) = value3;

  cursor[value3] = gen_u8_004bb760;
  return (void *) object;
}
