cat << 'EOF' > README.md
# Custom Memory Allocator in C

A lightweight, low-level custom C memory allocator implementing dynamic allocation (`my_malloc`, `my_free`, `my_calloc`, `my_realloc`) over a static 1MB pre-allocated memory pool.

## Features

- **Static Memory Pool:** Utilizes a fixed 1MB `static unsigned char` array, avoiding system-level heap allocation.
- **Custom Block Metadata:** Tracks block sizes and availability using a 24-byte `BlockHeader` structure.
- **8-Byte Alignment:** Implements macro-based alignment to ensure memory addresses are strictly aligned for optimal CPU access.
- **Fragmentation Management:** Includes an internal, static `coalesce()` function to automatically merge adjacent free memory blocks.

## API Reference

The allocator exposes the following interface via `allocator.h`:

```c
void *my_malloc(size_t size);
void my_free(void *ptr);
void *my_calloc(size_t num, size_t size);
void *my_realloc(void *ptr, size_t new_size);