#include "mem.h"
#include <stdint.h>

/*
 * TODO (Phase 0/1): Tự triển khai memcpy, memset, memcmp chuẩn freestanding.
 * (Hiện để bản tối thiểu tránh unused warning để biên dịch Phase 0 ngay lập tức.)
 */

void *memcpy(void *dst, const void *src, size_t len) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    while (len--) {
        *d++ = *s++;
    }
    return dst;
}

void *memset(void *dst, int val, size_t len) {
    uint8_t *d = (uint8_t *)dst;
    while (len--) {
        *d++ = (uint8_t)val;
    }
    return dst;
}

int memcmp(const void *a, const void *b, size_t len) {
    const uint8_t *pa = (const uint8_t *)a;
    const uint8_t *pb = (const uint8_t *)b;
    while (len--) {
        if (*pa != *pb) {
            return (int)*pa - (int)*pb;
        }
        pa++;
        pb++;
    }
    return 0;
}
