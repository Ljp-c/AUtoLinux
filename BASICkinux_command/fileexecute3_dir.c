#include <dirent.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>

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

void print_detail_file_info(char *file_path)
{
struct stat st;

if(stat(file_path,&st)<0){
    perror("stat");
    return;
}

if (stat(file_path,&st) == 0)
{

printf("user ID %ld\n",(long)st.st_uid);

printf("flie's inode number %ld\n",(long)st.st_ino);

printf("the link num%ld\n",(long)st.st_nlink);

printf("the file mode is %s\n",mode_to_string(st.st_mode));

print_user_info(st);

print_group_info(st);

print_time_info(st);

return ;
}
}


void print_specific_file_info(char *file_path,char specific_info)
{
struct stat st;

if(stat(file_path,&st)<0){
    perror("stat");
    return;
}

if (stat(file_path,&st) == 0)
{
if (specific_info == 'u') {
    printf("user ID %ld\n", (long)st.st_uid);
}
if (specific_info == 'i') {
    printf("file's inode number %ld\n", (long)st.st_ino);
}
if (specific_info == 'l') {
    printf("the link num%ld\n", (long)st.st_nlink);
}
if (specific_info == 'm') {
printf("the file mode is %s\n",mode_to_string(st.st_mode));
}
if (specific_info == 's') {
print_user_info(st);}
if(specific_info == 'g') {
print_group_info(st);}
if (specific_info == 't') {
print_time_info(st);}

return ;
}
}

void print_directory_info(char *dir_info)
{
DIR *dir=opendir(dir_info);

    if (dir==NULL)
    {
        printf("failed to open directory %s\n",dir_info);
        return -1;
    }

    struct dirent *entery;
    while((entery=readdir(dir))!=NULL)
    {
        if (strcmp(entery->d_name,".")==0||strcmp(entery->d_name,"..")==0){
            continue;
        }
        printf("the file name is %s\n",entery->d_name);
    }

    closedir(dir);
    return ;
}

void print_directory_info_detail_file(char *dir_info)
{
DIR *dir=opendir(dir_info);

    if (dir==NULL)
    {
        printf("failed to open directory %s\n",dir_info);
        return -1;
    }

    struct dirent *entery;
    while((entery=readdir(dir))!=NULL)
    {
        if (strcmp(entery->d_name,".")==0||strcmp(entery->d_name,"..")==0){
            continue;
        }
        char full_path[512];
        snprintf(full_path,sizeof(full_path),"%s/%s",dir_info,entery->d_name);
        
        print_detail_file_info(full_path);

        printf("the file name is %s\n",entery->d_name);
        printf("\n");
    }

    closedir(dir);
    return ;
}

void print_directory_info_specific_file(char *dir_info,char specific_info)
{
DIR *dir=opendir(dir_info);

    if (dir==NULL)
    {
        printf("failed to open directory %s\n",dir_info);
        return -1;
    }

    struct dirent *entery;
    while((entery=readdir(dir))!=NULL)
    {
        if (strcmp(entery->d_name,".")==0||strcmp(entery->d_name,"..")==0){
            continue;
        }
        char full_path[512];
        snprintf(full_path,sizeof(full_path),"%s/%s",dir_info,entery->d_name);
        
        print_specific_file_info(full_path, specific_info);

        printf("the file name is %s\n",entery->d_name);
        printf("\n");
    }

    closedir(dir);
    return ;
}






int main(int Argc,char *Argv[])
{
struct stat st;
if (stat(Argv[0],&st)<0){

    perror("stat");

return -1;//checking if the file exists and if it doesn't exist, it will print an error message and return 1 to indicate that the program failed.
}

if( Argc==3)
{
    if(strcmp(Argv[1],"ffo")==0)
    {
    print_detail_file_info(Argv[Argc-1]);
    }
    else if(strcmp(Argv[1],"dfo")==0)
    {print_directory_info(Argv[Argc-1]);    
    }
    else{
        printf("invalid command\n");
        return -1;
    }
}

else if(Argc==4 && strcmp(Argv[2],"-s")==0)
{

    if(strcmp(Argv[1],"ffo")==0)
    {
    print_specific_file_info(Argv[Argc-1], Argv[2]);
    }
    else if(strcmp(Argv[1],"dfo")==0)
    {print_directory_info_specific_file(Argv[Argc-1], Argv[2]);    
    }
    else{
        printf("invalid command\n");
        return -1;
    }

}

else{
    printf("invalid command\n");
    return -1;
}
}

/*
function design:
three commmands 
1.whole file information 
2 whole directory information
3. file information of a specific file
4.detail information for whole file

the command sets 
1. ffo <file_path>
2. dfo <dir_path>
3. ffo -s specific <file_path>
4. dfo -s specific <dir_path>
*/