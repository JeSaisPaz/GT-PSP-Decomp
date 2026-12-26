/* GT PSP EBOOT 0x0030FDC8 - XOR file data with the S-box keyed by absolute GT.VOL position:
 * data[i] ^= sbox[(offset + i) & 0xFF].  The same call encrypts and decrypts.
 *
 * The bytes do the same work in three runs (bytes up to a 64-byte boundary of offset, 64-byte
 * blocks as 16 word XORs, trailing bytes) and issue `cache 0x1E` on each 64-byte line, a
 * prefetch with no effect on the result.  len must be >= 1: like this loop, the original runs
 * past the buffer when len == 0. */
#include "gtvol.h"

void volume_decrypt_data(u32 offset, u8 *data, u32 len)
{
    u32 i;

    i = 0;
    do
        data[i] ^= gtvol_sbox_0048ebc0[(offset + i) & 0xFF];
    while (++i != len);
}
