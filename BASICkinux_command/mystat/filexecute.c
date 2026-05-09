#include <stdio.h>
#include <sys/stat.h>

int main (int argc ,char *Argv[])
{
struct stat st;

if (stat(Argv[0],&st)<0){

perror("stat");

return -1;//checking if the file exists and if it doesn't exist, it will print an error message and return 1 to indicate that the program failed.

}

//checkin the path file exist or not

if(stat(Argv[2],&st)<0){
    perror("stat");
    return -1;
}

if (stat(Argv[2],&st))
{

printf("user ID %ld\n",(long)st.st_uid);

printf("flie's inode number %ld\n",(long)st.st_ino);

printf("the link num%ld\n",(long)st.st_nlink);

return 1;
}
return 0;
}

