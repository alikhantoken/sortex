/*
 * +--------------------------------------------------------------+
 * | Copyright (c) 2026. All Rights Reserved.                     |
 * | Author: Tokenov Alikhan, alikhantokenov@gmail.com            |
 * +--------------------------------------------------------------+
 */

#ifndef SORTEX_INPUT_BUFFER_H
#define SORTEX_INPUT_BUFFER_H

#include <stddef.h>
#include <stdint.h>

/*
 * +--------------------------------------------------------------+
 * |                          Data Types                          |
 * +--------------------------------------------------------------+
 */

#define INPUT_BUFFER_STACK_CAPACITY 256

// By default, static stack memory is used for initial capacity (optimization).
typedef struct {
  unsigned char stack_buffer[INPUT_BUFFER_STACK_CAPACITY];
  unsigned char* buffer;
  size_t length;
  size_t capacity;
} InputBuffer;

/*
 * +--------------------------------------------------------------+
 * |                          Public API                          |
 * +--------------------------------------------------------------+
 */

void input_buffer_init(InputBuffer *input_buffer);
void input_buffer_free(InputBuffer *input_buffer);

int input_buffer_is_on_stack(const InputBuffer *input_buffer);
int input_buffer_write_byte(InputBuffer *input_buffer, unsigned char byte_value);
int input_buffer_write_bytes(InputBuffer *input_buffer, const unsigned char *data, size_t size);
int input_buffer_write_u32(InputBuffer *input_buffer, uint32_t value);

#endif
