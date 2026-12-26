/* GT PSP EBOOT 0x0013e6c4 - builds a car's physics block (R3CarSpec, 0x14a0 bytes) from its setup
 * record: weight and balance, track and wheelbase, engine and gears, aero, suspension, tyres, brakes,
 * then searches the top speed at which engine force still exceeds drag. `tuning` is a byte table of
 * global handling parameters; both records are addressed by offset because many fields are only
 * known by the arithmetic they feed. The grouping of every product follows the original FPU order. */
#include "stubs_real.h"

typedef float __attribute__((may_alias)) SpecFloat;
typedef u16 __attribute__((may_alias)) SpecU16;
typedef s16 __attribute__((may_alias)) SpecS16;

#define CAR_F(off) (*(SpecFloat *) (car + (off)))
#define CAR_U8(off) (car[off])
#define CAR_U16(off) (*(SpecU16 *) (car + (off)))
#define SETUP_U8(off) (setup[off])
#define SETUP_S8(off) ((s8) setup[off])
#define SETUP_S16(off) (*(const SpecS16 *) (setup + (off)))
#define SETUP_U8F(off) ((float) (s32) SETUP_U8(off))
#define SETUP_S16F(off) ((float) (s32) SETUP_S16(off))

#define MILLI 0.001f
#define PERCENT 0.01f
#define KMH_TO_MS 0.2777778f
#define DEG_TO_RAD 0.017453292f
#define GRAVITY 9.8f

extern u8 gen_arru8_004da508[]; /* global handling parameters */
extern u8 gen_arru8_004da050[]; /* brake balance per axle; [2] selects the rear brake rule */

/* The scratch block several callees fill or read: a tyre/engine record or two floats. */
typedef union {
  u8 bytes[0x100];
  s32 words[0x40];
  float floats[0x40];
  u16 halves[0x80];
} SpecScratch;

