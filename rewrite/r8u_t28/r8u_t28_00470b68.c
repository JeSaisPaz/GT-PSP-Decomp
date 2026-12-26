/* GT PSP EBOOT 0x00470b68 - leaf helper */
#include "r8u_t28.h"

void r8u_t28_00470b68(GenObj_t28_arg0_9e724f *object, s32 value2, s32 value3, s32 value4)
{
  GenFrame_00470b68 frame;
  u8 *entry;
  u8 *data;
  u8 *dst;
  u8 *src;
  u32 offset;
  s32 cursor2;
  u32 old_len;
  data = GT_LOAD_P(u8, object->f_0);
  entry = data;
  old_len = *((u32 *) (void *) (data + (-0xc)));
  offset = (old_len + (u32) value4) - (u32) value3;
  cursor2 = (s32) ((old_len - (u32) value2) - (u32) value3);
  if ((offset <= *((u32 *) (void *) (data + (-8)))) && (*((s32 *) (void *) (data + (-4))) < 1))
  {
    if ((cursor2 != 0) && (value4 != value3))
    {
      src = data + value2 + value3;
      dst = data + value2 + value4;
      if (cursor2 == 1)
      {
        *dst = *src;
      }
      else
      {
        gen_callee_00375bac(dst, src, r8u_word_ptr((u32) cursor2));
      }
    }
    goto label_1;
  }
  entry = (u8 *) gen_callee2_00470398(offset, *((u32 *) (void *) (data + (-8))), frame.f_30);
  if (value2 == 0)
  {
    label_2:
    if (cursor2 == 0)
    {
      data = GT_LOAD_P(u8, object->f_0);
      goto label_3;
    }
    data = GT_LOAD_P(u8, object->f_0);
    label_4:
    dst = entry + 0xc + value2 + value4;
    src = data + value2 + value3;
    if (cursor2 == 1)
    {
      *dst = *src;
      data = GT_LOAD_P(u8, object->f_0);
      goto label_3;
    }
    gen_callee_00375a88(dst, src, (u32) cursor2);
    data = GT_LOAD_P(u8, object->f_0);
    goto label_5;
  }
  else
  {
    if (value2 == 1)
    {
      *(entry + 0xc) = *GT_LOAD_P(u8, object->f_0);
      goto label_2;
    }
    gen_callee_00375a88(entry + 0xc, GT_LOAD_P(u8, object->f_0), (u32) value2);
    if (cursor2 != 0)
    {
      data = GT_LOAD_P(u8, object->f_0);
      goto label_4;
    }
    data = GT_LOAD_P(u8, object->f_0);
    label_3:
    if ((void *) (data + (-0xc)) == (void *) gen_arru32_00573498)
    {
      goto label_6;
    }
    label_5:
    if (gen_callee2_0035c804((s32 *) (void *) (data + (-4)), 0xffffffff) < 1)
    {
      gen_callee_00360654((void *) (data + (-0xc)), frame.f_30);
    }
    label_6:;
  }
  entry = entry + 0xc;
  GT_STORE_P(object->f_0 , entry);
  label_1:
  *((u32 *) (void *) (entry + (-4))) = 0;
  *((u32 *) (void *) (entry + (-0xc))) = offset;
  *(entry + (s32) offset) = gen_u8_004d7e28;
  return;
}
