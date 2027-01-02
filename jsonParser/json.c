#include "json.h"
#include <stdlib.h>

typedef struct {
  const char *src;
  size_t pos;
  JsonError *err;
} Parser;

static char peek(Parser *p) { return p->src[p->pos]; }

static char advance(Parser *p) {
  char c = p->src[p->pos];
  if (c != '\0')
    p->pos++;
  return c;
}

static void skip_whitespace(Parser *p) {
  char c = peek(p);
  while (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
    advance(p);
    c = peek(p);
  }
}

void set_error(Parser *p, JsonErrorCode code) {
  if (p->err == NULL)
    return;
  if (p->err->code != JSON_OK)
    return;
  p->err->code = code;
  p->err->pos = p->pos;
}

void json_value() {}

void json_null() {}

void json_true() {}

void json_false() {}

JsonValue *json_parse(const char *text, JsonError *err) {
  Parser p = {.src = text, .pos = 0, .err = err};

  if (err != NULL) {
    err->code = JSON_OK;
    err->pos = 0;
  }
}

void json_free(JsonValue *v) {
  if (v == NULL)
    return;

  switch (v->type) {
  case JSON_STRING:
    free(v->str);
    break;
  case JSON_ARRAY:
    for (size_t i = 0; i < v->array.count; i++) {
      json_free(v->array.items[i]);
    }
    free(v->array.items);
    break;
  case JSON_OBJECT:
    for (size_t i = 0; i < v->object.count; i++) {
      free(v->object.pairs[i].key);
      json_free(v->object.pairs[i].value);
    }
    free(v->object.pairs);
    break;
  case JSON_NULL:
  case JSON_BOOL:
  case JSON_NUMBER:
  }
  free(v);
}
