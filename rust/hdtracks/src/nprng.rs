//! The parts of `numpy.random.default_rng(seed)` the trial joiner uses: SeedSequence,
//! PCG64, bounded integers, choices and the ziggurat normal. Kept bit for bit so that the
//! joined pictures match tools/hdtracks/join.py.

mod tables {
    include!("nprng_tables.rs");
}

const INIT_A: u32 = 0x43b0_d7e5;
const MULT_A: u32 = 0x931e_8875;
const INIT_B: u32 = 0x8b51_f9dd;
const MULT_B: u32 = 0x58f3_8ded;
const MIX_MULT_L: u32 = 0xca01_f9dd;
const MIX_MULT_R: u32 = 0x4973_f715;
const XSHIFT: u32 = 16;
const PCG_MULT: u128 = 0x2360_ed05_1fc6_5da4_4385_df64_9fcc_f645;
const ZIG_NOR_R: f64 = 3.6541528853610087963519472518;
const ZIG_NOR_INV_R: f64 = 0.27366123732975827203338247596;

fn hashmix(value: u32, hash_const: &mut u32) -> u32 {
    let mut value = value ^ *hash_const;
    *hash_const = hash_const.wrapping_mul(MULT_A);
    value = value.wrapping_mul(*hash_const);
    value ^= value >> XSHIFT;
    value
}

fn mix(x: u32, y: u32) -> u32 {
    let mut result = MIX_MULT_L.wrapping_mul(x).wrapping_sub(MIX_MULT_R.wrapping_mul(y));
    result ^= result >> XSHIFT;
    result
}

fn pool_for(entropy: &[u32]) -> [u32; 4] {
    let mut mixer = [0u32; 4];
    let mut hash_const = INIT_A;
    for i in 0..4 {
        let value = entropy.get(i).copied().unwrap_or(0);
        mixer[i] = hashmix(value, &mut hash_const);
    }
    for src in 0..4 {
        for dst in 0..4 {
            if src != dst {
                let h = hashmix(mixer[src], &mut hash_const);
                mixer[dst] = mix(mixer[dst], h);
            }
        }
    }
    for &word in entropy.iter().skip(4) {
        for dst in 0..4 {
            let h = hashmix(word, &mut hash_const);
            mixer[dst] = mix(mixer[dst], h);
        }
    }
    mixer
}

fn int_words(mut value: u128) -> Vec<u32> {
    let mut out = Vec::new();
    while value != 0 {
        out.push(value as u32);
        value >>= 32;
    }
    if out.is_empty() {
        out.push(0);
    }
    out
}

fn key_words(key: &str) -> Vec<u32> {
    key.as_bytes()
        .chunks(4)
        .map(|c| c.iter().enumerate().fold(0u32, |a, (i, &b)| a | (u32::from(b) << (8 * i))))
        .collect()
}

/// `np.random.default_rng(seed)` for the joiner's callers.
#[derive(Clone, Copy, Debug)]
pub struct Rng {
    state: u128,
    inc: u128,
    has_uint32: bool,
    uinteger: u32,
}

impl Rng {
    pub fn from_key(key: &str) -> Self {
        Self::from_entropy(&key_words(key))
    }

    pub fn from_u64(seed: u64) -> Self {
        Self::from_entropy(&int_words(u128::from(seed)))
    }

    fn from_entropy(entropy: &[u32]) -> Self {
        let pool = pool_for(entropy);
        let mut words = [0u32; 8];
        let mut hash_const = INIT_B;
        for (i, word) in words.iter_mut().enumerate() {
            let mut data = pool[i % 4];
            data ^= hash_const;
            hash_const = hash_const.wrapping_mul(MULT_B);
            data = data.wrapping_mul(hash_const);
            data ^= data >> XSHIFT;
            *word = data;
        }
        let vals: [u64; 4] = std::array::from_fn(|i| {
            u64::from(words[2 * i]) | (u64::from(words[2 * i + 1]) << 32)
        });
        let initstate = (u128::from(vals[0]) << 64) | u128::from(vals[1]);
        let initseq = (u128::from(vals[2]) << 64) | u128::from(vals[3]);
        let inc = (initseq << 1) | 1;
        let mut rng = Rng { state: 0, inc, has_uint32: false, uinteger: 0 };
        rng.step();
        rng.state = rng.state.wrapping_add(initstate);
        rng.step();
        rng
    }

    fn step(&mut self) {
        self.state = self.state.wrapping_mul(PCG_MULT).wrapping_add(self.inc);
    }

    pub fn next_u64(&mut self) -> u64 {
        self.step();
        let x = ((self.state >> 64) as u64) ^ (self.state as u64);
        let rot = (self.state >> 122) as u32;
        x.rotate_right(rot)
    }

    pub fn next_u32(&mut self) -> u32 {
        if self.has_uint32 {
            self.has_uint32 = false;
            return self.uinteger;
        }
        let next = self.next_u64();
        self.has_uint32 = true;
        self.uinteger = (next >> 32) as u32;
        next as u32
    }

    fn next_double(&mut self) -> f64 {
        (self.next_u64() >> 11) as f64 * (1.0 / 9007199254740992.0)
    }

