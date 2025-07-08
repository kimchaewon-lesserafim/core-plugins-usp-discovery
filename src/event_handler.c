#include <amxc/amxc.h>
#include <amxc/amxc_macros.h>
#include <amxp/amxp.h>
#include <amxd/amxd_types.h>
#include <amxd/amxd_dm.h>
#include <amxb/amxb.h>

#include <netmodel/common_api.h>

#include <debug/sahtrace.h>
#include <debug/sahtrace_macros.h>

#include "event_handler.h"
#include "usp_discovery.h"

#define ME "usp_discovery"

int setup_subscriptions() {
  int rc = 1;
  {
    amxb_bus_ctx_t *ctx = amxb_be_who_has("DHCPv4Client.");
    when_null_trace(ctx, exit, ERROR,
                    "Cannot get bus context for DHCPv4 client");
    amxd_status_t status = amxb_subscribe(
        ctx, "DHCPv4Client.Client.wan.ReqOption.[Tag == 125].",
        "notification in ['dm:object-changed']", option_125_changed, NULL);
    when_failed_trace(status, exit, ERROR,
                      "Cannot subscribe to 125 DHCPv4 option");
  }
  rc = 2;
  {
    amxb_bus_ctx_t *ctx = amxb_be_who_has("DHCPv6Client.");
    when_null_trace(ctx, exit, ERROR,
                    "Cannot get bus context for DHCPv6 client");
    amxd_status_t status = amxb_subscribe(
        ctx, "DHCPv6Client.Client.wan.ReceivedOption.[Tag == 17].",
        "notification in ['dm:object-changed']", option_17_changed, NULL);
    when_failed_trace(status, exit, ERROR,
                      "Cannot subscribe to 17 DHCPv6 option");
  }
  rc = 0;
exit:
  return rc;
}

static struct DHCPControllerInformation parse_option_125() {
    amxc_var_t *dhcpv4_option_125 =
      netmodel_getDHCPOption("ip-wan", "req", 125, "down");
  SAH_TRACEZ_INFO(ME, "Option 125 is: %s",
                  amxc_var_dyncast(cstring_t, dhcpv4_option_125));
  amxc_var_t *data = GETP_ARG(dhcpv4_option_125, "0.Data");
  struct DHCPControllerInformation dhcp_controller_info;
  memset(&dhcp_controller_info, 0, sizeof(struct DHCPControllerInformation));
  amxc_var_for_each(var, data) {
    uint32_t code = GET_UINT32(var, "Code");
    const char *data = GET_CHAR(var, "Data");
    SAH_TRACEZ_INFO(ME, "Suboption %us: %s", code, data);
    switch(code) {
      case 25:
        dhcp_controller_info.URL = amxc_var_dyncast(cstring_t, var);
        break;
      case 26:
        dhcp_controller_info.ProvisioningCode = amxc_var_dyncast(cstring_t, var);
        break;
      case 27:
        dhcp_controller_info.USPNotifRetryMinimumWaitInterval = amxc_var_dyncast(cstring_t, var);
        break;
      case 28:
        dhcp_controller_info.USPNotifRetryIntervalMultiplier = amxc_var_dyncast(cstring_t, var);
        break;
      case 29:
        dhcp_controller_info.EndpointID = amxc_var_dyncast(cstring_t, var);
        break;
    }
  }
  return dhcp_controller_info;
}
void option_125_changed(const char *const event_name,
                        const amxc_var_t *const event_data, void *const priv) {
  SAH_TRACEZ_NOTICE(ME, "Option 125 changed");
  amxc_var_t *dhcpv4_option_125 = netmodel_getDHCPOption("ip-wan", "req", 125, "down");
  SAH_TRACEZ_INFO(ME, "Option 125 is: %s",
                  amxc_var_dyncast(cstring_t, dhcpv4_option_125));
  struct DHCPControllerInformation parsed_option = parse_option_125();
  
}

void option_17_changed(const char *const event_name,
                       const amxc_var_t *const event_data, void *const priv) {
  SAH_TRACEZ_NOTICE(ME, "Option 17 changed");
}