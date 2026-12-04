#include <thread>
#include "config.h"
#include "engine/engine.h"
#include "cli/cli.h"


int main(){
    Engine engine;
    Cli cli;
    cli.cameraPos = &engine.cameraPos;
    cli.lightPos = &engine.lightPos;
    cli.lightColor = &engine.lightColor;
    std::thread(&Cli::run, &cli).detach();
    engine.run();
    return 0;
}