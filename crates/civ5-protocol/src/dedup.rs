/// Sliding-window 256-packet sequence deduplicator.
///
/// Ensures that when small control/sync packets are transmitted redundantly
/// (e.g. `critical_packet_redundancy = 2`) across lossy Internet links,
/// Civ 5 receives each logical datagram at most once.
#[derive(Debug, Clone)]
pub struct SeqDeduplicator {
    initialized: bool,
    highest_seq: u32,
    /// 4 x 64-bit bitset covering `[highest_seq - 255 ..= highest_seq]`.
    window: [u64; 4],
}

impl Default for SeqDeduplicator {
    fn default() -> Self {
        Self::new()
    }
}

impl SeqDeduplicator {
    pub fn new() -> Self {
        Self {
            initialized: false,
            highest_seq: 0,
            window: [0; 4],
        }
    }

    /// Returns `true` if `seq` is new and should be delivered; `false` if it is a duplicate or too old.
    pub fn accept(&mut self, seq: u32) -> bool {
        if !self.initialized {
            self.initialized = true;
            self.highest_seq = seq;
            self.window = [0; 4];
            self.set_bit(0);
            return true;
        }

        let diff = seq.wrapping_sub(self.highest_seq) as i32;
        if diff > 0 {
            let shift = diff as u32;
            self.shift_left(shift);
            self.highest_seq = seq;
            self.set_bit(0);
            true
        } else {
            let age = (-diff) as u32;
            if age >= 256 {
                // Packet is older than our 256-packet window — drop stale duplicate.
                return false;
            }
            if self.get_bit(age) {
                return false;
            }
            self.set_bit(age);
            true
        }
    }

    #[inline]
    fn get_bit(&self, age: u32) -> bool {
        let word = (age / 64) as usize;
        let bit = age % 64;
        (self.window[word] & (1u64 << bit)) != 0
    }

    #[inline]
    fn set_bit(&mut self, age: u32) {
        let word = (age / 64) as usize;
        let bit = age % 64;
        self.window[word] |= 1u64 << bit;
    }

    fn shift_left(&mut self, amount: u32) {
        if amount >= 256 {
            self.window = [0; 4];
            return;
        }
        let word_shift = (amount / 64) as usize;
        let bit_shift = amount % 64;
        let mut next = [0u64; 4];
        for i in 0..4 {
            let dst = i + word_shift;
            if dst < 4 {
                next[dst] |= self.window[i] << bit_shift;
                if bit_shift > 0 && dst + 1 < 4 {
                    next[dst + 1] |= self.window[i] >> (64 - bit_shift);
                }
            }
        }
        self.window = next;
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn deduplicates_in_order_and_out_of_order() {
        let mut d = SeqDeduplicator::new();
        assert!(d.accept(1));
        assert!(!d.accept(1));
        assert!(d.accept(3));
        assert!(d.accept(2));
        assert!(!d.accept(2));
        assert!(!d.accept(3));
        assert!(d.accept(100));
        assert!(d.accept(4));
        assert!(!d.accept(4));
        // Jump > 256 resets window cleanly
        assert!(d.accept(500));
        assert!(!d.accept(500));
        assert!(!d.accept(100)); // too old
        assert!(d.accept(499));
    }
}
