#include <stdlib.h>
#include <stdio.h>

FILE* getDataFromStream() {
    FILE* fp = fopen("/tmp/temp", "w+");            // creating file pointer and opening it with rw permissions
    if(fp == NULL) perror("Error creating temporary file");     // error if file creation failed

    unsigned char buff[4096];           // creating 4Kb buffer to store input in while it is being read
    size_t n;                           // number of elements to be read

    while((n = fread(buff, 1, sizeof buff, stdin)) > 0) {   // reading the input in the stdin, storing in buffer
        fwrite(buff, 1, n, fp);                                     // and writing it tp the file which pointer is being stored in fp
    }
    rewind(fp);         // setting pointer to the beginning of the file

    return fp;
}

