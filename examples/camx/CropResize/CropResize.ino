/**
 * Apply crop + resize at the sensor level.
 * Only works with CIF (400x296), SVGA (800x600), UXGA (1600x1200)
 */
#include <espx.h>
#include <espx/camx.h>


void setup() {
    delay(1000);
    Serial.begin(115200);
    Serial.println("Camx example: sensor crop & resize");

    // configure camx through Serial Monitor
    camx.model.xiao();
    camx.pixformat.jpeg();
    camx.quality.base();
    camx.resolution.svga();

    // initialize camx,
    // enter endless loop on error
    camx.begin().raise();

    // configure crop area
    // source frame (width, height): 800x600
    // offset from top-left corner (x, y): 200, 150
    // area (width, height): 400, 300
    // scale: 80% of area (320x240)
    camx.crop.origin(200, 150);
    camx.crop.area(400, 300);
    camx.crop.scale(0.8f);
    // you can also use relative values
    // offset (x, y): 20%, 30% of frame size
    // area (width, height): 50%, 50% of frame size
    // output: 1/3 of area
    // NOTE: not all combination of values work!
    //camx.crop.origin(0.2, 0.3);
    //camx.crop.area(0.5, 0.5);
    //camx.crop.scale(0.34f);
    // apply cropping
    camx.crop();
}


void loop() {
    auto frame = camx.grab();

    if (!frame) {
        Serial.println(frame.failure());
        return;
    }

    Serial.printf(
        "Frame size: %d bytes (%dx%d)\n", 
        frame.length,
        camx.resolution.width,
        camx.resolution.height
    );

    delay(1000);
}