u32 fn_str_d_ddddd_0013e6c4(void *car_, void *setup_, u32 unused3, u32 context, u32 unused5, void *chassis_, u32 fuel)
{
  u8 *car = (u8 *) car_;
  u8 *setup = (u8 *) setup_;
  u8 *chassis = (u8 *) chassis_;
  const u8 *tuning = gen_arru8_004da508;
  u8 *engine = car + 0x170;
  u8 *gears = car + 0x270;
  SpecScratch scratch;
  float corner_x[4], corner_y[4], corner_zero[4], corner_load[4];
  float anti_roll[2];
  float sine, cosine;
  float ballast_ratio, ballast_inertia = 0.0f, load_ratio;
  float weight, front, area, value, other, limit;
  u32 weight_mode, has_ratio, flag, count, amount;
  s32 i;
  u8 kind;

  (void) unused3;
  (void) unused5;

  CAR_U8(0x53) = SETUP_U8(0x23);
  CAR_U8(0x149d) = 4;
  CAR_U8(0x52) = SETUP_U8(1);
  CAR_U8(0x50) = 0;
  kind = SETUP_U8(3);
  if (kind == 0)
  {
    kind = SETUP_U8(0x128) == 3 ? 2 : SETUP_U8(0x128) == 4 ? 3 : 1;
  }
  CAR_U8(0x146e) = kind;
  CAR_U8(0x140e) = SETUP_U8(0xa8);
  if (SETUP_U8(0x128) > 4)
  {
    SETUP_U8(0x128) = 0;
  }

  /* Weight, with the race's weight percentage and ballast. */
  CAR_U16(0x13e0) = (u16) SETUP_S16(0x20);
  CAR_F(0x68) = SETUP_S16(0x20) == 0 ? 1200.0f : SETUP_S16F(0x20);
  amount = SETUP_U8(8);
  weight_mode = tuning[0x19a];
  if (amount == 0 || amount == 100)
  {
    ballast_ratio = 1.0f;
    has_ratio = 0;
  }
  else
  {
    ballast_ratio = GenDivF((float) (s32) amount, 100.0f);
    has_ratio = 1;
    CAR_U16(0x13e0) = (u16) ((s32) ((s16) CAR_U16(0x13e0) * (s32) amount) / 100);
    CAR_F(0x68) = GenMulF(ballast_ratio, CAR_F(0x68));
  }
  weight = CAR_F(0x68);
  front = GenMulF(SETUP_U8F(0x22), PERCENT);
  CAR_F(0x00) = GenMulF(SETUP_S16F(0x12), MILLI);
  CAR_F(0x04) = GenMulF(SETUP_S16F(0x14), MILLI);
  CAR_F(0x18) = GenMulF(SETUP_S16F(0x1a), MILLI);
  if (SETUP_U8(5) != 0)
  {
    float ballast = SETUP_U8F(5);
    float place = GenMulF((float) (0x32 - SETUP_S8(6)), PERCENT);
    float total = GenAddF(ballast, weight);
    float balance = GenDivF(GenAddF(GenMulF(front, weight), GenMulF(ballast, place)), total);
    float body_arm = GenMulF(CAR_F(0x18), GenSubF(front, balance));
    float ballast_arm = GenMulF(CAR_F(0x18), GenSubF(balance, place));

    CAR_F(0x68) = total;
    CAR_U16(0x13e0) = (u16) (CAR_U16(0x13e0) + SETUP_U8(5));
    ballast_inertia = GenAddF(GenMulF(body_arm, GenMulF(weight, body_arm)),
                              GenMulF(ballast_arm, GenMulF(ballast, ballast_arm)));
    front = balance;
    weight = total;
  }

  /* Wheelbase split, tracks and body size. */
  value = GenMulF(front, CAR_F(0x18));
  other = GenSubF(CAR_F(0x18), value);
  CAR_F(0x14) = value;
  CAR_F(0x10) = other;
  CAR_F(0x20) = GenSubF(1.0f, front);
  CAR_F(0x24) = front;
  value = GenMulF(GenSubF(other, value), -0.5f);
  CAR_F(0x70) = value;
  CAR_F(0x00) = GenSubF(CAR_F(0x00), value);
  CAR_F(0x04) = GenAddF(CAR_F(0x04), value);
  CAR_F(0x08) = GenMulF(SETUP_S16F(0x16), MILLI);
  CAR_F(0x28) = GenMulF(GenMulF((float) (SETUP_S16(0x1c) - SETUP_S8(0x96) * 2), MILLI), 0.5f);
  CAR_F(0x2c) = GenMulF(GenMulF((float) (SETUP_S16(0x1e) - SETUP_S8(0x97) * 2), MILLI), 0.5f);
  CAR_F(0x0c) = GenMulF(SETUP_S16F(0x18), MILLI);
  CAR_F(0x68) = GenAddF(weight, (float) (CAR_U8(0x270) == 7 ? tuning[3] : tuning[3] + tuning[4]));

  FUN_00148460(engine, setup, 0, context);
  FUN_0014c77c(setup, gears, engine, context);
  CAR_F(0x13e4) = SETUP_U8F(0x112);
  CAR_U8(0x13e3) = SETUP_U8(0x11c);
  CAR_U8(0x146d) = SETUP_U8(0x15a);
  for (i = 0; i != 2; i++)
  {
    u8 percent = SETUP_U8(0x1e4 + i);
    s16 width = SETUP_S16(0x30 + i * 2);

    if (percent != 0 && percent != 100 && width != 0)
    {
      float half_width = GenMulF(GenMulF((float) (s32) width, MILLI), 0.5f);
      float outside = GenAddF(CAR_F(0x28 + i * 4), GenMulF(CAR_F(0x328 + i * 4), 0.5f));

      if (half_width < outside)
      {
        CAR_F(0x28 + i * 4) = GenSubF(CAR_F(0x28 + i * 4), GenSubF(outside, half_width));
      }
    }
  }
  value = GenAddF(GenMulF(CAR_F(0x24), CAR_F(0x28)), GenMulF(CAR_F(0x2c), GenSubF(1.0f, CAR_F(0x24))));
  CAR_F(0x1c) = GenAddF(value, value);
  CAR_F(0x1470) = GenMulF(SETUP_U8F(0x11d), PERCENT);
  CAR_F(0x1474) = (float) (SETUP_S16(0x11e) * 100);
  FUN_001382c0(setup, car);

  /* Steering speed limits, tyre layout and tyres. */
  value = tuning[0x164] != 0 ? (float) (s32) tuning[0x164] : 50.0f;
  CAR_F(0x134c) = GenDivF(1.5707964f, GenMulF(value, KMH_TO_MS));
  value = tuning[0x165] != 0 ? (float) (s32) tuning[0x165] : 50.0f;
  CAR_F(0x1348) = GenDivF(1.0f, GenMulF(value, KMH_TO_MS));
  for (i = 0; i != 0x18; i++)
  {
    u8 tyre = SETUP_U8(0x1f0 + i);

    if (tyre > 2)
    {
      tyre = 0;
    }
    CAR_U8(0x1330 + i) = (u8) (tyre + 3);
    CAR_U8(0x1318 + i) = tyre;
  }
  FUN_0013dd74(car, setup + 0x210, 0, context);
  FUN_0013dd74(car, setup + (SETUP_U8(0x1e0) == 0 ? 0x210 : 0x450), 1, context);

  /* Steering angle curves: points are stored back to front. */
  for (i = 0; i != 2; i++)
  {
    u32 points = SETUP_U8(0x1ce + i);
    u32 k;

    for (k = 0; k != points; k++)
    {
      u32 at = 0x460 + (u32) i * 0x10 + (points - 1 - k) * 4;

      CAR_F(at) = GenMulF(GenMulF((float) (0x80 - SETUP_U8(0x1d0 + i * 4 + (s32) k)), 0.06981317f), 0.03125f);
      CAR_F(at + 0x20) = GenDivF(SETUP_U8F(0x1d8 + i * 4 + (s32) k), 200.0f);
    }
    FUN_00142734(car + 0x448 + i * 0xc, points, car + 0x460 + i * 0x10, car + 0x480 + i * 0x10, 0, 0);
  }
  for (i = 0; i != 2; i++)
  {
    CAR_F(0x4a0 + i * 4) = 19.098593f;
  }
  for (i = 0; i != 2; i++)
  {
    float base = GenMulF((float) (s32) tuning[0x108], 98.0f);
    float step = GenSubF(GenMulF((float) (s32) tuning[0x109], 98.0f), base);

    CAR_F(0x1420 + i * 4) = GenSubF(base, step);
    CAR_F(0x1428 + i * 4) = GenDivF(step, GenMulF(CAR_F(0x328 + i * 4), 9800.0f));
  }
  scratch.words[1] = SETUP_U8(0x2b);
  scratch.words[0] = SETUP_U8(0x2a);
  for (i = 0; i != 2; i++)
  {
    CAR_F(0x1350 + i * 4) = GenMulF((float) (scratch.words[i] + 900), MILLI);
  }
  if (SETUP_U8(0x0a) != 0 && SETUP_U8(0x0a) != 100)
  {
    for (i = 0; i != 2; i++)
    {
      CAR_F(0x1350 + i * 4) = GenMulF(GenMulF(SETUP_U8F(0x0a), PERCENT), CAR_F(0x1350 + i * 4));
    }
  }

  /* Aerodynamics: drag area times air density, then drag, front and rear downforce. */
  {
    float density = *(SpecFloat *) (chassis + 0x29c);

    area = SETUP_S16(0x40) == 0
      ? GenMulF(GenMulF(GenMulF(CAR_F(0x08), CAR_F(0x0c)), density), 0.5f)
      : GenMulF(GenDivF(SETUP_S16F(0x40), 10000.0f), GenMulF(density, 0.5f));
  }
  value = GenMulF(SETUP_U8F(0x42), PERCENT);
  CAR_F(0x13fc) = value;
  CAR_F(0x1400) = GenMulF(area, value);
  CAR_F(0x1404) = GenMulF(area, GenMulF(SETUP_U8F(0x43), PERCENT));
  CAR_F(0x1408) = GenMulF(area, GenMulF(SETUP_U8F(0x44), PERCENT));
  CAR_U8(0x140f) = SETUP_U8(0x4c);
  if (CAR_U8(0x140f) == 0)
  {
    CAR_F(0x1410) = 0.0f;
    CAR_F(0x1414) = 0.0f;
    CAR_F(0x1418) = 0.0f;
    CAR_F(0x141c) = 0.0f;
  }
  else
  {
    CAR_F(0x1410) = GenMulF(SETUP_U8F(0x4d), KMH_TO_MS);
    CAR_F(0x1414) = GenMulF(SETUP_U8F(0x4e), KMH_TO_MS);
    CAR_F(0x1418) = SETUP_U8(0x4f) == 0 ? 300.0f : GenDivF(10.0f, SETUP_U8F(0x4f));
    CAR_F(0x141c) = GenMulF(area, GenMulF(SETUP_U8F(0x50), PERCENT));
    if (CAR_U8(0x140f) == 7)
    {
      CAR_F(0x141c) = GenMulF(SETUP_U8F(0x50), 98.0f);
    }
  }
  CAR_F(0x1400) = GenAddF(CAR_F(0x1400), GenMulF(GenMulF((float) (s32) tuning[0x0a], MILLI),
                                                 GenAddF(CAR_F(0x1404), CAR_F(0x1408))));
  CAR_U8(0x146c) = SETUP_U8(0x2c);
  CAR_F(0x1468) = GenMulF((float) (s32) SETUP_S8(0x2d), PERCENT);
  if (CAR_U8(0x52) == 6)
  {
    CAR_U8(0x146c) = 5;
  }

  /* Tune block: the callee reads this packed copy; byte 4 is still the 0x2b value set above. */
  for (i = 0; i != 4; i++)
  {
    scratch.bytes[i] = SETUP_U8(0x1c0 + i);
  }
  scratch.bytes[5] = SETUP_U8(0x1b8);
  scratch.bytes[8] = SETUP_U8(0x1ba);
  scratch.bytes[9] = SETUP_U8(0x1bb);
  scratch.bytes[0x0a] = SETUP_U8(0x1bc);
  scratch.bytes[0x0c] = SETUP_U8(0x1bd);
  scratch.bytes[0x0d] = SETUP_U8(0x1be);
  scratch.bytes[0x0e] = SETUP_U8(0x1bf);
  FUN_0014b1c8(car + 0x1430, scratch.bytes, 0);
  CAR_F(0x1464) = 0.0f;

  /* Steering lock. */
  value = GenMulF(SETUP_U8F(0x28), DEG_TO_RAD);
  CAR_F(0x78) = value;
  flag = SETUP_U8(0x3c) > SETUP_U8(0x28);
  CAR_F(0x7c) = flag ? GenMulF(SETUP_U8F(0x3c), DEG_TO_RAD) : value;
  CAR_U8(0x149e) = (u8) flag;
  CAR_F(0x80) = GenDivF(7.8539815f, CAR_F(0x7c));
  FUN_0013d61c(car + 0x84, car + 0x90, car + 0xa8, SETUP_U8(0x180), setup + 0x184, setup + 0x18a);
  FUN_0013d61c(car + 0xc0, car + 0xcc, car + 0xe4, SETUP_U8(0x182), setup + 0x19c, setup + 0x1a2);
  FUN_0013d61c(car + 0xfc, car + 0x108, car + 0x120, SETUP_U8(0x181), setup + 0x190, setup + 0x196);
  {
    float wheelbase = CAR_F(0x18);
    float half_track = CAR_F(0x28);

    CAR_F(0x138) = GenDivF(FUN_00346430(wheelbase, GenSubF(wheelbase, half_track)), 0.7853982f);
    CAR_F(0x13c) = GenDivF(FUN_00346430(wheelbase, GenAddF(wheelbase, half_track)), 0.7853982f);
  }
  if (SETUP_U8(0x29) == 0)
  {
    CAR_F(0x1390) = 1.0f;
    CAR_F(0x138c) = 0.0f;
    CAR_F(0x1394) = 0.0f;
  }
  else
  {
    value = GenMulF(SETUP_U8F(0x29), 0.0017453292f);
    FUN_003458ac(value, &sine, &cosine);
    CAR_F(0x138c) = value;
    CAR_F(0x1394) = sine;
    CAR_F(0x1390) = cosine;
  }

  /* Wheel alignment per axle: toe, camber and the grip the camber curve gives. */
  for (i = 0; i != 2; i++)
  {
    float camber = GenMulF(GenMulF(SETUP_U8F(0x88 + i), 0.1f), -DEG_TO_RAD);

    CAR_F(0x1398 + i * 4) = GenMulF(GenMulF((float) (s32) SETUP_S8(0x8e + i), PERCENT), DEG_TO_RAD);
    CAR_F(0x136c + i * 4) = camber;
    CAR_F(0x1374 + i * 4) = GenMulF((float) (s32) SETUP_S8(0x90 + i), DEG_TO_RAD);
    CAR_F(0x137c + i * 4) = FUN_001428c0(camber, car + 0x448 + i * 0xc);
    CAR_F(0x1384 + i * 4) = GenMulF(SETUP_U8F(0x98 + i), PERCENT);
  }
  flag = has_ratio && (tuning[0x19d] == 1 || (tuning[0x19d] == 2 && ballast_ratio < 1.0f));
  FUN_0013d978(ballast_ratio, car + 0x360, setup + 0x58, flag);
  FUN_0013d978(ballast_ratio, car + 0x3d4, setup + 0x70, flag);

  /* Wheel positions and unsprung weights. */
  count = CAR_U8(0x149d);
  for (i = 0; i != (s32) count; i++)
  {
    s32 axle = i >> 1;
    float x = CAR_F(0x28 + axle * 4);
    float y = CAR_F(0x10 + axle * 4);

    corner_x[i] = (i & 1) == 0 ? GenNegF(x) : x;
    corner_y[i] = i > 1 ? GenNegF(y) : y;
    corner_zero[i] = 0.0f;
    corner_load[i] = CAR_F(0x3a0 + axle * 0x74);
  }
  load_ratio = 1.0f;
  if (has_ratio && weight_mode != 0)
  {
    float sprung = CAR_F(0x68);
    float scaled = GenMulF(ballast_ratio, sprung);
    u32 percent;

    for (i = 0; i != (s32) count; i++)
    {
      scaled = GenSubF(scaled, corner_load[i]);
      sprung = GenSubF(sprung, corner_load[i]);
    }
    percent = 1.0f <= ballast_ratio ? tuning[0x19b] : tuning[0x19c];
    if (percent != 0)
    {
      load_ratio = GenDivF(scaled, sprung);
      if (percent != 100)
      {
        load_ratio = GenAddF(GenMulF(GenDivF((float) (s32) percent, 100.0f), GenSubF(load_ratio, 1.0f)), 1.0f);
      }
    }
  }
  for (i = 0; i < (s32) count; i++)
  {
    CAR_F(0x30 + i * 4) = corner_x[i];
    CAR_F(0x40 + i * 4) = corner_y[i];
  }

  /* Moments of inertia (yaw, pitch, roll) and their inverses. */
  {
    float inertia = SETUP_U8(0x24) != 0 ? GenMulF(SETUP_U8F(0x24), 100.0f) : 6000.0f;
    float yaw = inertia, pitch = inertia, roll = inertia;

    if (tuning[0x19e] != 0)
    {
      yaw = GenMulF(inertia, GenDivF((float) (s32) tuning[0x19e], 100.0f));
    }
    if (has_ratio && weight_mode >= 1)
    {
      yaw = FUN_0013e4ec(load_ratio, yaw, car, corner_x, corner_y, corner_load);
    }
    if (SETUP_U8(5) != 0)
    {
      yaw = GenAddF(yaw, ballast_inertia);
    }
    CAR_F(0x140) = yaw;
    CAR_F(0x14c) = GenDivF(1.0f, yaw);
    if (tuning[0x19f] != 0)
    {
      pitch = GenMulF(inertia, GenDivF((float) (s32) tuning[0x19f], 100.0f));
    }
    if (has_ratio && ((s32) weight_mode) >= 2)
    {
      pitch = FUN_0013e4ec(load_ratio, pitch, car, corner_y, corner_zero, corner_load);
    }
    CAR_F(0x144) = pitch;
    CAR_F(0x150) = GenDivF(CAR_F(0x10), pitch);
    CAR_F(0x154) = GenDivF(CAR_F(0x14), pitch);
    if (tuning[0x1a0] != 0)
    {
      roll = GenMulF(inertia, GenDivF((float) (s32) tuning[0x1a0], 100.0f));
    }
    if (has_ratio && weight_mode >= 3)
    {
      roll = FUN_0013e4ec(load_ratio, roll, car, corner_x, corner_zero, corner_load);
    }
    CAR_F(0x148) = roll;
    CAR_F(0x158) = GenDivF(CAR_F(0x28), roll);
    CAR_F(0x15c) = GenDivF(CAR_F(0x2c), roll);
    other = pitch;
  }

  /* Ride height, centre of gravity and load transfer. */
  CAR_F(0x60) = GenMulF(SETUP_S16F(0x9a), MILLI);
  CAR_F(0x64) = GenMulF(SETUP_S16F(0x9c), MILLI);
  if (CAR_U8(0x140f) == 7)
  {
    value = GenSubF(CAR_F(0x60), CAR_F(0x64));
    if (value < 0.0f)
    {
      value = GenNegF(value);
    }
    if (0.03f < value)
    {
      CAR_F(0x141c) = 0.0f;
      CAR_U8(0x140f) = 0;
    }
  }
  CAR_F(0x74) = 0.0f;
  CAR_F(0x5c) = GenAddF(GenMulF(CAR_F(0x60), CAR_F(0x24)), GenMulF(CAR_F(0x64), CAR_F(0x20)));
  amount = SETUP_U8(0x27);
  if (tuning[0x15f] != 0)
  {
    amount *= 5;
  }
  CAR_F(0x13f8) = GenMulF((float) (s32) amount, MILLI);
  value = GenMulF(GenAddF(CAR_F(0x13f8), CAR_F(0x5c)), 0.5f);
  CAR_F(0x54) = 0.0f < CAR_F(0x1c) ? GenDivF(value, CAR_F(0x1c)) : 0.0f;
  weight = CAR_F(0x68);
  CAR_F(0x13cc) = GenMulF(weight, GRAVITY);
  CAR_F(0x58) = GenDivF(value, CAR_F(0x18));
  {
    float sprung = GenAddF(weight, GenMulF(GenAddF(CAR_F(0x3a0), CAR_F(0x414)), -2.0f));

    if (0.0f < sprung)
    {
      float force = GenMulF(sprung, GRAVITY);
      float rear_force = GenMulF(force, CAR_F(0x20));
      float front_force = GenMulF(force, CAR_F(0x24));
      float front_load = GenAddF(front_force, GenAddF(CAR_F(0x3a4), CAR_F(0x3a4)));
      float rear_load = GenAddF(rear_force, GenAddF(CAR_F(0x418), CAR_F(0x418)));

      CAR_F(0x6c) = sprung;
      CAR_F(0x54) = GenMulF(CAR_F(0x54), sprung);
      CAR_F(0x13d8) = front_load;
      CAR_F(0x13dc) = rear_load;
      CAR_F(0x13d0) = front_force;
      CAR_F(0x13d4) = rear_force;
      CAR_F(0x58) = GenMulF(GenDivF(sprung, weight), CAR_F(0x58));
      CAR_F(0x13e8) = SETUP_U8F(0x38);
      CAR_F(0x13ec) = SETUP_U8F(0x39);
      if (SETUP_S16(0x3a) != 0)
      {
        force = GenMulF(SETUP_S16F(0x3a), GRAVITY);
        rear_load = GenMulF(force, CAR_F(0x20));
        front_load = GenMulF(force, CAR_F(0x24));
      }
      CAR_F(0x13f4) = GenDivF(2.0f, rear_load);
      CAR_F(0x13f0) = GenDivF(2.0f, front_load);
    }
  }
  FUN_0013d8ac();
  FUN_0015ada0(car, anti_roll);
  FUN_0013d9d8(anti_roll[0], car + 0x360, setup + 0x58, SETUP_U8(0x8c), SETUP_U8(0x9e), context);
  FUN_0013d9d8(anti_roll[1], car + 0x3d4, setup + 0x70, SETUP_U8(0x8d), SETUP_U8(0x9e), context);
  value = GenMulF((float) (s32) tuning[7], PERCENT);
  CAR_F(0x16c) = GenDivF(value, CAR_F(0x14));
  CAR_F(0x160) = GenDivF(value, GenAddF(other, GenMulF(CAR_F(0x10), GenMulF(CAR_F(0x68), CAR_F(0x10)))));
  CAR_F(0x164) = GenDivF(value, GenAddF(other, GenMulF(CAR_F(0x14), GenMulF(CAR_F(0x68), CAR_F(0x14)))));
  CAR_F(0x168) = GenDivF(value, CAR_F(0x10));
  FUN_0013e548(car, 0xffffffffu, context);

  /* Brake torque per axle from the grip its tyre can hold. */
  for (i = 0; i != 2; i++)
  {
    const u8 *tyre = (const u8 *) FUN_0013e68c(car, (u32) i << 1, 0);
    s32 strength = SETUP_U8(0x178 + i);
    float torque, radius;

    if (i == 0 || gen_arru8_004da050[2] == 1)
    {
      float load = i == 0 ? GenMulF(CAR_F(0x13cc), 0.5f) : GenAddF(GenMulF(CAR_F(0x13d0 + i * 4), 0.5f), CAR_F(0x3a4 + i * 0x74));
      float grip = FUN_001427ac(GenDivF(load, CAR_F(0x328 + i * 4)), (void *) (tyre + 0x224));

      torque = GenMulF(load, *(const SpecFloat *) (tyre + 8));
      torque = GenMulF(*(const SpecFloat *) (tyre + 0x16c), torque);
      torque = GenMulF(CAR_F(0x137c + i * 4), torque);
      torque = GenMulF(CAR_F(0x1350 + i * 4), torque);
      torque = GenMulF(grip, torque);
    }
    else
    {
      float rear_load = GenAddF(CAR_F(0x13d4), GenAddF(CAR_F(0x418), CAR_F(0x418)));

      torque = GenMulF(GenMulF((float) (scratch.words[0] * 10), GRAVITY), CAR_F(0x320));
      torque = GenDivF(GenMulF(torque, GenMulF(rear_load, 0.5f)), GenMulF(CAR_F(0x13cc), 0.5f));
    }
    radius = CAR_F(0x318 + i * 4);
    torque = GenMulF(GenMulF(torque, radius), GenDivF((float) (s32) gen_arru8_004da050[i], 100.0f));
    CAR_F(0x13a0 + i * 4) = torque;
    CAR_F(0x13b4 + i * 4) = GenMulF(SETUP_U8F(0x1a8 + i), 0.1f);
    CAR_F(0x13bc + i * 4) = GenMulF(SETUP_U8F(0x1aa + i), PERCENT);
    scratch.words[i] = gt_fpu_trunc_w(GenDivF(torque, 98.0f));
    if (gen_u8_004da04c != 0)
    {
      strength = scratch.words[i];
    }
    CAR_F(0x13c4 + i * 4) = strength == 0 ? 0.0f : GenDivF(radius, torque);
  }
  CAR_F(0x13a8) = GenMulF((float) (SETUP_U8(0x17a) * 10), GRAVITY);

  /* Suspension travel per axle. */
  for (i = 0; i != 2; i++)
  {
    u8 *spring = car + 0x360 + i * 0x74;
    float rate = *(SpecFloat *) (spring + 0x14);
    float height = CAR_F(0x60 + i * 4);
    float sag, base, bump, droop, top;

    if (rate != 0.0f)
    {
      *(SpecFloat *) (spring + 0x10) = GenDivF(GenMulF(GenNegF(CAR_F(0x13d0 + i * 4)), 0.5f), rate);
    }
    sag = *(SpecFloat *) (spring + 0x10);
    *(SpecFloat *) (spring + 0x0c) = GenAddF(GenSubF(CAR_F(0x318 + i * 4), height), sag);
    base = GenSubF(sag, height);
    bump = GenMulF(SETUP_U8F(0x92 + i), MILLI);
    if (height < bump)
    {
      bump = height;
    }
    *(SpecFloat *) (spring + 4) = GenAddF(bump, base);
    droop = GenMulF(SETUP_S16F(0x66 + i * 0x18), MILLI);
    if (height < droop)
    {
      droop = height;
    }
    *(SpecFloat *) spring = SETUP_S16(0x66 + i * 0x18) == 0 || droop <= bump ? GenAddF(bump, base) : GenAddF(droop, base);
    top = GenAddF(sag, GenMulF(SETUP_U8F(0x94 + i), MILLI));
    limit = GenDivF(*(SpecFloat *) (spring + 0x44), rate);
    *(SpecFloat *) (spring + 8) = limit < top ? limit : top;
  }
  {
    float front_top = CAR_F(0x368);
    float rear_top = CAR_F(0x3dc);
    float front_room = GenSubF(CAR_F(0x36c), front_top);
    float rear_room = GenSubF(CAR_F(0x3e0), rear_top);

    CAR_F(0x3ac) = front_top;
    CAR_F(0x420) = rear_top;
    if (rear_room < front_room)
    {
      CAR_F(0x420) = GenSubF(rear_top, GenSubF(front_room, rear_room));
    }
    else if (front_room < rear_room)
    {
      CAR_F(0x3ac) = GenSubF(front_top, GenSubF(rear_room, front_room));
    }
  }

  /* Top speed: first from the last gear at the rev limit, then from engine force against drag. */
  value = GenDivF(GenMulF((float) (s32) CAR_U16(0x23c), 0.10471976f), CAR_F(0x2f0 + CAR_U8(0x280) * 4));
  CAR_F(0x1360) = 333.33334f < value ? 333.33334f : value;
  value = GenMulF(CAR_F(0x13a0), CAR_F(0x320));
  value = GenAddF(value, value);
  CAR_F(0x13b0) = value;
  CAR_F(0x13ac) = GenDivF(CAR_F(0x68), GenAddF(value, value));
  FUN_00148a04(engine, scratch.floats, fuel);
  CAR_F(0x1358) = scratch.floats[0];
  CAR_F(0x135c) = GenMulF(scratch.floats[1], GRAVITY);
  if (FUN_00157ba4(gears) != 0)
  {
    s32 revs = *(SpecU16 *) (gears + 0x36) - 500;

    if (scratch.halves[4] < revs)
    {
      revs = scratch.halves[4];
    }
    *(SpecU16 *) (gears + 0x48) = (u16) revs;
  }
  if (FUN_0013ab40(gears) != 0)
  {
    CAR_F(0x1360) = 50.000004f;
  }
  else
  {
    s32 top_kmh = gt_fpu_trunc_w(GenMulF(CAR_F(0x1360), 3.6f));
    s32 gear = 1;
    s32 kmh;
    float traction;

    if (CAR_U8(0x270) == 0)
    {
      traction = GenMulF(FUN_003459b8(CAR_F(0x139c)), CAR_F(0x1380));
    }
    else if (CAR_U8(0x270) == 1)
    {
      traction = GenMulF(FUN_003459b8(CAR_F(0x1398)), CAR_F(0x137c));
    }
    else
    {
      traction = GenMulF(FUN_003459b8(CAR_F(0x1398)), CAR_F(0x137c));
      traction = GenMulF(GenAddF(traction, GenMulF(FUN_003459b8(CAR_F(0x139c)), CAR_F(0x1380))), 0.5f);
    }
    for (kmh = 0; kmh < top_kmh; kmh += top_kmh / 500 + 1)
    {
      float speed = GenMulF((float) kmh, KMH_TO_MS);
      float ratio = *(SpecFloat *) (gears + 0x80 + gear * 4);
      float squared, force, drag, revs, slip;
      s32 rpm;

      slip = 1.0f;
      revs = GenMulF(speed, ratio);
      FUN_00157bd8(gears, &revs, &slip);
      rpm = gt_fpu_trunc_w(GenDivF(GenMulF(revs, 60.0f), 6.2831855f));
      force = FUN_00147ff4(FUN_00147f60(revs, engine, fuel), revs, engine);
      force = GenMulF(traction, GenMulF(force, ratio));
      squared = GenMulF(speed, speed);
      if (FUN_00157ba4(gears) != 0)
      {
        force = GenMulF(force, slip);
      }
      drag = GenMulF(FUN_001427ac(speed, chassis + 4), *(SpecFloat *) (chassis + 0x14c));
      drag = GenMulF(drag, GenAddF(GenMulF(squared, CAR_F(0x1408)), GenAddF(GenMulF(squared, CAR_F(0x1404)), CAR_F(0x13cc))));
      value = GenMulF(squared, CAR_F(0x1400));
      if (CAR_U8(0x52) == 8)
      {
        value = GenMulF(value, FUN_00150ae0());
      }
      if (GenAddF(drag, value) < force)
      {
        CAR_F(0x1360) = speed;
      }
      if (FUN_00157ba4(gears) == 0 && gear < gears[0x10] && *(SpecU16 *) (gears + 0x36 + gear * 2) < rpm)
      {
        gear++;
      }
    }
  }
  FUN_00153044(scratch.floats[0], car, SETUP_U8(0x122));
  CAR_F(0x1368) = FUN_00144d04(car, scratch.floats);
  return 0;
}
