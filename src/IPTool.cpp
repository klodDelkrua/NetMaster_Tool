//
// Created by lcdelcroix on 30/03/2026.
//

#include "IPTool.h"
#include <cmath>
#include <iostream>

IPInfo IPTool::calculateSubnet(const std::string& ipStr,const  int prefix) {
    IPInfo info;

    uint32_t ip;
    inet_pton(AF_INET, ipStr.c_str(), &ip); // Convertit "172.16..." en binaire

    const uint32_t mask = prefixToMask(prefix);

    //LOGIQUE SENIOR
    //Adresse Reseau = IP et MASQUE
    const uint32_t network = ip & mask;

    //Adresse Broadcast = IP OU (NON MASQUE)
    const uint32_t broadcast = ip | ~mask;

    //Conversion pour l'affichage
    char buffer[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &network, buffer, INET_ADDRSTRLEN);
    info.networkAddress = buffer;

    inet_ntop(AF_INET, &broadcast, buffer, INET_ADDRSTRLEN);
    info.broadcastAddress = buffer;

    info.maxHosts = static_cast<int>(std::pow(2, 32 - prefix) - 2);
    return info;
}

bool IPTool::areInSameNetwork(const std::string &ip1, const std::string &ip2, int prefix) {
    uint32_t addr1, addr2;
    inet_pton(AF_INET, ip1.c_str(), &addr1);
    inet_pton(AF_INET, ip2.c_str(), &addr2);

    const uint32_t mask = prefixToMask(prefix);

    return (addr1 & mask) == (addr2 & mask);
}


void IPInfo::afficherInfo() const {
   // std::cout << "\t\t~~~~~INFO IP~~~~~~\n";
    std::cout << "Address network : " << networkAddress << "\n";
    std::cout << "Address broadcast : " << broadcastAddress << "\n";
    std::cout << "Max hosts : " << maxHosts << "\n";
}
