#include "datalogger.h"

#define LOG_SIZE 150

static float pos_log[LOG_SIZE];
static float sp_log[LOG_SIZE];
static int idx = 0;

void datalogger_init(void) {
    idx = 0;
}

void datalogger_push(float pos, float sp) {
    pos_log[idx] = pos;
    sp_log[idx] = sp;
    idx = (idx + 1) % LOG_SIZE;
}

float datalogger_get_pos(int index) {
    return pos_log[index % LOG_SIZE];
}

float datalogger_get_sp(int index) {
    return sp_log[index % LOG_SIZE];
}

int datalogger_get_index(void) {
    return idx;
}