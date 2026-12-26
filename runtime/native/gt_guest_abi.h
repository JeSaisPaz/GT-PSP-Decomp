/* The game's code is compiled for the System V x86-64 calling convention on every system: many of its
 * declarations disagree with the definition about the order of integer and float arguments, which System V
 * registers do not notice and Microsoft's do. Everything the game calls, and every
 * pointer through which the host calls the game, carries this attribute. */
#ifndef GT_GUEST_ABI_H
#define GT_GUEST_ABI_H

#ifdef _WIN32
#define GT_GUEST_ABI __attribute__((sysv_abi))
#else
#define GT_GUEST_ABI
#endif

#endif
