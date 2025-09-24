#include<stdio.h>
#include<string.h>
#include "header.h"

int main(int argc,char *argv[])
{
    if(argc <2)
    {
        printf("❓❓ Invalid Arguments. ❓❓\n");
        error_message();
        return 1;
    }
    else if(!strcmp(argv[1],"--help"))
    {
        help_display();
        return 1;
    }
    else if(!strcmp(argv[1],"-v"))
    {
        if(argc==3)
        {
            view_tag(argv[2]);
            return 1;
        }
        else if(argc < 3)
        {
            printf("🎵🎵 Please provide MP3 file. 🎵🎵\n");
            error_message();
            return 1;
        }
        else 
        {
            printf("❓❓ Invalid Arguments. ❓❓\n");
            error_message();
            return 1;
        }
    }
    else if(!strcmp(argv[1],"-e"))
    {
        char *options[6]={"-t","-a","-A","-y","-c","-C"};
        char *tags[6]={"TIT2","TPE1","TALB","TYER","TCON","TCOM"};
        char *value=argv[3];
        char *filename=argv[4];
        if(argc!=5)
        {
            printf("❓❓ Invalid Arguments. ❓❓\n");
            error_message();
            return 0;
        }
        else
        {
            int i;
            for( i=0;i<6;i++)
            {
                if(!strcmp(options[i],argv[2]))
                {
                    edit_tag(filename,value,tags[i]);
                    printf("✅✅ Tag Edited Sucessfully. ✅✅\n");
                    break;
                }
            }
            if(i==6)
            {
                printf("‼️‼️ Invalid Option. ‼️‼️\n");
                help_display();
            }
        }
    }
    else
    {
        error_message();
        return 1;
    }
}