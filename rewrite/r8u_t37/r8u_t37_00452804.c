/* GT PSP EBOOT 0x00452804 - stream get: peek/pop next char via streambuf. */
#include "r8u_t37.h"

int *r8u_t37_00452804(int *stream, char value)
{
  u8 ready[16];
  struct R8uT37Buf *buf;
  u8 *data;
  s32 len;
  u32 ch;

  stream[1] = 0;
  r8u_t37_h_00451fdc(ready, (struct R8uT37Stream *)stream, 1);
  if (ready[0] == 0)
    return stream;
  data = GT_LOAD_P(u8, *(GT_PTR32(u8) *)stream);
  len = *(s32 *)(data - 0xc);
  buf = GT_LOAD_P(struct R8uT37Buf, *(GT_PTR32(struct R8uT37Buf) *)((u8 *)stream + len + 0x78));
  if (buf == 0)
    goto clear;
  if (GT_LOAD_P(u8, buf->f_4) < GT_LOAD_P(u8, buf->f_8))
  {
    if ((s8)*(GT_LOAD_P(u8, buf->f_8) - 1) != value)
      ch = (u32)GT_LOAD_FN(GtFn_R8uT37BufVt_f_2c, GT_LOAD_P(struct R8uT37BufVt, buf->f_0)->f_2c)(buf, value);
    else
    {
      buf->f_8--;
      ch = *(GT_LOAD_P(u8, buf->f_8));
    }
  }
  else
    ch = (u32)GT_LOAD_FN(GtFn_R8uT37BufVt_f_2c, GT_LOAD_P(struct R8uT37BufVt, buf->f_0)->f_2c)(buf, value);
  if (ch != 0xffffffffu)
    return stream;
  len = *(s32 *)(data - 0xc);
clear:
  r8u_t37_h_00450cfc((u8 *)stream + len, *(u32 *)((u8 *)stream + len + 0x14) | 1u);
  return stream;
}
