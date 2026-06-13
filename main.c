#include <xc.h>
#include "main_2.h"
#include "matrix_keypad_1.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#define _XTAL_FREQ                                      20000000
unsigned char speed[3];

char event[9][3] =
{
    "ON",
    "NT",
    "G1",
    "G2",
    "G3",
    "G4",
    "G5",
    "GR",
    "CL"
};

unsigned char event_index = 0;

void get_speed(void)
{
    unsigned short sp;

    sp = read_adc(CHANNEL4) / 10.33;

    speed[0] = ((sp / 10) % 10) + '0';
    speed[1] = (sp % 10) + '0';
    speed[2] = '\0';

    can_transmit(SPEED_MSG_ID, speed, 2);
    __delay_ms(80);
}

void get_gear(void)
{
    unsigned char key;
    static unsigned char cols = 0;

    key = read_switches(STATE_CHANGE);

    if(key == 1)
    {
        if(cols == 1)
        {
            event_index = 1;
            cols = 0;
        }
        else if(event_index < 7)
        {
            event_index++;
        }
    }
    else if(key == 2)
    {
        if(cols == 1)
        {
            event_index = 1;
            cols = 0;
        }
        else if(event_index > 0)
        {
            event_index--;
        }
    }
    else if(key == 3)
    {
        event_index = 8;
        cols = 1;
    }

    can_transmit(GEAR_MSG_ID, event[event_index], 2);
    __delay_ms(80);
}

void init_config(void)
{
    init_matrix_keypad();
    init_adc();
    init_can();
}

void main(void)
{
    init_config();

    while(1)
    {
        get_speed();
        get_gear();
    }
}