#ifndef USP_DISCOVERY_H
#define USP_DISCOVERY_H

struct DHCPControllerInformation {
    char *URL;
    char *ProvisioningCode;
    char *USPNotifRetryMinimumWaitInterval;
    char *USPNotifRetryIntervalMultiplier;
    char *EndpointID;
};

struct App {
    struct DHCPControllerInformation dhcpv4;
    struct DHCPControllerInformation dhcpv6;
};

extern struct App app;
#endif