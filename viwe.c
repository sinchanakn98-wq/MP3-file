#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "mp3.h"
int valid(char filename[])
{
    FILE *fp;
    int i;
    char header[3];
    fp=fopen(filename,"r");
    if(fp==NULL)
    {
        printf("File opening is faild\n");
        return 1;
    }
    if(fread(header,sizeof(char),3,fp)==3)
    {
        if(memcmp(header,"ID3",3)==0)
        {
           printf("The given file is mp3 file\n");
        }
        else
        {
          printf("The given file is not mp3 file\n");
        }
    }
}
int view(char filename[])
{
   FILE *fp;
    int i;
    fp=fopen(filename,"rb");
    if(fp==NULL)
    {
        printf("File opening is faild\n");
        return 1;
    } 
    fseek(fp,10,SEEK_SET);
    printf("---------------MP3 TAG REDAR---------------\n");
  while(1)
  {
    char tag[5] = {0};

        if(fread(tag, 1, 4, fp) != 4)
            break;

        if(tag[0] == '\0')
        break;
       convert(tag);
unsigned char size[4];
unsigned int frame_size;

fread(size, 1, 4, fp);
frame_size = ((unsigned int)size[0] << 24) |
             ((unsigned int)size[1] << 16) |
             ((unsigned int)size[2] << 8) |
             (unsigned int)size[3];
unsigned char flag[5];             
fseek(fp,3,SEEK_CUR);
unsigned char data[frame_size];
fread(data,1,frame_size-1,fp);
data[frame_size-1] = '\0';
for(i=0;data[i]!='\0';i++)
{
printf("%c",data[i]);
}
printf("\n");
}
printf("--------------------------------------------\n");
fclose(fp);
return 0;
}
void convert(char tag[])
{
    if(strcmp(tag,"TIT2")==0)
    {
        printf("TITLE-");
    }
     else if(strcmp(tag,"TPE1")==0)
    {
        printf("ARTIST-");
    }
    else if(strcmp(tag,"TALB")==0)
    {
        printf("ALBUM-");
    }
    else if(strcmp(tag,"TYER")==0)
    {
        printf("YEAR-");
    }
    else if(strcmp(tag,"TCON")==0)
    {
        printf("GENRE-");
    }
     else if(strcmp(tag,"COMM")==0)
    {
        printf("COMMENT-");
    }
    
    
}