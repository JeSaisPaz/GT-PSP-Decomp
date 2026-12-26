/* GT PSP EBOOT 0x002b9724 - leaf helper */
#include "r5_up95.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u64 r5_up95_002b9724(void)
{
  u64 flags;
  u32 status;
  u32 lock_status;
  u64 outcome;
  u64 computed;
  u64 bits;
  outcome = callee_002b978c();
  status = (u32) ((outcome) >> 0x20);
  computed = callee_0030a9b8(0);
  lock_status = (u32) ((computed) >> 0x20);
  flags = outcome;
  bits = outcome;
  if (((lock_status < status) || ((bits = computed, lock_status != status))) || (((u32) outcome) <= ((u32) computed)))
  {
    outcome = bits;
  }
  return outcome;
}