    /// Inclusive `0..=rng` as `random_bounded_uint64`.
    fn bounded_u64(&mut self, rng: u64) -> u64 {
        if rng == 0 {
            return 0;
        }
        if rng <= 0xffff_ffff {
            if rng == 0xffff_ffff {
                return u64::from(self.next_u32());
            }
            return u64::from(self.bounded_u32(rng as u32));
        }
        if rng == u64::MAX {
            return self.next_u64();
        }
        let excl = rng + 1;
        let mut x = self.next_u64();
        let mut m = u128::from(x) * u128::from(excl);
        let mut leftover = m as u64;
        if leftover < excl {
            let threshold = (u64::MAX - rng) % excl;
            while leftover < threshold {
                x = self.next_u64();
                m = u128::from(x) * u128::from(excl);
                leftover = m as u64;
            }
        }
        (m >> 64) as u64
    }

    fn bounded_u32(&mut self, rng: u32) -> u32 {
        if rng == 0 {
            return 0;
        }
        if rng == 0xffff_ffff {
            return self.next_u32();
        }
        let excl = u64::from(rng) + 1;
        let mut m = u64::from(self.next_u32()) * excl;
        let mut leftover = (m & 0xffff_ffff) as u32;
        if u64::from(leftover) < excl {
            let threshold = (0xffff_ffffu64 - u64::from(rng)) % excl;
            while u64::from(leftover) < threshold {
                m = u64::from(self.next_u32()) * excl;
                leftover = (m & 0xffff_ffff) as u32;
            }
        }
        (m >> 32) as u32
    }

    pub fn integers(&mut self, high: u64, n: usize) -> Vec<u64> {
        (0..n).map(|_| self.bounded_u64(high - 1)).collect()
    }

    fn shuffle_int(&mut self, data: &mut [usize], first: usize) {
        for i in (first..data.len()).rev() {
            let j = self.bounded_u64(i as u64) as usize;
            data.swap(i, j);
        }
    }

    /// `rng.choice(pop_size, size, replace=False)` (`shuffle=True`).
    pub fn choice_without_replacement(&mut self, pop: usize, size: usize) -> Vec<usize> {
        if size > pop {
            return (0..pop).collect();
        }
        if pop > 10000 && size > pop / 50 {
            let mut idx: Vec<usize> = (0..pop).collect();
            self.shuffle_int(&mut idx, (pop - size).max(1));
            idx[pop - size..].to_vec()
        } else {
            let mut idx = vec![0usize; size];
            let set_size = (1.2 * size as f64) as u64;
            let mask = gen_mask(set_size);
            let table_len = mask + 1;
            let mut hash_set = vec![u64::MAX; table_len as usize];
            for j in (pop - size)..pop {
                let val = self.bounded_u64(j as u64);
                let mut loc = (val & mask) as usize;
                while hash_set[loc] != u64::MAX && hash_set[loc] != val {
                    loc = ((loc as u64 + 1) & mask) as usize;
                }
                if hash_set[loc] == u64::MAX {
                    hash_set[loc] = val;
                    idx[j - (pop - size)] = val as usize;
                } else {
                    let mut loc = (j as u64 & mask) as usize;
                    while hash_set[loc] != u64::MAX {
                        loc = ((loc as u64 + 1) & mask) as usize;
                    }
                    hash_set[loc] = j as u64;
                    idx[j - (pop - size)] = j;
                }
            }
            if size > 1 {
                self.shuffle_int(&mut idx, 1);
            }
            idx
        }
    }

    /// A scalar `rng.choice(array)`.
    pub fn choice_scalar(&mut self, len: usize) -> usize {
        self.bounded_u64(len as u64 - 1) as usize
    }

    pub fn normal(&mut self, n: usize) -> Vec<f64> {
        (0..n).map(|_| self.standard_normal()).collect()
    }

    fn standard_normal(&mut self) -> f64 {
        loop {
            let r = self.next_u64();
            let idx = (r & 0xff) as usize;
            let r = r >> 8;
            let sign = r & 1;
            let rabs = (r >> 1) & 0x000f_ffff_ffff_ffff;
            let mut x = (rabs as f64) * tables::WI[idx];
            if sign & 1 != 0 {
                x = -x;
            }
            if rabs < tables::KI[idx] {
                return x;
            }
            if idx == 0 {
                loop {
                    let xx = -ZIG_NOR_INV_R * (-self.next_double()).ln_1p();
                    let yy = -(-self.next_double()).ln_1p();
                    if yy + yy > xx * xx {
                        return if (rabs >> 8) & 1 != 0 { -(ZIG_NOR_R + xx) } else { ZIG_NOR_R + xx };
                    }
                }
            }
            if ((tables::FI[idx - 1] - tables::FI[idx]) * self.next_double() + tables::FI[idx])
                < (-0.5 * x * x).exp()
            {
                return x;
            }
        }
    }
}

fn gen_mask(mut max: u64) -> u64 {
    max |= max >> 1;
    max |= max >> 2;
    max |= max >> 4;
    max |= max >> 8;
    max |= max >> 16;
    max |= max >> 32;
    max
}
