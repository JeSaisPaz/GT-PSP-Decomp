// Kernel boot state: mirrors the boot block of runtime/app/gt_headless.cpp (user memory, UIDs,
// root thread, module_start registers). Keep the two in step.
#include "native_kernel.hpp"

#include "core/core.hpp"

#include <cstring>
#include <span>

namespace gt::native {

void boot_kernel(psprecomp::Runtime &rt, const KernelBoot &boot)
{
    using namespace gt::core;
    user_mem_init(0x08800000u, 0x0A000000u, 0x08000000u + static_cast<std::uint32_t>(rt.memory().ram_view().size()));
    if (boot.image_hi > boot.image_lo)
        user_mem_reserve(boot.image_lo, align_up_pow2(boot.image_hi, 16u));

    g_idle0_uid = alloc_kernel_uid();
    g_idle1_uid = alloc_kernel_uid();
    g_module_uid = alloc_kernel_uid();
    g_root_thread_uid = alloc_kernel_uid();

    // Root/module_start thread: 0x400-byte stack from the top of user memory.
    ThreadRecord root{};
    root.name = "root";
    root.priority = 0x20u;
    root.stack_size = 0x400u;
    root.stack_bottom = user_mem_alloc(0x400u, true, 16u, 16u);
    root.stack_top = root.stack_bottom + 0x400u;
    root.kernel_context = root.stack_top - 0x100u;
    root.state = ThreadState::Running;
    if (!rt.memory().contains(root.stack_bottom, 0x400u)) throw psprecomp::Error("root stack outside user RAM");
    std::memset(rt.memory().raw_pointer(root.stack_bottom, 0x300u), 0xFF, 0x300u);
    rt.memory().zero(root.kernel_context, 0x100u);
    rt.memory().store32(root.stack_bottom, g_root_thread_uid);
    rt.memory().store32(root.kernel_context + 0xC0u, g_root_thread_uid);
    rt.memory().store32(root.kernel_context + 0xC8u, root.stack_bottom);
    rt.memory().store32(root.kernel_context + 0xF8u, 0xFFFFFFFFu);
    rt.memory().store32(root.kernel_context + 0xFCu, 0xFFFFFFFFu);
    g_threads.current_uid = static_cast<std::int32_t>(g_root_thread_uid);
    psprecomp::set_runtime_thread_identity(g_threads.current_uid, root.name);
    g_threads.threads.emplace(static_cast<std::int32_t>(g_root_thread_uid), root);

    rt.register_function(0x00000000u, &psp_thread_return, "psp_thread_return");
    rt.register_function(0x00000004u, &gt_callback_return, "psp_callback_return");
    rt.register_function(kHleTrampolinePc, &gt_hle_deferred_trampoline, "hle_deferred_trampoline");

    // module_start(argc, argp): a 33-byte NUL-terminated command line at 0x09fffed0 (PPSSPP).
    const std::uint32_t argp = 0x09FFFED0u;
    if (!rt.memory().contains(argp, boot.module_args.size() + 1u))
        throw psprecomp::Error("module_start argument block outside user RAM");
    rt.memory().copy_in(argp, std::span<const std::uint8_t>(
        reinterpret_cast<const std::uint8_t *>(boot.module_args.c_str()), boot.module_args.size() + 1u));
    psprecomp::AllegrexContext &ctx = rt.cpu();
    ctx.set_gpr(28, boot.gp);
    ctx.set_gpr(26, root.kernel_context);
    ctx.set_gpr(29, root.stack_top - 0x170u);
    ctx.set_gpr(30, root.stack_top - 0x170u);
    ctx.set_gpr(31, 0u);
    ctx.set_gpr(4, static_cast<std::uint32_t>(boot.module_args.size() + 1u));
    ctx.set_gpr(5, argp);
    ctx.pc = boot.entry;
}

} // namespace gt::native
