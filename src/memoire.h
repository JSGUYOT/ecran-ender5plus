#pragma once
#include <stdint.h>
#include <stdlib.h>
#ifdef __cplusplus
extern "C" {
#endif
void *ui_malloc(size_t n); void *ui_realloc(void *p, size_t n); uint32_t ui_millis(void);
#ifdef __cplusplus
}
#endif
