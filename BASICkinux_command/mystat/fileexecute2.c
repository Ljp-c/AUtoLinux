#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
/*
turning st.mode into a human readable format
and the structure of st.mode is as follows:
st.mode is a bit field that contains the file type and permissions.
the file type is determined by the following macros:
S_ISREG(m)  - regular file
S_ISDIR(m)  - directory
S_ISCHR(m)  - character device
S_ISBLK(m)  - block device
S_ISFIFO(m) - FIFO (named pipe)
S_ISLNK(m)  - symbolic link
S_ISSOCK(m) - socket    

the permissions are determined by the following macros:
S_IRUSR(m)  - owner has read permission
S_IWUSR(m)  - owner has write permission
S_IXUSR(m)  - owner has execute permission
S_IRGRP(m)  - group has read permission
S_IWGRP(m)  - group has write permission
S_IXGRP(m)  - group has execute permission
S_IROTH(m)  - others have read permission
S_IWOTH(m)  - others have write permission
S_IXOTH(m)  - others have execute permission    
*/ 
static char pram[11];

char *mode_to_string(mode_t mode)
{
if (S_ISBLK(mode)) pram[0]='b';
else if (S_ISREG(mode)) pram[0]='-';
else if (S_ISDIR(mode)) pram[0]='d';
else if (S_ISCHR(mode)) pram[0]='c';
else if (S_ISFIFO(mode)) pram[0]='p';
else if (S_ISLNK(mode)) pram[0]='l';
else if (S_ISSOCK(mode)) pram[0]='s';
else pram[0]='?';

pram[1]=(mode&S_IRUSR)?'r':'-';
pram[2]=(mode&S_IWUSR)?'w':'-';
pram[3]=(mode&S_IXUSR)?'x':'-';

pram[4]=(mode&S_IRGRP)?'r':'-';
pram[5]=(mode&S_IWGRP)?'w':'-';
pram[6]=(mode&S_IXGRP)?'x':'-';

pram[7]=(mode&S_IROTH)?'r':'-';
pram[8]=(mode&S_IWOTH)?'w':'-';
pram[9]=(mode&S_IXOTH)?'x':'-';
pram[10]='\0';

return pram;
}

//UID: the user ID of the file owner.
#include <pwd.h>
void print_user_info(struct stat st) {
struct passwd *pw=getpwuid(st.st_uid);
if (pw != NULL) {
    printf("User Name: %s\n", pw->pw_name);
} else {
    printf("User ID: %ld\n", (long)st.st_uid);
}
}   

#include <grp.h>
void print_group_info(struct stat st)
{
    struct group *gr=getgrgid(st.st_gid);
    if (gr!= NULL) {
        printf("Group Name:%s\n",gr->gr_name); 
    } else {
        printf("Group ID: %ld\n", (long)st.st_gid);
    }
}

#include <time.h>
void print_time_info(struct stat st)
{
    char time_str[64];
    struct tm *tm_info=localtime(&st.st_mtime);
    strftime(time_str,sizeof(time_str),"%Y-%m-%d %H:%M:%S",tm_info);
    printf("Last Modified Time: %s\n",time_str);
}


int main (int argc ,char *Argv[])
{
struct stat st;
if (stat(Argv[0],&st)<0){

    perror("stat");

return -1;//checking if the file exists and if it doesn't exist, it will print an error message and return 1 to indicate that the program failed.

}

//checkin the path file exist or not

if(stat(Argv[1],&st)<0){
    perror("stat");
    return -1;
}

if (stat(Argv[1],&st) == 0)
{

printf("user ID %ld\n",(long)st.st_uid);

printf("flie's inode number %ld\n",(long)st.st_ino);

printf("the link num%ld\n",(long)st.st_nlink);

printf("the file mode is %s\n",mode_to_string(st.st_mode));

print_user_info(st);

print_group_info(st);

print_time_info(st);

return 0;
}
return 1;
}