/* GT PSP EBOOT 0x00310A18 - [vslot 0x80] read up to buf->len bytes of an open file and decrypt
 * them in place (S-box XOR at base + pos).  Follows install changes first; install reads need
 * every touched chunk to pass volume_check_chunk and the install to stay valid, else the read is
 * redone from GT.VOL.  Returns bytes read, 0 at end, -1 with request error on failure. */
#include "gtvol.h"

s32 volume_file_read(GtVol *vol, GtFsRequest *req, GtIoBuffer *buf)
{
    GtVolOpenFile *file;
    u8 *dst;
    u32 len;
    s32 generation;
    u32 chunk;
    u32 last;
    s32 n;

    file = GT_LOAD_P(GtVolOpenFile, req->file);
    dst = GT_LOAD_P(u8, buf->data);
    len = buf->len;
    if (file->remaining < len)
        len = file->remaining;
    generation = volume_install_generation(vol);
    if (generation != file->source) {
        volume_file_use_install(vol, req, generation);
        generation = file->source;
    }
    if (generation > 0) {
        /* the chunk range starts at the file's first byte, not at the current position */
        last = (file->base + (len != 0 ? len - 1 : 0)) >> GT_VOL_CHUNK_SHIFT;
        for (chunk = file->base >> GT_VOL_CHUNK_SHIFT; chunk <= last; chunk++) {
            if (volume_check_chunk(vol, chunk) == 0)
                goto from_disc;
        }
        n = gt_io_read_full(file->fd, dst, len);
        if ((u32)n == len && volume_install_generation(vol) == generation)
            goto got;
from_disc:
        volume_file_use_disc(vol, req);
    }
    n = gt_io_read_full(file->fd, dst, len);
got:
    if (n < 0) {
        req->error = gt_io_error(n);
        return -1;
    }
    if (n == 0)
        return 0;
    volume_decrypt_data(file->base + file->pos, dst, n);
    sceKernelDcacheWritebackRange(dst, n);
    file->remaining -= n;
    file->pos += n;
    return n;
}
