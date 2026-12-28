// names.h -- names of ours for numbers that several files use

#ifndef HH_NAMES_H
#define HH_NAMES_H

// Angles are in radians. The original's constants are PI divided by a whole number, or times a short one: 36 of its 38 angles come out to the last bit that way,
// because the compiler cuts off after every step, and from degrees (15.0f * PI / 180.0f) only 21 do
#define PI 3.1415926f

// Brings an angle that is off by one turn at most into the range from -M_PI to M_PI. That it was a macro shows in the original: all of it stands on the line
// that uses it, and works the angle out anew at every place (NormalizeEulerAngle and five more functions). The names are ours
#define RAD_FROM_ABOVE(x) ((x) > M_PI ? (x) - M_PI * 2.0 : (x))
#define RAD_FROM_BELOW(x) ((x) < -M_PI ? (x) + M_PI * 2.0 : (x))
#define NORMALIZE_RAD(x) RAD_FROM_BELOW(RAD_FROM_ABOVE(x))

// The smaller and the larger of two values, and x rounded up to a multiple of n
#define MIN(x, y) ((x) > (y) ? (y) : (x))
#define MAX(x, y) ((x) > (y) ? (x) : (y))
#define ROUND_UP(x, n) (((x) + (n) - 1) / (n) * (n))

// An address as the DMA controller wants it, and one at which the processor goes past its cache
#define DMA_ADDRESS(p) ((u_int) (p) & 0x0FFFFFFF)
#define UNCACHED(p) (DMA_ADDRESS(p) | 0x20000000)

// What the decoder of a film's pictures does, StVideoDec.state
#define VD_STATE_NORMAL 0
#define VD_STATE_ABORT 1                // the player has had enough
#define VD_STATE_FLUSH 2                // the file is at its end, and only what has been read is left
#define VD_STATE_END 3

// The flags of DmaEnv_entry(): what becomes of a block of data. DmaEnv_close() has what each does
#define DMAENV_REF 0x01                 // the chain refers to it
#define DMAENV_CALL 0x02                // it is a chain of its own
#define DMAENV_ALLOC 0x04               // DmaEnv_entry() allocated it, and DmaEnv_destroy() frees it
#define DMAENV_FLUSH 0x08               // waits until all that was sent before is drawn
#define DMAENV_DIRECT 0x10              // goes to the graphics synthesizer
#define DMAENV_UNPACK 0x40              // goes into the memory of vector unit 1
#define DMAENV_MSCAL 0x80               // starts a program of vector unit 1, and has more codes for vector interface 1

#endif
