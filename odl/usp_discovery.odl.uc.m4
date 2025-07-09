{# find out how many wan interfaces we have #}{% let has_failover = (BDfn.getFailoverInterfaceIndex() != "-1"); let has_cellular_wan = (BDfn.getInterfaceIndex("wan", "cellular") != "-1"); let wan_interfaces=0; for (let Itf in BD.Interfaces) : if (Itf.Upstream == "true" || Itf.DefaultUpstream == "true") : %}{% wan_interfaces++ %}{% endif; endfor; %}    

#include "mod_sahtrace.odl";

%config {
    // Application name
    name = "usp_discovery";

    sahtrace = {
        type = "syslog"
    };

    trace-zones = {
        usp_discovery = 500
    };

    ubus = {
        watch-ubus-events = true,
        register-on-start-event = true
    };

    backend-dir = [ "/usr/bin/mods/usp", "/usr/bin/mods/amxb" ];

    backend-order = [ "usp", "ubus" ];

    NetModelIntfName = "{% (wan_interfaces == 0) ? print("ip-lan") : print("ip-wan") %}";
    UseSingleControllerInstance = false;
    MQTT = {
        AgentReplyTopic = "MQTT_AGENT_REPLY_TOPIC",
        ControllerResponseTopic = "MQTT_CONTROLLER_RESPONSE_TOPIC",
        TransportProtocol = "MQTT_TRANSPORT_PROTOCOL",
        ProtocolVersion = "MQTT_PROTOCOL_VERSION"
    };

    STOMP = {
        AgentControllerDestination = "STOMP_AGENT_CONTROLLER_DST",
        ControllerAgentDestination = "STOMP_CONTROLLER_AGENT_DST",
        ForceNoEncryption = STOMP_FORCE_NO_ENCRYPTION
    };
}

import "${name}.so" as "${name}";

%define {
    entry-point usp_discovery.usp_discovery_main;
}
