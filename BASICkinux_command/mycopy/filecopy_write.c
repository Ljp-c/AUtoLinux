#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

void file_open_rd(char *file_name, int *fID) {
    *fID = open(file_name, O_RDONLY);
    if (*fID < 0) {
        perror("open read");
    } else {
        printf("Source file opened %d successfully\n", *fID);
    }
}

void file_open_wr(char *file_name,int *fID){
    *fID =open(file_name,O_RDWR|O_CREAT|O_APPEND,0644);
    if(*fID<0){
        perror("open write");
   
    }else{
        printf("file opened %d successfully\n",*fID);
    
    }

}



int main(int argc,char *argv[])
{
    int fdread, fdwrite;
    ssize_t readFlag, writeFlag;
    char readBuf[1024];

    file_open_rd(argv[1], &fdread);
    file_open_wr(argv[2], &fdwrite);

    readFlag = read(fdread,readBuf,sizeof(readBuf));

    if(readFlag <0){
        perror("read");
        return -1;
    }else if(readFlag==0){
        printf("the file has been read completely\n");
        printf("read %ld bytes from the file\n",readFlag);
        printf("the content is %s\n",readBuf);
    }
    close(fdread);
    
    writeFlag = write(fdwrite, readBuf, readFlag);
    if(writeFlag < 0){
        perror("write");
        return -1;
    }else{
        printf("write %ld bytes to the file\n",writeFlag);
    }
    close(fdwrite);
    

    return 0;

}