#include "mp3_header.h"

void tag_to_name(char *TAG)
{
    if(strcmp(TAG, "TPE1") == 0)
    {
        printf("Artist name : ");
    }
    else if(strcmp(TAG, "TALB") == 0)
    {
        printf("Album name : ");
    }
    else if(strcmp(TAG, "TIT2") == 0)
    {
        printf("Song title : ");
    }
    else if(strcmp(TAG, "TYER") == 0)
    {
        printf("Year : ");
    }
    else if(strcmp(TAG, "TCON") == 0)
    {
        printf("Content : ");
    }
    else if(strcmp(TAG, "COMM") == 0)
    {
        printf("Comment : ");
    }
}

void view(struct MP3 *mp3)
{
     int i;


    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");

    if(mp3->org_mp3_fptr == NULL)
    {
        printf("Error to open the file\n");
    }

    fseek(mp3->org_mp3_fptr, 10, SEEK_SET);

    for(i = 0; i < 6; i++)
    {
        char TAG[5];
        int frame_size, j;

        fread(TAG, 4, 1, mp3->org_mp3_fptr);

        printf("%s\n", TAG);

        tag_to_name(TAG);

        fread(&frame_size, 4, 1, mp3->org_mp3_fptr);

        toggle_endianess(mp3, &frame_size);

        fseek(mp3->org_mp3_fptr, 3, SEEK_CUR);

        for(j = 0; j < frame_size - 1; j++)
        {
            print_tag_data(mp3->org_mp3_fptr);
        }

        printf("\n");
        printf("\n");
    }
}

void print_tag_data(FILE *org_mp3_fptr)
{
    char ch;

    ch = getc(org_mp3_fptr);

    printf("%c", ch);
}
