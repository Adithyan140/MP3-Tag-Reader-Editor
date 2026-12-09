#include "mp3_header.h"

int validate_cla(int argc, char *argv[], struct MP3 *mp3)
{
    if( argc == 1 )
    {
	printf("------------------------------------------------------------------------------\n");
	printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
	printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
	printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
	printf("To get help pass like : ./a.out --help\n");
	printf("------------------------------------------------------------------------------\n");
	return 0;
    }

    if( (strcmp(argv[1], "--help") == 0) )
    {
	printf("------------------------------->HELP<-----------------------------------------\n");
	printf("1. -v -> to view mp3 file contents\n");
	printf("2. -e -> to edit mp3 file contents\n");
	printf("\t\t2.1. -t -> to edit song title\n");
	printf("\t\t2.2. -a -> to edit artist name\n");
	printf("\t\t2.3. -A -> to edit album name\n");
	printf("\t\t2.4. -y -> to edit year\n");
	printf("\t\t2.5. -m -> to edit content\n");
	printf("\t\t2.6. -c -> to edit comment\n");
	printf("------------------------------------------------------------------------------\n");
	return 0; 
    }

    if(!strcmp(argv[1], "-v"))
    {
	
		char *ptr = strrchr(argv[2], '.');
    	if(strcmp(ptr, ".mp3") == 0)
    	{
        	mp3->mp3_filename = argv[2];
		}
		else
		{
			printf("Mp3 file is not passed\n");
			return 0;
		}
	return VIEW;
    }
    
    if(!strcmp(argv[1], "-e"))
    {
	// Do the necessary validation

		char *ptr = strrchr(argv[4], '.');

    	if(strcmp(ptr, ".mp3") == 0)
    	{
        	mp3->mp3_filename = argv[4];
		}

		mp3->new_name = argv[3];

	if(strcmp(argv[2], "-t") == 0)
    {
        mp3->option = "TIT2";
    }
    else if(strcmp(argv[2], "-a") == 0)
    {
        mp3->option = "TPE1";
    }
    else if(strcmp(argv[2], "-A") == 0)
    {
        mp3->option = "TALB";
    }
    else if(strcmp(argv[2], "-y") == 0)
    {
        mp3->option = "TYER";
    }
    else if(strcmp(argv[2], "-m") == 0)
    {
        mp3->option = "TCON";
    }
    else if(strcmp(argv[2], "-c") == 0)
    {
        mp3->option = "COMM";
    }

	return EDIT;
    }

}


void toggle_endianess(struct MP3 *mp3, int *size)
{
    int i, mask = 0x000000FF, temp , res=0;

    for(i = 0; i < 4; i++)
    {
        temp = (*size >> (i*8)) & mask;
        res = (res << 8) | temp;
    }
    *size = res;
}
