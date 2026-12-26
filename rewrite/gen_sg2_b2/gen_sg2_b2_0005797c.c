/* GT PSP EBOOT 0x0005797c - leaf helper */
#include "gen_sg2_b2.h"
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

u32 gen_sg2_b2_0005797c(GenObj_sg2_b2_arg0_736fd6 *object)
{
  GenObj_sg2_b2_0005797c_ptr *entry;
  void *handle;
  void *cursor;
  entry = GT_LOAD_P(GenObj_sg2_b2_0005797c_ptr, object->f_0);
  handle = GT_LOAD_P(void, entry->f_7c);
  if (handle == 0)
  {
    handle = GT_LOAD_P(void, entry->f_80);
  }
  else
  {
    gen_callee_b776e8_000d1cf0(handle);
    gen_callee_b738e8_00360654(handle);
    entry = GT_LOAD_P(GenObj_sg2_b2_0005797c_ptr, object->f_0);
    handle = GT_LOAD_P(void, entry->f_80);
  }
  if (handle == 0)
  {
    handle = GT_LOAD_P(void, entry->f_84);
  }
  else
  {
    gen_callee_878f1c_00090028(handle);
    gen_callee_b738e8_00360654(handle);
    entry = GT_LOAD_P(GenObj_sg2_b2_0005797c_ptr, object->f_0);
    handle = GT_LOAD_P(void, entry->f_84);
  }
  if (handle == 0)
  {
    handle = GT_LOAD_P(void, entry->f_88);
  }
  else
  {
    gen_callee_298537_0008fcc0(handle);
    gen_callee_b738e8_00360654(handle);
    entry = GT_LOAD_P(GenObj_sg2_b2_0005797c_ptr, object->f_0);
    handle = GT_LOAD_P(void, entry->f_88);
  }
  if (handle == 0)
  {
    handle = GT_LOAD_P(void, entry->f_0);
  }
  else
  {
    gen_callee_ae51e0_000d035c(handle);
    gen_callee_b738e8_00360654(handle);
    entry = GT_LOAD_P(GenObj_sg2_b2_0005797c_ptr, object->f_0);
    handle = GT_LOAD_P(void, entry->f_0);
  }
  if (handle != 0)
  {
    cursor = (void *) (((u8 *) handle) + ((*((s32 *) ((void *) (((u8 *) handle) + (-4))))) * 0x188));
    if (handle != cursor)
    {
      do
      {
        cursor = cursor + (-0x188);
        gen_callee_9337ea_000593a0(cursor);
      }
      while (GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b2_0005797c_ptr, object->f_0)->f_0) != cursor);
    }
    gen_callee_116877_0035dfc0(cursor + (-8));
    entry = GT_LOAD_P(GenObj_sg2_b2_0005797c_ptr, object->f_0);
  }
  gen_callee_b738e8_00360654(entry);
  return gen_callee_ad8094_00324dc4(((void *) object) + 8);
}
