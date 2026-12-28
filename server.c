#include <stdio.h> // Standard input and output library

// Check whether compiling for Windows
#ifdef _WIN32

    // Windows network header files(get access to use network libraries)
    #include <winsock2.h>
    #include <ws2tcpip.h>

#else

    // Linux network header files
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <unistd.h>

#endif

// Main function - program starts here
int main() {

    // Display server starting message
    printf("Starting My Web Server...\n");

    return 0;
}