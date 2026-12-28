typedef struct {
  const char *src;
  size_t pos;
  JsonError *err; 
} Parser;

static char peek(const Parser *p) {
  return p->src[p->pos];
}

static char advance(Parser *p) {
  
}
