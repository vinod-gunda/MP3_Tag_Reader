#include "header.h"
void swap(char *str)
{
    int end=3;
    for(int start=0;start<end;start++,end--)
    {
        char temp=str[start];
        str[start]=str[end];
        str[end]=temp;
    }
}
void view_tag(const char* filename)
{
    FILE *fptr=fopen(filename,"rb");
    if(!fptr)
    {
        printf("🚫🚫 File not opened. 🚫🚫\n");
        return ;
    }
    // Headder data accessing //
    unsigned char id[3];
    // reading first 4 bytes to check the type is ID3 or not.
    fread(id,1,3,fptr);
    if(strcmp(id,"ID3"))
    {
        printf("❗ Provided file is not MP3 ❗\n");
        printf("🔁🔁⏯️  Please provide MP3 file ⏯️ 🔁🔁\n");
        return;
    }
    printf("\n=============== 🎧🎧 MP3 TAG DETAILS 🎧🎧 ===============\n\n");
    unsigned char size[4];
    fseek(fptr,3,SEEK_CUR);
    fread(size,1,4,fptr);
    int s1;
    swap(size);
    // s1=(size[0]&0x7F)<<21|(size[1]&0X7F)<<14|(size[2]&0X7F)<<7|(size[3]&0x7F);
    s1=(size[3]&0x7F)<<21|(size[2]&0X7F)<<14|(size[1]&0X7F)<<7|(size[1]&0x7F);
    // fseek(fptr,10,SEEK_SET);
    // printf("%d\n",s1);
    long end_tag=s1+10;
    while(ftell(fptr)<end_tag)
    {
        unsigned char tag[5];
        fread(tag,1,4,fptr);
        tag[4]='\0';
        if(tag[0]==0)
        break;
        unsigned char tag_size1[4];
        fread(tag_size1,1,4,fptr);
        swap(tag_size1);
        // int tag_size=tag_size1[0]<<24| tag_size1[1]<<16|tag_size1[2]<<8|tag_size1[3];
        int tag_size=tag_size1[3]<<24| tag_size1[2]<<16|tag_size1[1]<<8|tag_size1[0];
        fseek(fptr,3,SEEK_CUR);
        char *buf=malloc(tag_size-1);
        fread(buf,1,tag_size-1,fptr);
        buf[tag_size]='\0';
        if(!strcmp(tag,"TIT2"))
        {
            printf("🎵 🎵 Title: %s\n",buf);
        }
        else if(!strcmp(tag,"TYER"))
        {
            printf("🗓️ 🗓️ Year: %s\n",buf);
        }
        else if(!strcmp(tag,"TALB"))
        {
            printf("🎼 🎼 Album: %s\n",buf);
        }
        else if(!strcmp(tag,"TPE1"))
        {
            printf("🎙️ 🎙️ Artist: %s\n",buf);
        }
        else if(!strcmp(tag,"TCOM"))
        {
            printf("🎸 🎸 Composer: %s\n",buf);
        }
        else if(!strcmp(tag,"TCON"))
        {
            printf("🎥 🎥 Content: %s\n",buf);
        }
        
        free(buf);
    }
    printf("\n=========================================================\n\n");
}
