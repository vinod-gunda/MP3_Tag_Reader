#include "header.h"

void edit_tag(char* filename,char *value,char* tag)
{
    FILE *fptr=fopen(filename,"rb");
    if(!fptr)
    {
        printf("‼️‼️ Opening file is failed. ‼️‼️\n");
        return;
    }
    FILE *tptr=fopen("temp.mp3","wb");
    if(!tptr)
    {
        printf("‼️‼️ Tempory file opening failed. ‼️‼️\n");
        fclose(fptr);
        return;
    }
    char oldsize[5];
    char tagid[5];
    char newsize[5];
    char header[11];
    fread(header,1,10,fptr);
    fwrite(header,1,10,tptr);
    while(1)
    {
        fread(tagid,1,4,fptr);
        tagid[4]='\0';
        if(tagid[0]==0)
        {
            break;
        }
        fread(oldsize,1,4,fptr);
        swap(oldsize);
        // int size=oldsize[0]<<24|oldsize[1]<<16|oldsize[2]<<8|oldsize[3];
        int size=oldsize[3]<<24|oldsize[2]<<16|oldsize[1]<<8|oldsize[0];
        swap(oldsize);
        char flags[2];
        fread(flags,1,2,fptr);
        char* buf=malloc(size);
        if(!buf)
        break;
        fread(buf,1,size,fptr);
        if(!strcmp(tagid,tag))
        {
            fwrite(tagid,1,4,tptr);
            int num=strlen(value)+1;
            // char newsize[4]={(num>>24)&0xFF,(num>>16)&0xFF,(num>>8)&0xFF,(num)&0xFF};
            char newsize[4]={(num)&0xFF,(num>>8)&0xFF,(num>>16)&0xFF,(num>>24)&0xFF};
            swap(newsize);
            fwrite(newsize,1,4,tptr);
            fwrite(flags,1,2,tptr);
            fputc(0x00,tptr);
            fwrite(value,1,num-1,tptr);
            free(buf);
            break;
        }
        else
        {
            fwrite(tagid,1,4,tptr);
            fwrite(oldsize,1,4,tptr);
            fwrite(flags,1,2,tptr);
            fwrite(buf,1,size,tptr);     
        }
        free(buf); 
    }
    char ch[1] ; 
    while(fread(ch,1,1,fptr))
    fwrite(ch,1,1,tptr);
    fclose(fptr);
    fclose(tptr);
    remove(filename);
    rename("temp.mp3",filename);
}