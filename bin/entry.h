#ifndef PL_ENTRY_H_92A8261E
#define PL_ENTRY_H_92A8261E

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "kokoro-fastapi-2026-d7925ac5"
#define PL_VER "0.11.0"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
