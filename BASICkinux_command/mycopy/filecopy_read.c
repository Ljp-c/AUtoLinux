#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

void file_open(char *file_name,int *fID){
    *fID =open(file_name,O_RDONLY,0644);
    if(*fID<0){
        perror("open");
        return ;
    }else{
        printf("file opened %d successfully\n",*fID);
    }
    return ;
}



int main(int argc,char *argv[])
{
    int fd;
    ssize_t readFlag;
    char readBuf[1024] = {0};
    file_open(argv[1], &fd);

    if (fd < 0) {
        return -1;
    }

    readFlag = read(fd,readBuf,sizeof(readBuf) - 1);
    if(readFlag < 0){
        perror("read");
        close(fd);
        return -1;
    }else if(readFlag == 0){
        printf("the file has been read completely\n");
    }else{
        printf("read %ld bytes from the file\n", readFlag);
        printf("the content is %s\n",readBuf);
    }
    
    close(fd);
    return 0;

}