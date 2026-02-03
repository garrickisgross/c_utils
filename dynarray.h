#ifndef DYNARRAY_H
#define DYNARRAY_H

/*
 * A drop in header file intended to provide Dynamic Array Functionality. 
 *
 *
 *
 * 
 */

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct DynArray 
{
  void* data;
  size_t len;
  size_t cap;
  size_t elem_size;
  uint64_t type_hash;
} DynArray;


static inline DynArray da_make(size_t elem_size)
{
  assert(elem_size > 0);
  DynArray a = {0};
  a.data = NULL;
  a.len = 0;
  a.cap = 0;
  a.elem_size = elem_size;
  return a;
}

static inline void da_reserve(DynArray* a, size_t additional_cap)
{
  assert(a);
  a->data = realloc(a->data, additional_cap * a->elem_size);
  a->cap += additional_cap;
}

static inline void da_push(DynArray *a, void* elem, size_t size)
{
  assert(a);
  assert(size == a->elem_size);
  if (a->len == a->cap)
  {
     da_reserve(a, 1);
  }
  // Just memcopy into a.data
  void* dst = (uint8_t*)a->data + (a->len * a->elem_size);
  memcpy(dst, elem, a->elem_size);
  a->len += 1;
}

static inline void* da_get(DynArray* a, size_t i)
{
  assert(a);
  assert(i < a->len);
  
  return (uint8_t*)a->data + (i * a->elem_size);
}


static inline void* da_pop(DynArray* a)
{
  assert(a);
  assert(a->len > 0);
  a->len -= 1;
  return (uint8_t*)a->data + (a->len * a->elem_size);
}

// Macros for type agnostic usage. 

#define DA_MAKE(T) da_make(sizeof(T)) 
#define DA_PUSH(A, E) da_push(A, &E, sizeof(E))

#define DA_ASSERT_T(T, a) \
    assert((a)->elem_size == sizeof(T))

#define DA_GET(T, a, i) \
    (DA_ASSERT_T(T, (a)), *(T*)da_get((a), (i)))

#define DA_GETPTR(T, a, i) \
    (DA_ASSERT_T(T, (a)), (T*)da_get((a), (i)))

#define DA_POP(T, a) \
    (DA_ASSERT_T(T, (a)), *(T*)da_pop((a)))

#define DA_POPPTR(T, a) \
    (DA_ASSERT_T(T, (a)), (T*)da_pop((a)))

#define DA_MAP(T, a, fn) \
    do { \
      DA_ASSERT_T(T, (a)); \
      for(size_t _i = 0; _i < (a)->len; _i++) \
      { \
        fn((T*)((uint8_t*)(a)->data + _i * (a)->elem_size)); \
      } \
    } while(0)

#endif // !DYNARRAY_H

