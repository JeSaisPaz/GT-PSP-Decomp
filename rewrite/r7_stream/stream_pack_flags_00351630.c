/* GT PSP EBOOT 0x00351630 - pack six small fields into one flag word */
#include "r7_stream.h"

u32 stream_pack_flags_00351630(u32 field_a, u32 field_b, u32 field_c, u32 field_d, u32 field_e, u32 field_f)
{
    return ((((((field_a & 7u) << 14) | ((field_b & 3u) << 9)) | ((field_c & 3u) << 7))
             | ((field_d & 3u) << 5)) | (((field_e & 3u) | 4u) << 2)) | (field_f & 3u);
}
