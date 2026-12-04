#include "config.h"
#include "engine/engine.h"
#include "cli/cli.h"


int main(){
    Engine engine;
    Cli cli;
    cli.run();
    engine.run();
    return 0;
}