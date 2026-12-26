/* GT PSP EBOOT 0x0029d5c0 - compile the empty toplevel module and return its string stream text */
#include "r5u_b7.h"

u32 r5u_b7_0029d5c0(R5uB7OutSlot_0029d5c0 *out)
{
  void *compiler_raw GT_SLOT_INIT;
  void *compiler_ref GT_SLOT_INIT;
  u8 *text GT_SLOT_INIT;
  u8 alloc_tmp;
  R5uB7Stream_0029d5c0 *stream GT_SLOT_INIT;
  void *obj_54 GT_SLOT_INIT;
  R5uB7Obj44_0029d5c0 obj_44;
  R5uB7Obj50_0029d5c0 obj_50;
  u8 *top_string GT_SLOT_INIT;
  void *result GT_SLOT_INIT;
  u8 *data;
  u32 length;

  compiler_raw = r5u_callee_00257c20(0x7c, 4);
  r5u_callee_0028a85c(compiler_raw);
  compiler_ref = 0;
  r5u_callee_00257ab8(&compiler_ref, &compiler_raw);
  text = 0;
  r5u_callee_00381eb8(&text, r5u_str_0048bbd8, &alloc_tmp);
  stream = 0;
  r5u_callee_002675e0(&stream, &text);
  r5u_b7_release_string(text, &alloc_tmp);
  obj_54 = 0;
  r5u_callee_002650e4(&obj_54, &stream);
  r5u_callee_00272764(&obj_44, &obj_54);
  if (compiler_ref == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aea4c);
  }
  top_string = 0;
  r5u_callee_00381eb8(&top_string, r5u_str_004aea58, &alloc_tmp);
  r5u_callee_00272724(&obj_50, &top_string);
  r5u_callee_002891e0(compiler_ref, &obj_44, &obj_50);
  r5u_callee_00271a88(&obj_50);
  r5u_b7_release_string(top_string, &alloc_tmp);
  if (stream == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aea68);
  }
  data = GT_LOAD_FN(GtFn_R5uB7StreamVt_0029d5c0_f_dc, GT_LOAD_P(R5uB7StreamVt_0029d5c0, stream->f_0)->f_dc)(stream, 0);
  if (stream == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aea68);
  }
  length = GT_LOAD_FN(GtFn_R5uB7StreamVt_0029d5c0_f_d8, GT_LOAD_P(R5uB7StreamVt_0029d5c0, stream->f_0)->f_d8)(stream);
  result = 0;
  r5u_callee_002910d0(&result, data, length, 0x10);
  if ((void *)out != (void *)&result)
  {
    r5u_callee_00257ad8(&out->f_0, result);
  }
  r5u_callee_002579ec(&result);
  r5u_callee_002579ec(&obj_44.f_8);
  r5u_callee_002579ec(&obj_54);
  r5u_callee_002579ec(&stream);
  return r5u_callee_002579ec(&compiler_ref);
}
