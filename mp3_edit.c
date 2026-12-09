#include "mp3_header.h"

void edit(struct MP3 *mp3)
{
    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");

    mp3->dup_mp3_fptr = fopen("duplicate.mp3", "wb");

    if(mp3->org_mp3_fptr == NULL)
    {
        printf("Error to open the file\n");
    }

    char header[10];

    int frame_size , i;

    char flag[3];

    fread(header , 10, 1, mp3->org_mp3_fptr);
    fwrite(header , 10, 1, mp3->dup_mp3_fptr);

    for(i=0 ; i<6 ; i++)
    {

    char TAG[5];

    fread(TAG, 4, 1, mp3->org_mp3_fptr);
    fwrite(TAG, 4, 1, mp3->dup_mp3_fptr);

    TAG[4] = '\0';

    if(strcmp(TAG, mp3->option) != 0)
    {
        
        fread(&frame_size, 4, 1, mp3->org_mp3_fptr);
        fwrite(&frame_size, 4, 1, mp3->dup_mp3_fptr);

       
        toggle_endianess(mp3, &frame_size);
        

        fread(flag, 3, 1, mp3->org_mp3_fptr);
        fwrite(flag, 3, 1, mp3->dup_mp3_fptr);

        char content[frame_size];

        fread(content, frame_size, 1, mp3->org_mp3_fptr);
        fwrite(content, frame_size, 1, mp3->dup_mp3_fptr);
    }
    else
    {
        
        int new_length;

        new_length = strlen(mp3->new_name);

        toggle_endianess(mp3, &new_length);

        fwrite(&new_length , 4 ,1 , mp3->dup_mp3_fptr);

        fread(&frame_size, 4, 1, mp3->org_mp3_fptr);
      

        toggle_endianess(mp3, &frame_size);
        
        fread(flag, 3, 1, mp3->org_mp3_fptr);
     
        fseek(mp3->org_mp3_fptr , frame_size-1 , SEEK_CUR);
        
        
        fwrite(flag, 3, 1, mp3->dup_mp3_fptr);
       

        toggle_endianess(mp3, &new_length);

        fwrite(mp3->new_name ,new_length , 1 , mp3->dup_mp3_fptr );

        break;

    }
}
    char ch;
    while(fread(&ch ,1 , 1 , mp3->org_mp3_fptr)==1)
    {
        fwrite(&ch, 1, 1, mp3->dup_mp3_fptr);
    }
    printf("Edited Successfully\n");
}

