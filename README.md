# `usp_discovery`

TR-369 standard specifies [use of DHCP options for USP controller discovery](https://usp.technology/specification/index.htm#sec:dhcp-options-for-controller-discovery), the `usp_discovery` is a service intended to support USP controller discovery using those options, received from the gateway. Both DHCPv4 and DHCPv6 are supported:

| Encapsulated Option             | DHCPv4 Option 125 | DHCPv6 Option 17 | Parameter in the Device:2 Data Model                              |
|---------------------------------|-------------------|:----------------:|-------------------------------------------------------------------|
|   URL or FQDN of the Controller |         25        |        25        | Dependent on MTP                                                  |
|               Provisioning code |         26        |        26        | Device.LocalAgent.Controller.{i}.ProvisioningCode                 |
| USP retry minimum wait interval |         27        |        27        | Device.LocalAgent.Controller.{i}.USPNotifRetryMinimumWaitInterval |
|   USP retry interval multiplier |         28        |        28        | Device.LocalAgent.Controller.{i}.USPNotifRetryIntervalMultiplier  |
|   Endpoint ID of the Controller |         29        |        29        | Device.LocalAgent.Controller.{i}.EndpointID                       |

*Note:* DHCPv6 have higher priority than DHCPv4, if both DHCP methods provide USP controller information, the DHCPv6 would be preferred. 

## MTP support

### WebSocket
`usp_discovery` has first-class WebSocket MTP support meaning that no additional configuration is needed for that component.
WebSocket URI may have two forms:
* `ws://...` for unencrypted WebSocket communications
* `wss://...` for encrypted WebSocket communications

### MQTT
`usp_discovery` has MQTT MTP support also, it is enabled via `CONFIG_USP_DISCOVERY_SUPPORT_MQTT_MTP` config option
Additional config options for MQTT MTP:
* `CONFIG_USP_DISCOVERY_MQTT_AGENT_REPLY_TOPIC` MQTT agent-reply topic, default to `/usp/controller` (required for MQTT to work)
* `CONFIG_USP_DISCOVERY_MQTT_CONTROLLER_RESPONSE_TOPIC` MQTT controller-response topic 
* `CONFIG_USP_DISCOVERY_MQTT_TRANSPORT_PROTOCOL` MQTT transport protocol (e.g. 'TCP/IP' or 'TLS', see `Device.MQTT.Capabilities.TransportProtocolSupported`)
* `CONFIG_USP_DISCOVERY_MQTT_PROTOCOL_VERSION` MQTT protocol version ('3.1', '3.1.1.' or '5.0', see `Device.MQTT.Capabilities.ProtocolVersionsSupported`)

MQTT URI may have two forms:
* `mqtt://...` for unencrypted MQTT communications
* `mqtts://...` for encrypted MQTT communications

### STOMP
Additionally, STOMP is also supported by the `usp_discovery`, the support is enabled by the `CONFIG_USP_DISCOVERY_SUPPORT_STOMP_MTP` config option
Additional config options for STOMP MTP:
* `CONFIG_USP_DISCOVERY_STOMP_AGENT_CONTROLLER_DST`, STOMP controller destination, default to `/usp/controller` (required for STOMP to work)
* `CONFIG_USP_DISCOVERY_STOMP_CONTROLLER_AGENT_DST` STOMP agent's destination
* `CONFIG_USP_DISCOVERY_STOMP_FORCE_NO_ENCRYPTION` whether encryption is disabled for STOMP
