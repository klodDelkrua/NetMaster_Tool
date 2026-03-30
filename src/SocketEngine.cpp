//
// Created by lcdelcroix on 30/03/2026.
//

#include "SocketEngine.h"
#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h> // Pour close()
#include <sys/time.h> //Pour le timeout du scan

SocketEngine::SocketEngine() {
    //Creation du socket UDP
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
}

SocketEngine::~SocketEngine() {
    close(sockfd); // Sous Linux, on ferme comme un fichier
}

bool SocketEngine::initServer(const int port) {
    // 1. On ferme l'ancien socket s'il existe pour repartir à neuf
    if (sockfd > 0) close(sockfd);

    // 2. Création d'un nouveau socket UDP
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) return false;

    // 3. OPTION SENIOR : Autoriser la réutilisation du port (évite "Impossible de lier")
    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(port);

    // 4. Liaison (Bind)
    if (bind(sockfd, reinterpret_cast<const struct sockaddr *>(&servaddr), sizeof(servaddr)) < 0) {
        perror("[ERREUR] bind");
        return false;
    }
    return true;
}

void SocketEngine::sendMessage(const std::string &targetIP,const int port, const std::string &message) const {
    // Création d'un socket local temporaire pour l'envoi
    const int sendSock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sendSock < 0) return;

    struct sockaddr_in dest;
    memset(&dest, 0, sizeof(dest));
    dest.sin_family = AF_INET;
    dest.sin_port = htons(port);
    inet_pton(AF_INET, targetIP.c_str(), &dest.sin_addr);

    // Envoi
    ssize_t sent = sendto(sendSock, message.c_str(), message.length(), 0,
                         (const struct sockaddr *)&dest, sizeof(dest));

    if (sent < 0) {
        perror("[CLIENT] Erreur d'envoi");
    } else {
        std::cout << "[CLIENT] Message envoyé (" << sent << " octets)" << std::endl;
    }

    close(sendSock); // On ferme ce socket temporaire après l'envoi
}

void SocketEngine::receiveMessage() const {
    char buffer[1024];
    struct sockaddr_in sender;
    socklen_t len = sizeof(sender);

    // Crucial : On vide la structure avant de l'utiliser
    memset(&sender, 0, sizeof(sender));
    memset(buffer, 0, 1024);

    std::cout << "[SERVEUR] En attente de données..." << std::endl;

    // On capture le nombre d'octets reçus
    int n = recvfrom(sockfd, buffer, 1024, 0, (struct sockaddr *)&sender, &len);

    if (n < 0) {
        perror("Erreur lors de la réception"); // Affiche l'erreur système précise
        return;
    }

    if (n == 0) {
        std::cout << "[SERVEUR] Reçu un paquet vide." << std::endl;
        return;
    }

    buffer[n] = '\0'; // On s'assure que c'est une chaîne de caractères propre

    char senderIP[INET_ADDRSTRLEN];
    if (inet_ntop(AF_INET, &sender.sin_addr, senderIP, INET_ADDRSTRLEN) == NULL) {
        std::cout << "[SERVEUR] Impossible de lire l'IP de l'expéditeur." << std::endl;
    } else {
        std::cout << "[SERVEUR] Message reçu de " << senderIP << " : " << buffer << std::endl;
    }
}

bool SocketEngine::scanPort(const std::string &targetIp, const  int port) {
    //On cree un socket TCP pour le scan (SOCK_STREAM)
    const int scanSock = socket(AF_INET, SOCK_STREAM, 0);
    if (scanSock < 0) return false;

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, targetIp.c_str(), &addr.sin_addr);

    //Timeout (temps d'attente de 1 seconde pour ne pas attendre  indefiniment
    struct timeval tv;
    tv.tv_sec = 1;
    tv.tv_usec = 0;
    setsockopt(scanSock, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<char *>(&tv), sizeof(tv));

    //Tentative de connexion
    const int result = connect(scanSock, reinterpret_cast<const struct sockaddr *>(&addr), sizeof(addr));
    return result == 0;
}
