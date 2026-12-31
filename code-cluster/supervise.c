#include <stdio.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#define backlog 128 // big = good, basically maximum queue for requests before declining requests

int main(void) {
    int reciever = socket(AF_UNIX, SOCK_STREAM, 0); // makes socket with fd of 0
    if (reciever < 0) { // js checks if it did it correctly
        perror("socket");
        return 1;
    }

    struct sockaddr_un addr = { // Hell.
        .sun_family = AF_UNIX,
        .sun_path = "/tmp/centauri.sock",
    };

    unlink("/tmp/centauri.sock"); // gets rid of any multi use errors incase you dont delete the sock or it already exists
    if (bind(reciever, (struct sockaddr *)&addr, sizeof(addr)) < 0) { // WHAT THE FUCK
        perror("bind"); // i used ai for this part btw i was crashing out for 2 hours straight not doing allat
        close(reciever); // i mean can u really blame me doe look at dat shi
        return 1;
    }
    listen(reciever, backlog);
    int running = 1;
    while (running = 1) {
        int client_fd = accept(reciever, NULL, NULL);
        char buffer[1024];
        read(client_fd, buffer, sizeof(buffer) -1);
        printf("[c0-supervise] got %s\n", buffer);
        // when we get cli done its going to recieve, and split it into 2 words and start it
        // its gonna be simple
        //
        // REQUEST | NAME -> service name
        // ^^
        // start/stop/type
        // the cli sends start <service>, gets this info from the .service files that get parsed by the CLI
        // however automatic starting is yet to be added that will come later on
        close(client_fd); // thank you clion autocomplete for doing this for me ig :broken-heart:
    }

    close(reciever);
    return 0;
}

// blood was used for this code btw