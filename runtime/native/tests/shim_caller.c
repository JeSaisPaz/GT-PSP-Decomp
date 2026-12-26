/* Native C caller for native_shim_tests: calls HLE imports through the generated shims exactly as
 * rewrite code does (gen_callee_<stub ELF VA>). Strings and buffers live in guest memory. */
#include "gt_native_imports.h"
#include "shim_caller.h"

#include <string.h>

void shim_caller_run(char *guest_scratch, struct ShimCallerResults *out)
{
    char *path = guest_scratch;
    char *buf = guest_scratch + 0x100;
    strcpy(path, "disc0:/hello.txt");

    out->time_low = gen_callee_004769f8();  /* sceKernelGetSystemTimeLow */
    out->time_wide = gen_callee_00476a78(); /* sceKernelGetSystemTimeWide: 64-bit return in v0:v1 */
    out->fd = gen_callee_00476870(path, 1 /* PSP_O_RDONLY */, 0); /* sceIoOpen */
    out->size = gen_callee_00476880(out->fd, 0, 2 /* SEEK_END */); /* sceIoLseek: 64-bit arg pair a2:a3 */
    out->seek = gen_callee_00476880(out->fd, 7, 0 /* SEEK_SET */);
    out->nread = gen_callee_00476830(out->fd, buf, 64);          /* sceIoRead */
    if (out->nread > 0 && out->nread < (s32)sizeof out->text) {
        memcpy(out->text, buf, (size_t)out->nread);
        out->text[out->nread] = '\0';
    }
    out->close = gen_callee_00476840(out->fd); /* sceIoClose */
    out->missing = gen_callee_00476870("disc0:/hello.txt", 1, 0); /* host-image string: not guest memory */
}
