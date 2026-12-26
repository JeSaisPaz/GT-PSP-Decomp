/* GT PSP EBOOT 0x00443924 - vector<0x54-byte element>::_M_insert_aux: insert *object3 before object2 */
#include "r8u_t31.h"

typedef struct __attribute__((may_alias)) {
  u32 word[0x15];
} Item_00443924;

static inline void copy_item(Item_00443924 *to, const Item_00443924 *from)
{
  s32 i;
  for (i = 0; i < 0x15; i++)
    to->word[i] = from->word[i];
}

void fn_str_vector_m_insert_aux_00443924(GenObj_t31_arg0_e48954 *object, GenObj_t31_arg2_e6d4a9 *object2, GenObj_t31_arg2_e6d4a9 *object3)
{
  Item_00443924 *pos = (void *) object2;
  const Item_00443924 *value = (void *) object3;
  Item_00443924 *end = (void *) GT_LOAD_P(GenObj_t31_arg2_e6d4a9, object->f_4);
  Item_00443924 *items;
  Item_00443924 *made;
  Item_00443924 inserted;
  void *new_end;
  u32 size;
  u32 count;
  u32 bytes;
  s32 moved;
  u8 tag[3];
  if (gt_u32_from_ptr(end) != gt_u32_from_ptr(GT_LOAD_P(void, object->f_8)))
  {
    if (end != 0)
    {
      copy_item(end, end - 1);
      end = (void *) GT_LOAD_P(GenObj_t31_arg2_e6d4a9, object->f_4);
    }
    GT_STORE_P(object->f_4 , (void *) (end + 1));
    copy_item(&inserted, value);
    end--;
    for (moved = end - pos; 0 < moved; moved--, end--)
      copy_item(end, end - 1);
    copy_item(pos, &inserted);
    return;
  }
  size = end - (Item_00443924 *) gt_ptr_from_u32(object->f_0);
  if (size == 0x30c30c3)
    size = gt_u32_from_ptr(gen_callee_00356ddc(gen_str_004b0ad4));
  count = size == 0 ? 1 : size * 2;
  bytes = count < size ? 0xfffffffcu : count * sizeof(Item_00443924);
  items = 0;
  if (bytes != 0)
    items = gt_ptr_from_u32(gen_callee_00331da0(gt_ptr_from_u32(bytes)));
  made = gen_callee_00443034(gt_ptr_from_u32(object->f_0), pos, gt_u32_from_ptr(items), &tag[2]);
  if (made != 0)
    copy_item(made, value);
  new_end = gen_callee2_00443034(pos, GT_LOAD_P(GenObj_t31_arg2_e6d4a9, object->f_4), gt_u32_from_ptr(made + 1), &tag[1]);
  gen_callee_00443024(object->f_0, GT_LOAD_P(GenObj_t31_arg2_e6d4a9, object->f_4), &tag[0]);
  if (object->f_0 != 0)
    gen_callee_00331254(object->f_0);
  GT_STORE_P(object->f_8 , gt_ptr_from_u32(gt_u32_from_ptr(items) + bytes));
  GT_STORE_P(object->f_4 , new_end);
  object->f_0 = gt_u32_from_ptr(items);
}
