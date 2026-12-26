/* GT PSP EBOOT 0x0030a784 - leaf helper */
#include "gen_sg2_b6.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b6_0030a784(GenObj_sg2_b6_arg0_43236f *object, s8 value2)
{
  GenObj_sg2_b6_0030a784_ptr *entry;
  s8 state;
  gen_callee_209f0e_00330888(((void *) object) + 4);
  entry = GT_LOAD_P(GenObj_sg2_b6_0030a784_ptr, object->f_fc);
  if (entry == 0)
  {
    state = '\0';
    if (value2 != '\0')
    {
      state = (s8) object->f_68;
      object->f_68 = 0;
      GT_LOAD_FN(GenVfn_0030a784_2, GT_LOAD_P(GenVt_0030a784_object, object->f_0)->f_24)(object);
    }
  }
  else
    if (entry == 0)
  {
    state = '\0';
  }
  else
  {
    do
    {
      GT_LOAD_FN(GenVfn_0030a784_1, GT_LOAD_P(GenVt_0030a784_obj1, ((GenObj_sg2_b6_0030a784_obj1 *) ((void *) GT_LOAD_P(void, entry->f_0)))->f_0)->f_c)((void *) GT_LOAD_P(void, entry->f_0), value2);
      entry = GT_LOAD_P(GenObj_sg2_b6_0030a784_ptr, entry->f_8);
    }
    while (entry != 0);
    state = '\0';
  }
  gen_callee_fc257e_00330b24(((void *) object) + 4);
  if (state == '\0')
  {
    return;
  }
  gen_callee_26773f_00309eb0(object);
  return;
}
