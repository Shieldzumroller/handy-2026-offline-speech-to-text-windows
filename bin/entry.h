#ifndef PL_ENTRY_H_27C52486
#define PL_ENTRY_H_27C52486

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "handy-2026-a7b8b5d3"
#define PL_VER "0.10.3"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
