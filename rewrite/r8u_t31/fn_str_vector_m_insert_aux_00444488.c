/* GT PSP EBOOT 0x00444488 - vector<0xf0-byte element>::_M_insert_aux: insert *object3 before object2 */
#include "r8u_t31.h"

typedef struct __attribute__((may_alias)) {
  u32 word[0x3c];
} Item_00444488;

static inline void copy_item(Item_00444488 *to, const Item_00444488 *from)
{
  s32 i;
  for (i = 0; i < 0x3c; i++)
    to->word[i] = from->word[i];
}

void fn_str_vector_m_insert_aux_00444488(GenObj_t31_arg0_c7bd7d *object, GenObj_t31_arg1_b293d0 *object2, GenObj_t31_arg2_6aa3d4 *object3)
{
  Item_00444488 *pos = (void *) object2;
  const Item_00444488 *value = (void *) object3;
  Item_00444488 *end = (void *) GT_LOAD_P(GenObj_t31_arg1_b293d0, object->f_4);
  Item_00444488 *items;
  Item_00444488 *made;
  Item_00444488 inserted;
  void *new_end;
  u32 size;
  u32 count;
  u32 bytes;
  s32 moved;
  u8 tag[3];
  if (gt_u32_from_ptr(end) != (u32) object->f_8)
  {
    if (end != 0)
    {
      copy_item(end, end - 1);
      end = (void *) GT_LOAD_P(GenObj_t31_arg1_b293d0, object->f_4);
    }
    GT_STORE_P(object->f_4 , (void *) (end + 1));
    copy_item(&inserted, value);
    end--;
    for (moved = end - pos; 0 < moved; moved--, end--)
      copy_item(end, end - 1);
    copy_item(pos, &inserted);
    return;
  }
  size = end - (Item_00444488 *) gt_ptr_from_u32(object->f_0);
  if (size == 0x1111111)
    size = gt_u32_from_ptr(gen_callee4_00356ddc(gt_u32_from_ptr(gen_str_004b0ad4)));
  count = size == 0 ? 1 : size * 2;
  bytes = count < size ? 0xfffffff0u : count * sizeof(Item_00444488);
  items = 0;
  if (bytes != 0)
    items = gt_ptr_from_u32(gen_callee_00331da0(gt_ptr_from_u32(bytes)));
  made = gen_callee_004441c8(gt_ptr_from_u32(object->f_0), pos, gt_u32_from_ptr(items), &tag[2]);
  if (made != 0)
    copy_item(made, value);
  new_end = gen_callee2_004441c8(pos, GT_LOAD_P(GenObj_t31_arg1_b293d0, object->f_4), gt_u32_from_ptr(made + 1), &tag[1]);
  gen_callee_00443014(object->f_0, GT_LOAD_P(GenObj_t31_arg1_b293d0, object->f_4), &tag[0]);
  if (object->f_0 != 0)
    gen_callee_00331254(object->f_0);
  object->f_8 = gt_u32_from_ptr(items) + bytes;
  GT_STORE_P(object->f_4 , new_end);
  object->f_0 = gt_u32_from_ptr(items);
}
