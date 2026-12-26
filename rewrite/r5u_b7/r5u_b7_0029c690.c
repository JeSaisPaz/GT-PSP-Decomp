/* GT PSP EBOOT 0x0029c690 - resolve a module name and dispatch to the created object */
#include "r5u_b7.h"

u32 r5u_b7_0029c690(u32 value1, u8 *name, u32 value3, u32 value4)
{
  u8 *text GT_SLOT_INIT;
  s32 found;
  u8 alloc_tmp;
  R5uB7Obj_0029c690 *holder GT_SLOT_INIT;
  R5uB7Adhoc_0029c690 *state GT_SLOT_INIT;
  GT_PTR32(R5uB7Module_0029c690) *module_slot;
  R5uB7Module_0029c690 *module;
  void *hstring GT_SLOT_INIT;
  u8 result;

  text = 0;
  r5u_callee_00381eb8(&text, name, &alloc_tmp);
  found = r5u_callee_00265530(&text);
  r5u_b7_release_string(text, &alloc_tmp);
  result = 0;
  if (found != 0)
  {
    state = 0;
    holder = 0;
    hstring = 0;
    r5u_callee_00299d14(&state);
    r5u_callee_00257ab8(&holder, r5u_data_004f2ed8);
    if (state == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae77c);
    }
    module_slot = r5u_callee_00297d30(state);
    module = GT_LOAD_P(R5uB7Module_0029c690, *module_slot);
    if (module == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae784);
    }
    r5u_callee_00265b3c(&hstring, name);
    r5u_callee_00277fd0(module, &holder, &hstring);
    r5u_callee_00265d68(&hstring);
    result = holder != 0;
    if (result != 0)
    {
      GT_LOAD_FN(GtFn_R5uB7Vt_0029c690_f_cc, GT_LOAD_P(R5uB7Vt_0029c690, holder->f_0)->f_cc)(holder, value1, value3, value4);
    }
    r5u_callee_002579ec(&holder);
    r5u_callee_002579ec(&state);
  }
  return (u8) (result);
}
