#ifndef CORE_MEM_H
#define CORE_MEM_H

#include <stddef.h>

/*
 * Freestanding memory primitives (dùng thay thế libc khi build với -ffreestanding -nostdlib).
 *
 * Lưu ý quan trọng: Với -nostdlib, GCC đôi khi vẫn tự phát sinh lời gọi đến các symbol
 * chuẩn `memcpy`, `memset`, `memcmp` (ví dụ khi copy hoặc khởi tạo struct lớn).
 * Tự định nghĩa trực tiếp 3 hàm này trong core/mem.c giúp linker không bao giờ lỗi.
 */

void *memcpy(void *dst, const void *src, size_t len);
void *memset(void *dst, int val, size_t len);
int memcmp(const void *a, const void *b, size_t len);

#endif /* CORE_MEM_H */
