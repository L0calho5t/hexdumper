#include "readfrompipe.c"

#include <ctype.h>
#include <string.h>

#define COLOR_BOLD "\e[1m"
#define COLOR_OFF  "\e[m"

int main(int argc, char* argv[]) {
    FILE* file;                                    // pointer to FILE so we can use its functions
    unsigned char c;
    int i = 0, from = 0, to;
    file = fopen(argv[1], "r");    // opening file that is passed as a cmd argument

    if(file == NULL) {                             // checking if file exists
        file = getDataFromStream();
    }

    if(argv[2] != NULL) { 
        if(argv[2] != NULL && argv[2][0] == '0' && argv[2][1] == 'x') {     // checking for presence of 0x before the offset to set the base
            char *result = argv[2]+2;
            from = strtol(result, NULL, 16);            // set base of the number to 16 if number entered in hex
        } else {
            from = atoi(argv[2]);                                   // convert to int if no 0x when declaring offset
        }
        printf("Starting reading with offset of: 0x%X bytes\n",from); 
    } 

    fseek(file, 0, SEEK_END);  // setting pointer in a file to the end position
    to = ftell(file);                      // saving pointer position to a variable to get size of the file
    fseek(file, 0, SEEK_SET);  // returning pointer position to the beginning

    char line[16];

    if(from > to) {
        printf("Offset is bigger than file length!\r");
        return 1;
    }
    
    fseek(file, from, 0);
    for(i = 1; i <= (to-from); i++) {
        c = fgetc(file);                   // reading the file byte by byte and saving each byte
        line[(i - 1) % 16] = c;
        if(!isprint(line[(i - 1) % 16])) {   // checking if char is printable or not. if not print "."
            line[(i - 1) % 16] = '.';
        }
        if((i - 1) % 16 == 0) printf("%08lX: ", (ftell(file) - 1));    // printing byte offset from start of the file in hex
        printf("%02X", c);                  // printing byte code itself
        if(i != 0 && i% 16 == 0) {                  // print ASCII representation of the byte code and print newline every 16 bytes 
            printf("\t%s", line);
            printf("\n");
            memset(line, 0, sizeof(line));  //reset the array after being printed
        }
        else if(i !=0 && i % 2 == 0) printf("%s", " "); //separator " " every 2 bytes
    }

    //EOF ASCII representation printing and space handling
    if ((to-from) % 16 != 0) {
        int temp = 16 - ((to-from) % 16), x = 0;       // storing how many characters are left until next 16
        if((to-from) % 2 != 0) { printf("%2c ", ' '); temp -= 1; } // if 2 byte mark for the last byte printed is not satisfied - print 3 spaces manually and decrease "temp"
        for (x = 0; x < temp; x++) {   
            if(x != 0 && x % 2 == 0) printf(" ");   // printing " " separator between " ". yes, i'm serious.
            printf("%2c", ' ');                     // printing invisible characters to create adequate spacing for ASCII
        }
        printf("\t%s\n", line);
        
    }

    fclose(file);                          // closing the file
    remove("/tmp/temp");
    return 0;
}