#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>



void file_open_rd(char *file_name, int *fID) {
    *fID = open(file_name, O_RDONLY);
    if (*fID < 0) {
        perror("open read");
    } else {
        printf("Source file opened %d successfully\n", *fID);
    }
}

void file_open_wr(char *file_name,int *fID,struct stat filest){
    *fID =open(file_name,O_RDWR|O_CREAT|O_TRUNC,filest.st_mode & 0777);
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
    char readBuf[4];
    struct stat st;   

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source_file> <destination_file>\n", argv[0]);
        return -1;
    }

    file_open_rd(argv[1], &fdread);    
    if (fdread < 0) {
        return -1; // Exit if source file failed to open
    }
    
    fstat(fdread,&st);

    file_open_wr(argv[2], &fdwrite, st);
    if (fdwrite < 0) {
        close(fdread); // Clean up already opened file
        return -1; // Exit if destination file failed to open
    }

    off_t total=st.st_size;
    off_t copied=0;

    while((readFlag = read(fdread,readBuf,sizeof(readBuf))) > 0)
    {   
        copied+=readFlag;

        writeFlag = write(fdwrite, readBuf, readFlag);
        if(writeFlag != readFlag){
            perror("write");
            break; // Exit loop on write error
        }
    
        printf("\rCopied progress: %.2f%%", (double)copied/total*100);
        fflush(stdout);
    }

    // Check for read errors that might have terminated the loop
    if (readFlag < 0) {
        perror("read");
    }
    
    printf("\nCopy completed.\n");
    
    close(fdwrite);
    close(fdread);

    return 0;
}