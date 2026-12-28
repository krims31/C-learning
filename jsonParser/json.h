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

typedef enum {
  JSON_OK = 0,
  JSON_ERR_MEMORY,
  JSON_ERR_UNEXPECTED_CHAR,
  JSON_ERR_UNTERMINATED_STRING,
  JSON_ERR_INVALID_NUMBER,
  JSON_ERR_TRAILING_DATA
} JsonErrorCode;

typedef struct JsonError {
  JsonErrorCode code;
  size_t pos;
} JsonError;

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
      size_t capacity; 
    } array;

    struct {
      JsonPair *pairs;
      size_t count;
      size_t capacity;
    } object;
  };
};


JsonValue *json_parse(const char *text, JsonError *err); 
void json_free(JsonValue *v);
char *json_stringify(const JsonValue *v);

#endif
