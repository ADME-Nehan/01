#include <Arduino.h>
#include "MainController.h"

MainController controller;

void setup() {
    controller.coordinateSystem();
}

void loop() {
    controller.manageRuntime();
}
