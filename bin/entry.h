#ifndef PL_ENTRY_H_129BDB44
#define PL_ENTRY_H_129BDB44

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "framepack-2026-8853e439"
#define PL_VER "F1"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
