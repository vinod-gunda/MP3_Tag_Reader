#include "header.h"

void help_display()
{
    printf("\n-------------->>>  HELP BAR  <<<--------------\n\n");
    printf("%-15s %-40s\n","Option","Discription");
    printf("%-15s %-40s\n","-v","To view the details");
    printf("%-15s %-40s\n","--help","To display Help");
    printf("%-15s %-40s\n","-e","To edit the file");
    printf("%-15s %-40s\n","-a","To Change ARTIST Name");
    printf("%-15s %-40s\n","-A","To Change ALBUM Name");
    printf("%-15s %-40s\n","-y","To Change YEAR");
    printf("%-15s %-40s\n","-t","To Change TITLE Name");
    printf("%-15s %-40s\n","-c","To Change CONTENT details");
    printf("%-15s %-40s\n","-C","To Change COMPOSER Name");
    printf("\n-------------->>> THANK YOU <<<--------------\n");
}
void error_message()
{
    printf("./a.out : INVALD ARGUMENTS\n");
    printf("👉👉 USAGE: 👈👈\n");
    printf("To view please pass like: ./a.out    -v    <File_Name>\n");
    printf("To edit please pass like: ./a.out    -e    <options>    <Edited_Text>    <File_Name>\n");
    printf("To get help pass like   : ./a.out    --help\n");
    printf("To know about options seek Help\n");
}