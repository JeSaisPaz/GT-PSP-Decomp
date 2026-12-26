/* GT PSP EBOOT 0x002b6de0 - create track codec for a descriptor and return wrapper. */
/* gt-local-literal: compiler switch table for codec format */
#include "r5u_b8.h"

R5uB8Result_002b6de0 *r5u_b8_002b6de0(u32 value, R5uB8TrackDesc_002b6de0 *desc, u32 flag, float f1, float f2)
{
  const char *codec_name;
  u32 sgx;
  R5uB8Result_002b6de0 *result;
  R5uB8CodecObj_002b6de0 *codec;
  char path[1024];
  u32 number;
  u32 extra;
  u32 created;

  if (desc == 0)
  {
    return 0;
  }
  sgx = 0;
  switch (desc->f_4)
  {
  case 0:
    codec_name = r5u_str_004b034c;
    break;
  case 1:
    codec_name = r5u_str_004b0358;
    break;
  case 2:
    codec_name = r5u_str_004b0368;
    sgx = 1;
    break;
  default:
    return 0;
  }
  result = r5u_callee_002b6d70();
  if (result == 0)
  {
    return 0;
  }
  codec = r5u_callee_002b5ef0(codec_name);
  if (codec == 0)
  {
    r5u_callee_002b6914(result);
    return 0;
  }
  number = r5u_callee_002cf54c();
  r5u_callee_0033367c(path, 1024, r5u_str_004b035c, number, desc->f_8);
  extra = (sgx != 0) ? desc->f_10 : 0;
  created = GT_LOAD_FN(GtFn_R5uB8CodecVt_002b6de0_f_28, GT_LOAD_P(R5uB8CodecVt_002b6de0, codec->f_0)->f_28)(codec, path, flag, extra, f1, f2);
  if (created == 0)
  {
    r5u_callee_002b6914(result);
    return 0;
  }
  result->f_0 = value;
  result->f_8 = created;
  GT_STORE_P(result->f_c , desc);
  return result;
}
