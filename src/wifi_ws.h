#ifndef WIFI_WS_H
#define WIFI_WS_H

void wifi_ap_init();
void websocket_loop();

float get_setpoint();
void set_setpoint(float sp);

#endif
