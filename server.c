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


    // make the server socket variable for win and linux
#ifdef _WIN32
    SOCKET server_socket;
#else
    int server_socket;
#endif

// Initialize Winsock on Windows
#ifdef _WIN32
    WSADATA wsaData;//make winsock valriable for store winsock initialization

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) //check whether initialization succcess or not  
    {
        printf("Winsock initialization failed.\n");
        return 1;//Program එක අසාර්ථකව අවසන් වූ බව Operating System එකට දැනුම් දෙමින් main() function එක අවසන් කරනවා.
    }
#endif

server_socket = socket(AF_INET, SOCK_STREAM, 0); //create aIPv4 TCP socket

// Check whether socket creation failed
#ifdef _WIN32
    if (server_socket == INVALID_SOCKET) {
        printf("Socket creation failed.\n");
        WSACleanup();
        return 1;
    }
#else
    if (server_socket == -1) {
        printf("Socket creation failed.\n");
        return 1;
    }
#endif

printf("Socket created successfully.\n");



    // Server එකේ address information ගබඩා කිරීමට variable එකක් නිර්මාණය කරනවා.(ready ip addr and port nb)
    struct sockaddr_in server_address = {0};

    server_address.sin_family = AF_INET;//IPv4
    server_address.sin_port = htons(8080);//to port nummber
    server_address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);//to ip address


    // Bind the socket to the IP address and port
    int bind_result = bind(
        server_socket,//to which socket need to bind ip and port nb
        (struct sockaddr *)&server_address,
        sizeof(server_address)
    );



    // Check whether binding failed
    if (bind_result != 0) {
        printf("Binding failed.\n");

        #ifdef _WIN32
            closesocket(server_socket);
            WSACleanup();
        #else
            close(server_socket);
        #endif

        return 1;
    }

    printf("Socket bound successfully.\n");



    // Prepare the socket to listen for client connections
    int listen_result = listen(server_socket, 5);



    // Check whether listening failed
    if (listen_result != 0) {
        printf("Listening failed.\n");

        #ifdef _WIN32
            closesocket(server_socket);
            WSACleanup();
        #else
            close(server_socket);
        #endif

        return 1;
    }

    printf("Server is listening on port 8080.\n");



    // Declare the client socket variable
    #ifdef _WIN32
        SOCKET client_socket;
    #else
        int client_socket;
    #endif


    // Wait for and accept a client connection
    printf("Waiting for a client connection...\n");

    client_socket = accept(server_socket, NULL, NULL);
/*server-socket = listen socket that take connection
  first null = no need take client information
  second null = no need get client address structure*/




    // Check whether accepting the connection failed
    #ifdef _WIN32
        if (client_socket == INVALID_SOCKET) {
            printf("Accepting connection failed.\n");
            closesocket(server_socket);
            WSACleanup();
            return 1;
        }
    #else
        if (client_socket == -1) {
            printf("Accepting connection failed.\n");
            close(server_socket);
            return 1;
        }
    #endif

    printf("Client connected successfully.\n");



    // Close the client socket
    #ifdef _WIN32
        closesocket(client_socket);
    #else
        close(client_socket);
    #endif



// Close the server socket and release resources
#ifdef _WIN32
    closesocket(server_socket);
    WSACleanup();//release resources allocated by winsock 
#else
    close(server_socket);
#endif


    return 0;
}


   