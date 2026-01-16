#include "wifi_ws.h"
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include "webpage.h"

static float setpoint_cm = 20.0f;

WebServer server(80);
WebSocketsServer webSocket(81);

void onWebSocketEvent(uint8_t num,
                      WStype_t type,
                      uint8_t * payload,
                      size_t length)
{
    if (type == WStype_TEXT)
    {
        float sp = atof((char*)payload);
        if (sp >= 0 && sp <= 40)
        {
            setpoint_cm = sp;
        }
    }
}

void handle_root()
{
    server.send(200, "text/html", webpage_html);
}

/* ESTA FUNCIÓN ES LA QUE FALTABA */
void wifi_ap_init()
{
    WiFi.mode(WIFI_AP);
    WiFi.softAP("BallBeam_PID", "12345678");

    server.on("/", handle_root);
    server.begin();

    webSocket.begin();
    webSocket.onEvent(onWebSocketEvent);
}

void websocket_loop()
{
    server.handleClient();
    webSocket.loop();
}

float get_setpoint()
{
    return setpoint_cm;
}

void set_setpoint(float sp)
{
    setpoint_cm = sp;
}
