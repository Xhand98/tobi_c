
#include <errno.h>
#include <ctype.h>
#include <stdbool.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#include "string_utils.h"

char * decimal_to_bin(long value) {
    char bin[64]="";
   if (value < 0) {
      fprintf(stderr, "Error: Could not convert negative integer to binary \n.");
     // return 1;
   }

   if (value == 0) {
     printf("0 \n");
     return 0;
   }

   while (value != 0) {
     if (value % 2 == 0){
       strcat(bin, "0");
     }
     else {
       strcat(bin, "1");
     }
     value = value / 2;
   }
   char *rev; rev = strrev(bin);
   if (rev == NULL || rev[0] == '\0') {
     fprintf(stderr, "Error: String is either NULL or empty.");
     // return 1;
   }

   // printf("%s\n", rev);

   return rev;
}

long binary_to_dec(char bin[]) {
    char *rev; rev = strrev(bin);
    long value = 0;
    for (unsigned long i = 0 ; i < strlen(bin); i++) {
        if (rev[i] == '1') {
        value += pow(2, i);
        }
    }
    return value;
}

char * decimal_to_hex(long value) {
    char hex[64]="";
   if (value < 0) {
      fprintf(stderr, "Error: Could not convert negative integer to binary \n.");
     // return 1;
   }

   if (value == 0) {
     printf("0 \n");
     return 0;
   }

   while (value != 0) {
       int res =  value % 16;
       if  (res > 9) {
           switch (res) {
               case 10:
                   strcat(hex, "a");
                   break;
               case 11:
                   strcat(hex, "b");
                   break;
               case 12:
                   strcat(hex, "c");
                   break;
               case 13:
                   strcat(hex,  "d");
                   break;
               case 14:
                   strcat(hex, "e");
                   break;
               case 15:
                   strcat(hex, "f");
                   break;
           }

           } else {
               char str[2];
               snprintf(str, sizeof(str), "%d", res);
               strcat(hex, str);
           }
       value = value / 16;
       }
   char *rev; rev = strrev(hex);
   if (rev == NULL || rev[0] == '\0') {
     fprintf(stderr, "Error: String is either NULL or empty.");
     // return 1;
   }

   printf("%s\n", rev);
   return rev;

}

char * hex_to_bin(char hex[]) {
    char *rev; rev = strrev(hex);
    long value = 0;
    for (unsigned long i = 0 ; i < strlen(hex); i++) {
        if (rev[i] == 'a') value += pow(16, i) * 10;
        else if (rev[i] == 'b') value += pow(16, i) * 11;
        else if (rev[i] == 'c') value += pow(16, i) * 12;
        else if (rev[i] == 'd') value += pow(16, i) * 13;
        else if (rev[i] == 'e') value += pow(16, i) * 14;
        else if (rev[i] == 'f') value += pow(16, i) * 15;
        else { value += pow(16, i) * (rev[i] - '0'); }
    }
    // printf("%ld \n", value);
    // free(rev);
    return decimal_to_bin(value);
}

char * decimal_to_oct(long value) {
    char oct[64]="";
   if (value < 0) {
      fprintf(stderr, "Error: Could not convert negative integer to binary \n.");
     // return 1;
   }

   if (value == 0) {
     printf("0 \n");
     return 0;
   }

   while (value != 0) {
       int res =  value % 8;

               char str[2];
               snprintf(str, sizeof(str), "%d", res);
               strcat(oct, str);

       value = value / 8;
       }
   char *rev; rev = strrev(oct);
   if (rev == NULL || rev[0] == '\0') {
     fprintf(stderr, "Error: String is either NULL or empty.");
     // return 1;
   }

   printf("%s\n", rev);
   return rev;

}

char * oct_to_bin(char oct[]) {
    char *rev; rev = strrev(oct);
    long value = 0;
    for (unsigned long i = 0 ; i < strlen(oct); i++) {
     value += pow(8, i) * (rev[i] - '0');
    }
    // printf("%ld \n", value);
    // free(rev);
    return decimal_to_bin(value);
}

void help_text() {
    char *intended_use = "usage: tobi_c [-r] value";
    printf("%s \n", intended_use);

    //usage: at [-q x] [-f file] [-m] time
    //       at -c job [job ...]
    //       at [-f file] -t [[CC]YY]MMDDhhmm[.SS]
    //       at -r job [job ...]
    //       at -l -q queuename
    //       at -l [job ...]
    //       atq [-q x] [-v]
    //       atrm job [job ...]
    //       batch [-f file] [-m]
}

int main(int argc, char *argv[]) {
    bool reverse = false;
    bool hex = false;
    bool oct = false;
    bool decimal = false;
    char *value = NULL;
    for (int i = 1; i < argc; i ++) {
        if (strcmp(argv[i],"-r") == 0) { reverse = true; }
        else if (strcmp(argv[i], "-hx") == 0) { hex = true; }
        else if (strcmp(argv[i], "-ot") == 0) { oct = true; }
        else if (strcmp(argv[i], "-d") == 0) { decimal = true; }
        else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) { help_text(); return 0; }
        else if (argv[i][0] == '-' && argv[i][1] != '\0') {
                    fprintf(stderr, "Unknown option: %s\n", argv[i]);
                    return 1;
                }
        else { if (value != NULL) { fprintf(stderr, "Error: Can't have more than 2 values.. \n");} else {value = argv[i];}}
    }
    if (value == NULL) {
        fprintf(stderr, "Error: Only one value is allowed. \n");
        help_text();
        return 1;
    }

    if (decimal) {
        if (hex) { printf("%lu \n", binary_to_dec(hex_to_bin(value)));}
        else if (oct) {printf("%lu \n", binary_to_dec(oct_to_bin(value)));}
        else {printf("%lu \n", binary_to_dec(value));}
    }

    if (reverse) {
        if (hex) { printf("%s \n", hex_to_bin(value));}
        else if (oct) { printf("%s \n", oct_to_bin(value));}
        else {printf("%s \n", hex_to_bin(value));}
        return 0;
    }
    errno = 0;

    char *endptr = NULL;
    long dec = strtol(value, &endptr, 10);
    if (endptr == value || *endptr != '\0' || errno == ERANGE) {
        fprintf(stderr, "Error: invalid decimal value.\n");
        return 1;
    }
    if (hex) { printf("%s \n", decimal_to_hex(dec)) ;}
    else if (oct) {  printf("%s \n", decimal_to_oct(dec));}
    else { printf("%s \n", decimal_to_bin(dec)); }
}
