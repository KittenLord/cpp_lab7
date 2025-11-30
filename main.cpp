#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#include <iostream>

#define PACKET_1 1
#define PACKET_2 2

typedef struct {
    int sm_serverr2;
    int sm_cmonitors;
    int bitspixel;
} PacketClient1;

typedef struct {
    int sm_cxscreen;
    int sm_cxicon;
    int logpixelsx;
} PacketClient2;

typedef struct {
    uint8_t type;

    union {
        PacketClient1 client1;
        PacketClient2 client2;
    };
} Packet;

int runClient1() {
    srand(time(NULL));

    Packet packet = {0};
    packet.type = PACKET_1;
    packet.client1.sm_serverr2 = rand();
    packet.client1.sm_cmonitors = rand();
    packet.client1.bitspixel = rand();

    std::cout << "SM_SERVERR2 = " << packet.client1.sm_serverr2 << std::endl;
    std::cout << "SM_CMONITORS = " << packet.client1.sm_cmonitors << std::endl;
    std::cout << "BITSPIXEL = " << packet.client1.bitspixel << std::endl;

    int fd = open("lab7-pipe", O_WRONLY);
    write(fd, &packet, sizeof(Packet));
    close(fd);

    return 0;
}

int runClient2() {
    srand(time(NULL));

    Packet packet = {0};
    packet.type = PACKET_2;
    packet.client2.sm_cxscreen = rand();
    packet.client2.sm_cxicon = rand();
    packet.client2.logpixelsx = rand();

    std::cout << "SM_CXSCREEN = " << packet.client2.sm_cxscreen << std::endl;
    std::cout << "SM_CXICON = " << packet.client2.sm_cxicon << std::endl;
    std::cout << "LOGPIXELSX = " << packet.client2.logpixelsx << std::endl;

    int fd = open("lab7-pipe", O_WRONLY);
    write(fd, &packet, sizeof(Packet));
    close(fd);

    return 0;
}

int runClient() {
    std::cout << "Client 1 or 2" << std::endl;
    int clientNum = 0;
    std::cin >> clientNum;

    if(false) {}
    else if(clientNum == 1) {
        return runClient1();
    }
    else if(clientNum == 2) {
        return runClient2();
    }
    else {
        std::cout << "Bad input" << std::endl;
        return 1;
    }
}

int runServer() {
    int result = mkfifo("lab7-pipe", 0666);

    int fd = open("lab7-pipe", O_RDWR);
    while(true) {

        Packet packet;
        read(fd, &packet, sizeof(Packet));

        if(false) {}
        else if(packet.type == PACKET_1) {
            std::cout << "- Received message from client 1" << std::endl;
            std::cout << "SM_SERVERR2 = " << packet.client1.sm_serverr2 << std::endl;
            std::cout << "SM_CMONITORS = " << packet.client1.sm_cmonitors << std::endl;
            std::cout << "BITSPIXEL = " << packet.client1.bitspixel << std::endl;
        }
        else if(packet.type == PACKET_2) {
            std::cout << "- Received message from client 2" << std::endl;
            std::cout << "SM_CXSCREEN = " << packet.client2.sm_cxscreen << std::endl;
            std::cout << "SM_CXICON = " << packet.client2.sm_cxicon << std::endl;
            std::cout << "LOGPIXELSX = " << packet.client2.logpixelsx << std::endl;
        }
        else {
            std::cout << "Unknown client" << std::endl;
        }

        // close(fd);
    }

    printf("%d\n", fd);

    return 0;
}

int main(void) {
    std::cout << "Input 's' or 'c'" << std::endl;

    std::string input;
    std::getline(std::cin, input);

    if(false) {}
    else if(input == "s") {
        return runServer();
    }
    else if(input == "c") {
        return runClient();
    }
    else {
        std::cout << "Bad input" << std::endl;
        return 1;
    }
}
