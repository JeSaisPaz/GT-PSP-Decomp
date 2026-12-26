/* Stand-in for the rewrite's module_start until the rewrite link exists (built only with
 * GT_NATIVE_REWRITE_LINK=OFF). It makes the first two HLE calls of the real module_start
 * (rewrite/gen_front_00/module_start_0000010c.c) through the generated shims, so the shim path and
 * its trace records can be compared with the recompiled build, then returns: the root thread
 * completes and the run stops with no ready threads. */
#include "gt_native_imports.h"

u32 gt_native_module_start(u32 arglen, u32 argp)
{
    (void)arglen;
    (void)argp;
    gen_callee_00476940(0x5050010u); /* SysMemUserForUser_0x91de343c: compiled SDK version */
    gen_callee_00476958(0x30306);    /* sceKernelSetCompilerVersion */
    return 0u;
}
