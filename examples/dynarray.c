#include <stdio.h>
#include "./dynarray.h"

typedef struct Coords
{
  int x, y;
} Coords;

void inc_coords(Coords* c){
  c->x++;
  c->y++;
}

int main()
{
    
  DynArray a = DA_MAKE(Coords);
  
  Coords c = {0, 0};
  Coords d = {1, 1};
  
  printf("\n\nPushing two new values in empty, newly initialized Dynamic Array\n");
  DA_PUSH(&a, c);
  DA_PUSH(&a, d);
  printf("Initial Length: %d\n\n", a.len);
  
  
  printf("Popping a value returns that value and removes it from the array.\n");
  Coords r = DA_POP(Coords, &a);
  printf("Popped Value: (%d, %d)\n", r.x, r.y);
  printf("Length after pop: %d\n\n", a.len);
  
  

  printf("Pushing value back on and looping through, printing the value and ptr to each.\n");
  DA_PUSH(&a, d);
  for (int i = 0; i < a.len; i++)
  {
    Coords val = DA_GET(Coords, &a, i);
    printf("(%d, %d)\n", val.x, val.y);

    Coords *ptr = DA_GETPTR(Coords, &a, i);
    printf("Pointer: %p\n", ptr);
  }


  printf("\n");
  printf("Mapping over each element and adding one to the coordinates. DA_MAP(Coords, &a, inc_coords)\n");
  DA_MAP(Coords, &a, inc_coords);
  for (int i = 0; i < a.len; i++)
  {
    Coords val = DA_GET(Coords, &a, i);
    printf("(%d, %d)\n", val.x, val.y);

    Coords *ptr = DA_GETPTR(Coords, &a, i);
    printf("Pointer: %p\n", ptr);
  }

  printf("\n");
  printf("The Array makes copies. Comparing to initial pointers. \n");
  printf("c coords: %p\tvalue in array: %p\n", &c, DA_GETPTR(Coords, &a, 0));
  printf("d coords: %p,\tvalue in array: %p\n", &d, DA_GETPTR(Coords, &a, 1));
  

  return 0;
}
