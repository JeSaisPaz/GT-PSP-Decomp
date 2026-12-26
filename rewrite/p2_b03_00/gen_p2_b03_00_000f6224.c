/* GT PSP EBOOT 0x000f6224 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f6224(u32 *object, Arg1Object_594aa0 *object2)
{
  u32 result;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  u32 op_result;
  u32 computed;
  u32 response;
  result = GT_LOAD_FN(Vcall_000f6224_1, GT_LOAD_P(Vtable_000f6224_object2, object2->ptr_0)->ptr_8)(object2, object2);
  *object = ((*object) & 0xfffffffe) | (result & 1);
  call_result = GT_LOAD_FN(Vcall_000f6224_1, GT_LOAD_P(Vtable_000f6224_object2, object2->ptr_0)->ptr_14)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  *object = ((*object) & 0xfffffffd) | ((call_result & 1) << 1);
  out_value = GT_LOAD_FN(Vcall_000f6224_1, GT_LOAD_P(Vtable_000f6224_object2, object2->ptr_0)->ptr_18)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  *object = ((*object) & 0xfffffffb) | ((out_value & 1) << 2);
  status_value = GT_LOAD_FN(Vcall_000f6224_1, GT_LOAD_P(Vtable_000f6224_object2, object2->ptr_0)->ptr_1c)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  *object = ((*object) & 0xfffffff7) | ((status_value & 1) << 3);
  op_result = GT_LOAD_FN(Vcall_000f6224_1, GT_LOAD_P(Vtable_000f6224_object2, object2->ptr_0)->ptr_20)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  *object = ((*object) & 0xffffffef) | ((op_result & 1) << 4);
  computed = GT_LOAD_FN(Vcall_000f6224_1, GT_LOAD_P(Vtable_000f6224_object2, object2->ptr_0)->ptr_c)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  *object = ((*object) & 0xffffe01f) | ((computed & 0xff) << 5);
  response = GT_LOAD_FN(Vcall_000f6224_1, GT_LOAD_P(Vtable_000f6224_object2, object2->ptr_0)->ptr_10)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  *object = ((*object) & 0xffe01fff) | ((response & 0xff) << 0xd);
  return;
}
