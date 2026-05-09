#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <fnmatch.h>

static int tree_stage=0;

// void print_directory_info_detail_file(char *dir_info)
// {
// DIR *dir=opendir(dir_info);

//     if (dir==NULL)
//     {
//         printf("failed to open directory %s\n",dir_info);
//         return;
//     }

//     struct dirent *entery;
//     while((entery=readdir(dir))!=NULL)
//     {
//         if (strcmp(entery->d_name,".")==0||strcmp(entery->d_name,"..")==0){
//             continue;
//         }

//         for(int i=0;i<tree_stage;i++)
//         {printf("    ");}
        
//         struct stat temperate;
//         char full_path[512];
//         snprintf(full_path,sizeof(full_path),"%s/%s",dir_info,entery->d_name);
//         stat(full_path,&temperate);

//         if (S_ISDIR(temperate.st_mode))
//         { tree_stage++;
//         printf("|\n");
//         printf("----%s\n",entery->d_name);
//         print_directory_info_detail_file(full_path);
//         }

//         else{
//         printf("|\n");
//         printf("----%s\n",entery->d_name);
//         }
//     }

//     closedir(dir);
//     return ;
// }

void print_directory_info_specify_file(char *dir_info,char *type)
{
    DIR *dir=opendir(dir_info);
    
    if (dir==NULL)
    {
        printf("failed to open directory %s\n",dir_info);
        return;
    }

    struct dirent *entery;
    while((entery=readdir(dir))!=NULL)
    {
        if (strcmp(entery->d_name,".")==0||strcmp(entery->d_name,"..")==0){
            continue;
        }
        
        struct stat temperate;
        char full_path[512];
        snprintf(full_path,sizeof(full_path),"%s/%s",dir_info,entery->d_name);
        stat(full_path,&temperate);

        if (S_ISDIR(temperate.st_mode))
        {
        printf("|\n");
        printf("----%s\n",entery->d_name);
        print_directory_info_specify_file(full_path,type);}

        else if(fnmatch(type,entery->d_name,0)==0){
        printf("|\n");
        printf("----%s\n",entery->d_name);}
    
    }

    closedir(dir);
    return ;
}


int main(int argc,char *argv[])
{
    print_directory_info_specify_file(argv[2],argv[3]);
    return;
}

/*
there is two commands 
1 myfind <directory>  <filename>
*/  
