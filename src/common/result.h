#ifndef RESULT_H
#define RESULT_H

#include <stdbool.h>

#define UNKNOWN_ERROR "Unknown error"

#define DEFINE_RESULT_TYPE(Type)                         \
    typedef struct                                       \
    {                                                    \
        bool ok;                                         \
        Type value;                                      \
        const char *err_msg;                             \
    } R##Type;                                           \
    static inline R##Type R##Type##_ok(Type v)           \
    {                                                    \
        return (R##Type){true, v, NULL};                 \
    }                                                    \
    static inline R##Type R##Type##_err(const char *msg) \
    {                                                    \
        if (msg == NULL)                                 \
            msg = UNKNOWN_ERROR;                         \
        return (R##Type){false, (Type){0}, msg};         \
    }                                                    \
    static inline bool R##Type##_is_err(R##Type r)       \
    {                                                    \
        return !r.ok;                                    \
    }

typedef struct
{
    bool ok;
    const char *err_msg;
} RVoid;

static inline RVoid RVoid_ok(void)
{
    return (RVoid){true, NULL};
}

static inline RVoid RVoid_err(const char *msg)
{
    if (msg == NULL)
        msg = UNKNOWN_ERROR;
    return (RVoid){false, msg};
}

#endif // RESULT_H
