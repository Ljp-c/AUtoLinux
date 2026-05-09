/*the fd access model is must
1read only
2write only
3read and write

and there are some flag to control the file access
O_CREAT: if the file does not exist, create it.
O_EXCL: if O_CREAT is specified and the file already exists, fail with an error.
O_TRUNC: if the file already exists and is a regular file, truncate it to zero length.
O_APPEND: if set, the file offset will be set to the end of the file
before each write operation. This ensures that data is always appended to the end of the file, 
rather than overwriting existing data.

*/

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
int main(int argc,char *argv[])
{
    int fd =open(argv[1],O_RDONLY|O_CREAT,0644);
    if(fd<0){
        perror("open");
        return -1;
    }else{
        printf("file opened %d successfully\n",fd);
    
        close(fd);
    }
return 0;
}