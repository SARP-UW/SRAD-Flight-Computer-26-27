//Temp 

#include "pyro.h"
#include "config.h"
#include "cli.h"

void init_pyro(){}

bool check_continuity(PyroChannel channel){
    return false;
}

void fire_pyro(PyroChannel channel){
    
#ifdef ENABLE_SENSOR_EMULATION
    cli_printf("firing pyros is disabled when sensor emulation is enabled\n");
#endif

}