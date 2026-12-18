#ifndef MP3_H
#define MP3_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int valid(char filename[]);
int view(char filename[]);
void convert(char tag[]);
void edit(char filename[]);
void help();
#endif