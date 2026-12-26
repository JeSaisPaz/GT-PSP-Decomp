/* GT PSP EBOOT 0x00325930 - name digest: 16 words packed from a 32-byte name scratch buffer */
#include "p2r9_misc.h"

u32 p2r9_misc_00325930(u32 *out, const u8 *name, u32 length)
{
    u8 scratch[32];
    u32 salt;
    u32 packed0;
    u32 packed1;
    u32 packed2;
    u32 packed3;

    if (length > 0x20u)
        length = 0x20u;
    FUN_00332018(scratch, 0u, 0x20u);
    FUN_00375a88(scratch, name, length);
    salt = gen_data_00491428;

    packed0 = p2r9_misc_pack_le32(scratch + 0);
    packed1 = p2r9_misc_pack_le32(scratch + 4);
    packed2 = p2r9_misc_pack_le32(scratch + 8);
    packed3 = p2r9_misc_pack_le32(scratch + 12);

    if (length < 0x11u) {
        out[0] = salt ^ gen_data_00491408;
        out[1] = packed0;
        out[2] = packed1;
        out[3] = packed2;
        out[4] = packed3;
        out[5] = salt ^ gen_data_0049140c;
        out[10] = salt ^ gen_data_00491410;
        out[11] = packed0;
        out[12] = packed1;
        out[13] = packed2;
        out[14] = packed3;
        out[15] = salt ^ gen_data_00491414;
        out[6] = 0u;
        out[7] = 0u;
        out[8] = 0u;
        out[9] = 0u;
        return salt;
    } else {
        u32 packed4;
        u32 packed5;
        u32 packed6;
        u32 packed7;

        packed4 = p2r9_misc_pack_le32(scratch + 16);
        packed5 = p2r9_misc_pack_le32(scratch + 20);
        packed6 = p2r9_misc_pack_le32(scratch + 24);
        packed7 = p2r9_misc_pack_le32(scratch + 28);

        out[0] = salt ^ gen_data_00491418;
        out[1] = packed0;
        out[2] = packed1;
        out[3] = packed2;
        out[4] = packed3;
        out[5] = salt ^ gen_data_0049141c;
        out[10] = salt ^ gen_data_00491420;
        out[11] = packed4;
        out[12] = packed5;
        out[13] = packed6;
        out[14] = packed7;
        out[15] = salt ^ gen_data_00491424;
        out[6] = 0u;
        out[7] = 0u;
        out[8] = 0u;
        out[9] = 0u;
        return packed7;
    }
}
