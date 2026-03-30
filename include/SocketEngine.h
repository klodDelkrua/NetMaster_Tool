//
// Created by lcdelcroix on 30/03/2026.
//

#ifndef NETMASTER_TOOL_SOCKETENGINE_H
#define NETMASTER_TOOL_SOCKETENGINE_H

#include <string>
#include <netinet/in.h> //Structures standards Linux


class SocketEngine {
private:
    int sockfd;
    struct sockaddr_in servaddr, cliaddr;
public:
    SocketEngine();
    ~SocketEngine();

    //Preparer le serveur pour ecouter sur un port
    bool initServer(int port);

    //Envoie un message a une IP/Port precis
    void sendMessage(const std::string &targetIP, int port, const std::string &message) const;

    //Attend un message
    void receiveMessage() const;

    //Methode pour scanner un port TCP
    bool scanPort(const std::string& targetIp, int port);
};


#endif //NETMASTER_TOOL_SOCKETENGINE_H