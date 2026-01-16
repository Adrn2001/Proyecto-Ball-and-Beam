#ifndef DATALOGGER_H
#define DATALOGGER_H

void datalogger_init(void);
void datalogger_push(float pos, float sp);
float datalogger_get_pos(int index);
float datalogger_get_sp(int index);
int datalogger_get_index(void);

#endif