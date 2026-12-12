#ifndef MODE_H
#define MODE_H

typedef enum {
    ACTIVE_MODE = 1U,
    STANDBY_MODE = 0U
}MODE_Type_t;


void active_mode();
void standby_mode();

#endif