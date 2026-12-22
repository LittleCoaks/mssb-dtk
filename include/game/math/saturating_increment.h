#ifndef __GAME_MATH_SATURATING_INCREMENT_H_
#define __GAME_MATH_SATURATING_INCREMENT_H_

/* Frame counters stop at their maximum instead of wrapping round. */
#define SATURATING_INCREMENT(counter) \
    do {                              \
        if ((counter) < (S16_MAX - 1)) {     \
            (counter)++;              \
        } else {                      \
            (counter) = S16_MAX;       \
        }                             \
    } while (0)

#define SATURATING_INCREMENT_U16(counter) \
    do {                                  \
        if ((counter) < (U16_MAX - 1)) {         \
            (counter)++;                  \
        } else {                          \
            (counter) = U16_MAX;           \
        }                                 \
    } while (0)

#endif // !__GAME_MATH_SATURATING_INCREMENT_H_
