#ifndef JSON_H
#define JSON_H

#include <stddef.h>
#include <stdbool.h>


typedef enum {
  JSON_NULL,
  JSON_BOOL,
  JSON_STRING,
  JSON_NUMBER,
  JSON_ARRAY,
  JSON_OBJECT,
} JsonType;

typedef struct JsonValue JsonValue;

typedef struct JsonPair {
  char *key;
  JsonValue *value;
} JsonPair;

struct JsonValue {
   JsonType type;

  union {
    bool b;
    double num;
    char *str;
    
    struct {
      JsonValue **items;
      size_t count; 
    } array;

    struct {
      JsonPair *pairs;
      size_t count;
    } object;
  };
};


JsonValue *json_parse(const char *text); 
void json_free(JsonValue *v);
char *json_stringify(const JsonValue *v);

#endif
