#include <stdio.h>
#include <string.h>
#include "string_utils.h"




int main() {
  int dec;
  char bin[100] = "";
  scanf("%d", &dec);
  if (dec < 0) {
    printf("Could not convert negative integer to binary \n");
    return 1;
  }
  
  if (dec == 0) printf("0 \n");

  while (dec != 0) {
    if (dec % 2 == 0){
      strcat(bin, "0");
    }
    else {
      strcat(bin, "1");
    }
    dec = dec / 2;
  }

  printf("%s\n", strrev(bin));
  return 0;
}
