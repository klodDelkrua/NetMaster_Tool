//
// Created by lcdelcroix on 30/03/2026.
//

#ifndef NETMASTER_TOOL_IPTOOL_H
#define NETMASTER_TOOL_IPTOOL_H

#include <string>
#include <arpa/inet.h>

struct IPInfo {
    std::string networkAddress;
    std::string broadcastAddress;
    int maxHosts;

    void afficherInfo() const;
};

class IPTool {
public:
    static uint32_t prefixToMask(const int prefix) {
        if (prefix == 0) return 0;
        return htonl(~((1 << (32 - prefix)) - 1));
    }

    static IPInfo calculateSubnet(const std::string& ipStr, int prefix);
    static bool areInSameNetwork(const std::string& ip1, const std::string& ip2, int prefix);
};


#endif //NETMASTER_TOOL_IPTOOL_H