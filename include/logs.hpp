#ifndef LOGS_HPP
#define LOGS_HPP

#include <stdio.h>
#include <cstdio>

int log() {
    FILE* usd_file_write = fopen("/usd/example.txt", "w");
    fputs("Example text", usd_file_write);
    fclose(usd_file_write);

    FILE* usd_file_read = fopen("/usd/example.txt", "r");
    char buf[50]; // This just needs to be larger than the contents of the file
    fread(buf, 1, 50, usd_file_read); // passing 1 because a `char` is 1 byte, and 50 b/c it's the length of buf
    printf("%s\n", buf); // print the string read from the file
    // Should print "Example text" to the terminal
    fclose(usd_file_read); // always close files when you're done with them
}

#endif