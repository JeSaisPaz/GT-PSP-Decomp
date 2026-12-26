/* GT PSP EBOOT 0x0030ED50 - may 64 KiB chunk `chunk` of the data area be read from the install copy?
 *
 * Only with a validated install.  The first time a chunk is asked about (since the bitmaps were
 * cleared) it is read from CONTENTS.DAT and four MSB-first CRC-32s (init 0, four tables) are
 * compared with its 16-byte record in GT.VOL's hash table: block 1 onwards, 128 records per
 * 0x800-byte block (record = hash_block[(chunk & 0x7F) * 16], block (chunk & 0x0FFFFFFF) >> 7).
 * A read error clears all chunk bitmaps.  Holds state_lock (and read_lock for the hash block). */
#include "gtvol.h"

u32 volume_check_chunk(GtVol *vol, u32 chunk)
{
    u32 byte;
    u32 bit;
    u32 block;
    const u8 *expect;
    u32 expect0;
    u32 expect1;
    u32 expect2;
    u32 expect3;
    s32 fd;
    u32 n;
    u32 i;
    const u8 *p;
    u32 crc0;
    u32 crc1;
    u32 crc2;
    u32 crc3;
    u32 valid;

    valid = 0;
    gt_mutex_lock(&vol->state_lock);
    byte = chunk >> 3;
    if (vol->install_valid == 0)
        goto out;
    bit = (1u << (chunk & 7)) & 0xFF;
    if ((GT_LOAD_P(u8, vol->chunk_checked)[byte] & bit) == 0) {
        GT_LOAD_P(u8, vol->chunk_checked)[byte] |= bit;
        block = (chunk & 0x0FFFFFFF) >> 7;
        if (block != (u32)vol->hash_block_cached) {
            vol->hash_block_cached = block;
            gt_mutex_lock(&vol->read_lock);
            volume_read_raw(vol, vol->block_size + block * GT_VOL_BLOCK, GT_LOAD_P(u8, vol->hash_block), GT_VOL_BLOCK);
            gt_mutex_unlock(&vol->read_lock);
        }
        expect = GT_LOAD_P(u8, vol->hash_block) + (chunk & 0x7F) * 16;
        expect0 = (u32)expect[0] | ((u32)expect[1] << 8) | ((u32)expect[2] << 16) | ((u32)expect[3] << 24);
        expect1 = (u32)expect[4] | ((u32)expect[5] << 8) | ((u32)expect[6] << 16) | ((u32)expect[7] << 24);
        expect2 = (u32)expect[8] | ((u32)expect[9] << 8) | ((u32)expect[10] << 16) | ((u32)expect[11] << 24);
        expect3 = (u32)expect[12] | ((u32)expect[13] << 8) | ((u32)expect[14] << 16) | ((u32)expect[15] << 24);
        fd = volume_open_at(vol, vol->install_path, chunk << GT_VOL_CHUNK_SHIFT);
        if (fd < 0) {
            volume_clear_chunk_bitmaps(vol);
            goto result;
        }
        crc0 = 0;
        crc1 = 0;
        crc2 = 0;
        crc3 = 0;
        for (n = 0; n < 0x20; n++) {
            if (gt_io_read(fd, GT_LOAD_P(u8, vol->chunk_buffer), GT_VOL_BLOCK) != GT_VOL_BLOCK) {
                gt_io_close(fd);
                volume_clear_chunk_bitmaps(vol);
                goto result;
            }
            p = GT_LOAD_P(u8, vol->chunk_buffer);
            for (i = 0; i < GT_VOL_BLOCK; i++)
                crc0 = GT_LOAD_P(u32, gtvol_chunk_crc_tab0_004b216c)[p[i] ^ (crc0 >> 24)] ^ (crc0 << 8);
            for (i = 0; i < GT_VOL_BLOCK; i++)
                crc1 = GT_LOAD_P(u32, gtvol_chunk_crc_tab1_004b2170)[p[i] ^ (crc1 >> 24)] ^ (crc1 << 8);
            for (i = 0; i < GT_VOL_BLOCK; i++)
                crc2 = GT_LOAD_P(u32, gtvol_chunk_crc_tab2_004b2174)[p[i] ^ (crc2 >> 24)] ^ (crc2 << 8);
            for (i = 0; i < GT_VOL_BLOCK; i++)
                crc3 = GT_LOAD_P(u32, gtvol_chunk_crc_tab3_004b2178)[p[i] ^ (crc3 >> 24)] ^ (crc3 << 8);
        }
        gt_io_close(fd);
        if (expect0 == crc0 && expect1 == crc1 && expect2 == crc2 && expect3 == crc3)
            GT_LOAD_P(u8, vol->chunk_valid)[byte] |= bit;
    }
result:
    valid = (GT_LOAD_P(u8, vol->chunk_valid)[byte] & bit) != 0;
out:
    gt_mutex_unlock(&vol->state_lock);
    return valid;
}
