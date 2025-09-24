#ifndef HEADER_H
#define HEADER_H
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
// #define TITLE "TIT2"
// #define ARTIST "TPE1"
// #define ALBUM "TALB"
// #define YEAR "TYER"
// #define COMPOSER "TCOM"
// #define CONTENT "TCON"
void help_display();
void error_message();
void swap(char *str);
void view_tag(const char* filename);
void edit_tag(char* filename,char *value,char* tag);




// int big_to_num_synsafe(char *str);
// int big_to_num(char *str);
// void swap(char *str);
#endif