#ifndef EVENT_HANDLER_H
#define EVENT_HANDLER_H
#include <amxc/amxc.h>

int setup_subscriptions();

void option_125_changed(const char * const event_name,
                     const amxc_var_t * const event_data,
                     void * const priv);

void option_17_changed(const char * const event_name,
                     const amxc_var_t * const event_data,
                     void * const priv);
#endif