#include<stdio.h>
#include<string.h>
#include "mp3.h"
void edit(char filename[])
{
    int choice;

    FILE *fp;
    fp = fopen(filename, "rb");

    if(fp == NULL)
    {
        printf("Unable to open MP3 file\n");
        return;
    }

    FILE *temp;
    temp = fopen("temp.mp3", "wb");

    if(temp == NULL)
    {
        printf("Unable to create temporary file\n");
        fclose(fp);
        return;
    }

    unsigned char header[10];
     
    if(fread(header, 1, 10, fp) != 10)
    {
        printf("Unable to read ID3 header\n");
        fclose(fp);
        fclose(temp);
        remove("temp.mp3");
        return;
    }

    if(header[0] != 'I' || header[1] != 'D' || header[2] != '3')
    {
        printf("Invalid file\n");
        fclose(fp);
        fclose(temp);
        remove("temp.mp3");
        return;
    }
    fwrite(header, 1, 10, temp);

    if(header[0] != 'I' || header[1] != 'D' || header[2] != '3')
    {
        printf("Invalid file\n");
        fclose(fp);
        return;
    }

    unsigned int tag_size;
    unsigned int new_tag_size;

    tag_size = ((unsigned int)(header[6] & 0x7F) << 21) |
               ((unsigned int)(header[7] & 0x7F) << 14) |
               ((unsigned int)(header[8] & 0x7F) << 7) |
                (unsigned int)(header[9] & 0x7F);

    unsigned int remaining = tag_size;

    printf("\nMP3 file opened successfully\n");

    printf("\nEDIT MENU\n");
    printf("1. Title\n");
    printf("2. Album\n");
    printf("3. Artist\n");
    printf("4. Year\n");
    printf("5. Comment\n");
    printf("6. Genre\n");

    printf("Enter your choice: ");
    scanf("%d",&choice);

    char frame_id[5];
    
    switch(choice)
    {
        case 1:
            strcpy(frame_id, "TIT2");
            break;

        case 2:
            strcpy(frame_id, "TALB");
            break;

        case 3:
            strcpy(frame_id, "TPE1");
            break;

        case 4:
            strcpy(frame_id, "TYER");
            break;

        case 5:
            strcpy(frame_id, "COMM");
            break;

        case 6:
            strcpy(frame_id, "TCON");
            break;

        default:
            printf("Invalid choice\n");
            fclose(fp);
            fclose(temp);
            remove("temp.mp3");
            return;
    }

    char new_data[100];
    printf("Enter new value: ");
    scanf(" %99[^\n]",new_data);

    if(choice == 5)
    {
        unsigned char tag[3];

        fseek(fp, -128, SEEK_END);
        fread(tag, 1, 3, fp);

        if(tag[0] != 'T' || tag[1] != 'A' || tag[2] != 'G')
        {
            printf("ID3v1 Comment not found\n");
            fclose(fp);
            fclose(temp);
            remove("temp.mp3");
            return;
        }

        fseek(fp, 0, SEEK_SET);
        fseek(temp, 0, SEEK_SET);

        char buffer[1000];
        int bytes;

        while((bytes = fread(buffer, 1, 1000, fp)) > 0)
        {
            fwrite(buffer, 1, bytes, temp);
        }

        char comment[30];

        memset(comment, ' ', 30);
        strncpy(comment, new_data, 30);

        fseek(temp, -31, SEEK_END);
        fwrite(comment, 1, 30, temp);

        fclose(fp);
        fclose(temp);

        remove(filename);
        rename("temp.mp3", filename);

        printf("Comment updated successfully\n");
        return;
    }

    unsigned int new_size;
    int found = 0;

    unsigned char id[5];
    unsigned char size[4];
    unsigned char flag[2];

    unsigned int frame_size;
    unsigned int original_frame_size;

    while(remaining >= 10  && remaining <= tag_size)
    {
        if(fread(id, 1, 4, fp) != 4)
        break;
        
        id[4] = '\0';

        if(fread(size, 1, 4, fp) != 4)
        break;
        
        if(fread(flag, 1, 2, fp) != 2)
        break;

        frame_size = ((unsigned int)size[0] << 24) |
                    ((unsigned int)size[1] << 16) |
                    ((unsigned int)size[2] << 8)  |
                    (unsigned int)size[3];

        if(frame_size > remaining - 10)
        {
            printf("Invalid frame size\n");
            break;
        }

        original_frame_size = frame_size;

        remaining = remaining - 10 - frame_size;

        if(id[0] == '\0')
        {
            break;
        }

        if(strcmp((char *)id, frame_id) == 0)
        {
            found = 1;
            printf("Frame found\n");

            if(strcmp(frame_id, "COMM") == 0)
            {
                new_size = strlen(new_data) + 5;
            }
            else
            {
                new_size = strlen(new_data) + 1;
            }

            new_tag_size = tag_size - original_frame_size + new_size;

            size[0] = (new_size >> 24) & 0xFF;
            size[1] = (new_size >> 16) & 0xFF;
            size[2] = (new_size >> 8) & 0xFF;
            size[3] = new_size & 0xFF;

            fwrite(id, 1, 4, temp);
            fwrite(size, 1, 4, temp);
            fwrite(flag, 1, 2, temp);

            /* Then write frame data */
            if(strcmp(frame_id, "COMM") == 0)
            {
                unsigned char comm[5] = {0, 'e', 'n', 'g', 0};
                fwrite(comm, 1, 5, temp);
            }
            else
            {
                unsigned char encoding = 0;
                fwrite(&encoding, 1, 1, temp);
            }

            fwrite(new_data, 1, strlen(new_data), temp);

            fseek(fp, original_frame_size, SEEK_CUR);

            char buffer[1000];
            unsigned int bytes;

            while(remaining > 0)
            {
                bytes = (remaining > 1000) ? 1000 : remaining;

                fread(buffer, 1, bytes, fp);
                fwrite(buffer, 1, bytes, temp);

                remaining = remaining - bytes;
            }

            break;
        }
        else
        {
            fwrite(id, 1, 4, temp);
            fwrite(size, 1, 4, temp);
            fwrite(flag, 1, 2, temp);

            char buffer[1000];
            unsigned int bytes;

            while(frame_size > 0)
            {
                bytes = (frame_size > 1000) ? 1000 : frame_size;

                fread(buffer, 1, bytes, fp);
                fwrite(buffer, 1, bytes, temp);

                frame_size = frame_size - bytes;
            }
        }
    }

    fseek(fp, 10 + tag_size, SEEK_SET);

    if(found == 0)
    {
        printf("Selected frame not found\n");
        fclose(fp);
        fclose(temp);
        remove("temp.mp3");
        return;
    }

    header[6] = (new_tag_size >> 21) & 0x7F;
    header[7] = (new_tag_size >> 14) & 0x7F;
    header[8] = (new_tag_size >> 7) & 0x7F;
    header[9] = new_tag_size & 0x7F;

    fseek(temp, 6, SEEK_SET);
    fwrite(&header[6], 1, 4, temp);
    fseek(temp, 0, SEEK_END);

    char buffer[1000];
    int bytes;

    while((bytes = fread(buffer, 1, 1000, fp)) > 0)
    {
        fwrite(buffer, 1, bytes, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(filename);
    rename("temp.mp3", filename);
    printf("MP3 tag updated successfully\n");
}