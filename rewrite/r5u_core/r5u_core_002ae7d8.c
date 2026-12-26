/* GT PSP EBOOT 0x002ae7d8 - rebuild the object's string methods */
#include "r5u_core.h"

void r5u_core_002ae7d8(R5uObj_002ae7d8_object *object)
{
  R5uFrame_002ae7d8 frame;
  R5uFp_002ae7d8_ptr7 word;
  s32 state;
  u32 replacement;
  u8 *built;
  s32 i;
  GT_PTR32(u32) *pay;
  GT_PTR32(u32) *next;
  word = GT_LOAD_FN(R5uFp_002ae7d8_ptr7, GT_LOAD_P(R5uVt_002ae7d8_object, object->f_0)->f_108);
  r5u_callee_00381eb8(&frame.f_15c, r5u_str_004afb58, frame.f_15f);
  (*word)(object, &frame.f_15c);
  built = GT_LOAD_P(u8, frame.f_15c);
  if (((built - 0xc) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(built - 4, 0xffffffff), state < 1)))
  {
    r5u_callee_0038142c(built - 0xc, &frame.f_160);
  }
  replacement = r5u_callee_00272a94();
  if (replacement != 0)
  {
    r5u_callee_00257a08(replacement);
  }
  if (object->f_38 != 0)
  {
    r5u_callee_00257930(object->f_38);
  }
  object->f_38 = replacement;
  r5u_callee_0038450c(object, r5u_arru8_004f2f14, (u32) (__UINTPTR_TYPE__) r5u_func_002adb70);
  r5u_callee_00386004(object, r5u_arru8_004f2f24, (u32) (__UINTPTR_TYPE__) r5u_func_002ad86c);
  r5u_callee2_003838e8(object, r5u_str_004afb60, r5u_code_002ad490, r5u_code_002ad490);
  for (i = 0; i < 19; i = i + 1)
  {
    GT_STORE_P(frame.f_158[(i * 4) + 0] , GT_LOAD_P(void, r5u_tbl_0048c16c[(i * 4) + 0]));
    GT_STORE_P(frame.f_158[(i * 4) + 1] , GT_LOAD_P(void, r5u_tbl_0048c16c[(i * 4) + 1]));
    GT_STORE_P(frame.f_158[(i * 4) + 2] , GT_LOAD_P(void, r5u_tbl_0048c16c[(i * 4) + 2]));
    GT_STORE_P(frame.f_158[(i * 4) + 3] , GT_LOAD_P(void, r5u_tbl_0048c16c[(i * 4) + 3]));
  }
  GT_STORE_P(frame.f_158[76] , GT_LOAD_P(void, r5u_ptr_0048c29c));
  GT_STORE_P(frame.f_158[77] , GT_LOAD_P(void, r5u_ptr_0048c2a0));
  if (*GT_LOAD_P(u32, frame.f_158[0]) != r5u_data_004f2fdc)
  {
    pay = &frame.f_158[1];
    next = &frame.f_158[3];
    do
    {
      r5u_callee_004339f8(object, GT_LOAD_P(u32, frame.f_158[0]), pay);
      GT_STORE_P(frame.f_158[0] , GT_LOAD_P(u32, *next));
      pay = pay + 3;
      next = next + 3;
    }
    while (*GT_LOAD_P(u32, frame.f_158[0]) != r5u_data_004f2fdc);
  }
  return;
}
