#include "hle/hle.hpp"
namespace gt::hle {
void register_all(psprecomp::Runtime &rt) {
    register_sysmem(rt);
    register_threadman(rt);
    register_kernel_library(rt);
    register_interruptmanager(rt);
    register_iofilemgr(rt);
    register_umd(rt);
    register_audio(rt);
    register_atrac(rt);
    register_display(rt);
    register_ge_user(rt);
    register_utility(rt);
    register_savedata(rt);
    register_rtc(rt);
    register_ctrl(rt);
    register_misc(rt);
    register_mpeg(rt);
    register_libfont(rt);
    register_psmf(rt);
}
}
