/*
 * +--------------------------------------------------------------+
 * | Copyright (c) 2026. All Rights Reserved.                     |
 * | Author: Tokenov Alikhan, alikhantokenov@gmail.com            |
 * +--------------------------------------------------------------+
 */

#include "sortex_input_buffer.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define UINT32_BYTE_COUNT 4

/*
 * +--------------------------------------------------------------+
 * |                      Internal Functions                      |
 * +--------------------------------------------------------------+
 */

// Dynamically allocate memory for input buffer.
static int input_buffer_grow(InputBuffer *input_buffer, size_t needed)
{
    // Already enough memory space for input buffer.
    if (needed <= input_buffer->capacity - input_buffer->length)
        return 0;

    // Guarding from overflow of input buffer.
    if (needed > (SIZE_MAX - input_buffer->length))
        return 1;

    size_t required = input_buffer->length + needed;
    size_t new_capacity = input_buffer->capacity;

    // Increasing capacity until we get enough memory space.
    while (new_capacity < required)
    {
        if (new_capacity > SIZE_MAX / 2)
        {
            new_capacity = required;
            break;
        }
        new_capacity *= 2;
    }

    if (input_buffer_is_on_stack(input_buffer))
    {
        // Input buffer is still on stack.
        unsigned char *new_buffer = malloc(new_capacity);

        if (!new_buffer)
            return 1;

        memcpy(new_buffer, input_buffer->stack_buffer, input_buffer->length);
        input_buffer->buffer = new_buffer;
    }
    else
    {
        // Input buffer is in heap memory.
        unsigned char *new_buffer = realloc(input_buffer->buffer, new_capacity);

        if (!new_buffer)
            return 1;

        input_buffer->buffer = new_buffer;
    }

    input_buffer->capacity = new_capacity;

    return 0;
}

/*
 * +--------------------------------------------------------------+
 * |                          Public API                          |
 * +--------------------------------------------------------------+
 */

void input_buffer_init(InputBuffer *input_buffer)
{
    if (!input_buffer)
        return;

    input_buffer->buffer = input_buffer->stack_buffer;
    input_buffer->length = 0;
    input_buffer->capacity = INPUT_BUFFER_STACK_CAPACITY;
}

void input_buffer_free(InputBuffer *input_buffer)
{
    if (!input_buffer)
        return;

    if (!input_buffer_is_on_stack(input_buffer))
    {
        free(input_buffer->buffer);
        input_buffer->buffer = input_buffer->stack_buffer;
        input_buffer->capacity = INPUT_BUFFER_STACK_CAPACITY;
        input_buffer->length = 0;
    }
}

int input_buffer_is_on_stack(const InputBuffer *input_buffer)
{
    // Null returned if heap memory is used.
    if (!input_buffer)
        return 0;

    // Returns true if input buffer is still using stack memory.
    return input_buffer->buffer == input_buffer->stack_buffer;
}

// Write single byte to the buffer
int input_buffer_write_byte(InputBuffer *input_buffer, unsigned char byte_value)
{
    if (!input_buffer)
        return 1;
    if (input_buffer_grow(input_buffer, 1))
        return 1;

    input_buffer->buffer[input_buffer->length++] = byte_value;

    return 0;
}

// Write multiple bytes to the buffer.
int input_buffer_write_bytes(InputBuffer *input_buffer, const unsigned char *data, size_t size)
{
    if (!input_buffer)
        return 1;
    if (size == 0)
        return 0;
    if (!data)
        return 1;
    if (input_buffer_grow(input_buffer, size))
        return 1;

    // Append data to the end of the input buffer.
    memcpy((input_buffer->buffer + input_buffer->length), data, size);
    input_buffer->length += size;

    return 0;
}

// Serialize a UINT32 value into 4 bytes in big-endian order and append to the buffer.
int input_buffer_write_u32(InputBuffer *input_buffer, uint32_t value)
{
    unsigned char big_endian_bytes[UINT32_BYTE_COUNT];

    big_endian_bytes[0] = (unsigned char)((value >> 24) & 0xFFu); // MSB
    big_endian_bytes[1] = (unsigned char)((value >> 16) & 0xFFu);
    big_endian_bytes[2] = (unsigned char)((value >> 8)  & 0xFFu);
    big_endian_bytes[3] = (unsigned char)( value        & 0xFFu); // LSB

    return input_buffer_write_bytes(input_buffer, big_endian_bytes, UINT32_BYTE_COUNT);
}
