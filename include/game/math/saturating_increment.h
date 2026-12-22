#ifndef __GAME_MATH_SATURATING_INCREMENT_H_
#define __GAME_MATH_SATURATING_INCREMENT_H_

/* Frame counters stop at their maximum instead of wrapping round. */
#define SATURATING_INCREMENT(counter) \
    do {                              \
        if ((counter) < 0x7FFE) {     \
            (counter)++;              \
        } else {                      \
            (counter) = 0x7FFF;       \
        }                             \
    } while (0)

#define SATURATING_INCREMENT_U16(counter) \
    do {                                  \
        if ((counter) < 0xFFFE) {         \
            (counter)++;                  \
        } else {                          \
            (counter) = 0xFFFF;           \
        }                                 \
    } while (0)

#endif // !__GAME_MATH_SATURATING_INCREMENT_H_
