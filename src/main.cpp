#include <iostream>
#include "IPTool.h"
#include <string>
#include "SocketEngine.h"
#include <csignal>

void showMenu() {
    std::cout << "\n--- NETMASTER TOOL (FEDORA EDITION) ---" << std::endl;
    std::cout << "1. Calculer les details d'un sous-reseau (VLSM/CIDR)" << std::endl;
    std::cout << "2. Mode SERVEUR (Attendre un message UDP)" << std::endl;
    std::cout << "3. Mode CLIENT (Envoyer un message UDP)" << std::endl;
    std::cout << "4. Scanner les port" << std::endl;
    std::cout << "0. Quitter " << std::endl;
    std::cout << "> ";
}

int main() {
    signal(SIGPIPE, SIG_IGN);
    int choice = -1;
    SocketEngine engine;

    while (choice != 0) {
        showMenu();
        std::cin >> choice;

        if (choice == 1) {
            std::string ip;
            int prefix;
            std::cout << "Entrez l'IP (ex: 172.16.17.30) : ";
            std::cin >> ip;
            std::cout << "Entrez le prefixe (ex: 20) : ";
            std::cin >> prefix;

            IPInfo info = IPTool::calculateSubnet(ip, prefix);
            std::cout << "\n[RESULTATS BINAIRES]" << std::endl;
            info.afficherInfo();
        } else if (choice == 2) {
            int port;
            std::cout << "Port d'ecoute (ex: 8080) : ";
            std::cin >> port;
            std::cin.ignore(1000, '\n');
            if (engine.initServer(port)) {
                std::cout << "[OK] Serveur en ligne sur le port " << port << std::endl;
                engine.receiveMessage();
            } else {
                std::cout << "[ERREUR] Impossible de lier le port. " << std::endl;
            }
        } else if (choice == 3) {
            std::string targetIP, msg;
            int port;
            std::cout << "IP du destinaire : ";
            std::cin >> targetIP;
            std::cout << "Port : " ;
            std::cin >> port;
            std::cout << "Message : ";
            std::cin.ignore();
            getline(std::cin, msg);

            engine.sendMessage(targetIP, port, msg);
        } else if (choice == 4) {
            std::string targetIP;
            int startPort, endPort;
            std::cout << "IP a scanner : ";
            std::cin >> targetIP;
            std::cout << "Port debut : ";
            std::cin >> startPort;
            std::cout << "Port fin : ";
            std::cin >> endPort;

            std::cout << "Scan en cours sur " << targetIP << " : " << startPort << " : " << endPort << std::endl;
            for (int p = startPort; p <= endPort; p++) {
                if (engine.scanPort(targetIP, p)) {
                    std::cout << "[!] Port " << p << " est OUVERT " << std::endl;
                }
            }
            std::cout << "Scan termine." << std::endl;
        }
    }

    // const IPInfo info = IPTool::calculateSubnet("172.16.17.30", 20);
    // info.afficherInfo();

    return 0;
}
