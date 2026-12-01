#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#include "functions.h"

volatile sig_atomic_t running = 1;

static void signal_handler(int sig)
{
    (void)sig;
    running = 0;
}

int main()
{
    signal(SIGTSTP, signal_handler);
    signal(SIGINT, signal_handler);


    int file = setup();
    if(file < 0)    return EXIT_FAILURE;

    
    while(running)
    {
        int adc0 = read_potentiometer(0);
        if(adc0 < 0)    continue;
        int adc1 = read_potentiometer(1);
        if(adc1 < 0)    continue;
        int adc2 = read_potentiometer(2);
        if(adc2 < 0)    continue;
        int adc3 = read_potentiometer(3);
        if(adc3 < 0)    continue;

        
        servo_write(file, 0, adc0);
        servo_write(file, 4, adc1);
        servo_write(file, 8, adc2);
        servo_write(file, 12, adc3);

        usleep(20000);
    }

    close(file);
    puts("\nAplicacao encerrada.");
    return EXIT_SUCCESS;
}