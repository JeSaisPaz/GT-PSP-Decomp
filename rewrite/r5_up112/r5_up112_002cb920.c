/* GT PSP EBOOT 0x002cb920 - leaf helper */
#include "r5_up112.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up112_002cb920(GenObj_up112_arg0_5fecf8 *source_object)
{
  u32 *scan_ptr;
  s32 byte_position;
  callee_002b8eb4(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004d2b38);
  byte_position = 2;
  scan_ptr = ((void *) source_object) + 0x9c;
  do
  {
    byte_position = byte_position + (-1);
    scan_ptr[-4] = 0;
    scan_ptr[-3] = 0;
    scan_ptr[-2] = 0;
    scan_ptr[-1] = 0;
    *scan_ptr = 0;
    scan_ptr = (u32 *) (((u8 *) scan_ptr) + 24);
  }
  while (byte_position != 0);
  scan_ptr = ((void *) source_object) + 0xfc;
  callee_00316fb8(((void *) source_object) + 0xb8);
  byte_position = 2;
  do
  {
    byte_position = byte_position + (-1);
    callee_3c8e79_002f74b4(scan_ptr);
    scan_ptr = (u32 *) (((u8 *) scan_ptr) + 212);
  }
  while (byte_position != 0);
  scan_ptr = ((void *) source_object) + 0x2a4;
  byte_position = 2;
  do
  {
    byte_position = byte_position + (-1);
    callee_3c8e79_002f74b4(scan_ptr);
    scan_ptr = (u32 *) (((u8 *) scan_ptr) + 212);
  }
  while (byte_position != 0);
  callee_94bd0b_002f74b4(((void *) source_object) + 0x44c);
  callee_00317c98(((void *) source_object) + 0x528);
  callee_00317c98((GenObj_up112_arg0_5fecf8 *) (((u8 *) source_object) + 1528));
  source_object->f_c = 0x8000;
  source_object->f_f0 = 16000;
  source_object->f_f4 = 0;
  source_object->f_f8 = 0;
  return;
}
