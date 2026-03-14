/*
 * +--------------------------------------------------------------+
 * | Copyright (c) 2026. All Rights Reserved.                     |
 * | Author: Tokenov Alikhan, alikhantokenov@gmail.com            |
 * +--------------------------------------------------------------+
 */

#include "sortex_input_buffer.h"
#include "sortex_integer.h"

#include <erl_nif.h>

/*
 * +--------------------------------------------------------------+
 * |                        Tag Constants                         |
 * +--------------------------------------------------------------+
 */

#define TAG_NEG_BIG   8
#define TAG_NEG_INT   9
#define TAG_POS_INT   10
#define TAG_POS_BIG   11
#define TAG_ATOM      12
#define TAG_REFERENCE 13
#define TAG_PORT      14
#define TAG_PID       15
#define TAG_TUPLE     16
#define TAG_LIST      17
#define TAG_BINARY    18
#define TAG_BIN_TAIL  19

static int encode_term(ErlNifEnv *env, InputBuffer *input_buffer, ERL_NIF_TERM term);

/*
 * +--------------------------------------------------------------+
 * |                        Type Encoders                         |
 * +--------------------------------------------------------------+
 */

static int encode_float(ErlNifEnv *env, InputBuffer *input_buffer, ERL_NIF_TERM term)
{
  return 1;
}

static int encode_atom(ErlNifEnv *env, InputBuffer *input_buffer, ERL_NIF_TERM term)
{
  return 1;
}

static int encode_tuple(ErlNifEnv *env, InputBuffer *input_buffer, ERL_NIF_TERM term)
{
  return 1;
}

static int encode_list(ErlNifEnv *env, InputBuffer *input_buffer, ERL_NIF_TERM term)
{
  return 1;
}

static int encode_binary(ErlNifEnv *env, InputBuffer *input_buffer, ERL_NIF_TERM term)
{
  return 1;
}

static int encode_map(ErlNifEnv *env, InputBuffer *input_buffer, ERL_NIF_TERM term)
{
  return 1;
}

/*
 * +--------------------------------------------------------------+
 * |                       Term Dispatcher                        |
 * +--------------------------------------------------------------+
 */

static int encode_term(ErlNifEnv *env, InputBuffer *input_buffer, ERL_NIF_TERM term)
{
  if (enif_is_number(env, term))
  {
    double double_value;

    if (enif_get_double(env, term, &double_value))
    {
      return encode_float(env, input_buffer, term);
    }

    return encode_integer(env, input_buffer, term);
  }

  if (enif_is_atom(env, term))
  {
    return encode_atom(env, input_buffer, term);
  }

  if (enif_is_tuple(env, term))
  {
    return encode_tuple(env, input_buffer, term);
  }

  if (enif_is_list(env, term))
  {
    return encode_list(env, input_buffer, term);
  }

  if (enif_is_binary(env, term))
  {
    return encode_binary(env, input_buffer, term);
  }

  if (enif_is_map(env, term))
  {
    return encode_map(env, input_buffer, term);
  }

  return 1;
}

/*
 * +--------------------------------------------------------------+
 * |                         NIF Exports                          |
 * +--------------------------------------------------------------+
 */

static ERL_NIF_TERM encode_nif(ErlNifEnv *env, int argc, const ERL_NIF_TERM argv[])
{
  if (argc != 1)
  {
    return enif_make_badarg(env);
  }

  InputBuffer input_buffer;
  input_buffer_init (&input_buffer);

  if (encode_term(env, &input_buffer, argv[0]))
    {
      input_buffer_free(&input_buffer);
      return enif_make_badarg(env);
    }

  ERL_NIF_TERM result;
  unsigned char *output = enif_make_new_binary(env, input_buffer.length, &result);

  if (!output)
  {
    input_buffer_free(&input_buffer);
    return enif_raise_exception(env, enif_make_atom(env, "enomem"));
  }

  memcpy(output, input_buffer.buffer, input_buffer.length);
  input_buffer_free(&input_buffer);

  return result;
}

static ERL_NIF_TERM decode_nif(ErlNifEnv *env, int argc, const ERL_NIF_TERM argv[])
{
  if (argc != 1)
  {
    return enif_make_badarg(env);
  }

  ErlNifBinary binary;

  if (!enif_inspect_binary(env, argv[0], &binary))
  {
    return enif_make_badarg(env);
  }

  (void) binary;

  return enif_raise_exception(env, enif_make_atom(env, "not_implemented"));
}

static ErlNifFunc nif_funcs[] = {
  {"encode", 1, encode_nif, 0},
  {"decode", 1, decode_nif, 0}
};

ERL_NIF_INIT(sortex, nif_funcs, NULL, NULL, NULL, NULL)
