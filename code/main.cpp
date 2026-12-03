//main.cpp
#include <iostream>
#include <vector>
#include <unordered_map>
#include <memory>
//#include <FastLED.h>
//#include "freertos/FreeRTOS.h"
//#include "freertos/task.h"
#include "classes/scene.h"
#include "classes/display.h"

//run the code in terminal
//cd "/workspaces/flipdot-game/code/" && g++ main.cpp -o main && "/workspaces/flipdot-game/code/"main

using namespace std;

void debug_inputs(unordered_map<string,int>& actions) {
  string input;
  cin >> input;
  
  string val;
  string typ;
  bool in_val = false;
  for (char c:input) {
    if (c==',') {
      actions[typ]=stoi(val);
      val="";
      typ="";
      in_val=false;
    }
    else if (c==':') {
      in_val=true;
    }
    else if (in_val) {
      val+=c;
    }
    else {
      typ+=c;
    }
  }

}



extern "C" void app_main(void) {


  //init
  bool power_on=true;
  Display screen(64,36);
  unordered_map<string,int> actions ={
    {"a",0}, //either 0 or 1
    {"b",0},
    {"c",0},
    {"d",0},
    {"start",0},
    {"quit",0},
    {"left_stick_x",0}, //range -1 to 1
    {"left_stick_y",0},
    {"right_stick_x",0},
    {"right_stick_y",0},
  };



  unordered_map<string,unique_ptr<Scene>> scenes;
  scenes["main"]=make_unique<MainMenu>();
  scenes["test"]=make_unique<Scene>();
  string scene="main";
  
  //call for the first scene to initialize
  scenes[scene]->enter_scene(screen);
  //main loop
  while (power_on) {
    scenes[scene]->update(screen,actions,scene);
    
    //vTaskDelay(pdMS_TO_TICKS(1000));
    screen.print();
    debug_inputs(actions);
  }
  
}

/*
#define LED_PIN     5       // GPIO pin connected to Data In
#define NUM_LEDS    30      // Total number of LEDs
#define LED_TYPE    WS2812B
#define COLOR_ORDER GRB

CRGB leds[NUM_LEDS];

void setup() {
  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(128); // Set global brightness (0 to 255)
}

void loop() {
  // Set LED 0 to pure Red using RGB values
  leds[0] = CRGB(255, 0, 0);

  // Set LED 1 using a built-in color name
  leds[1] = CRGB::Blue;

  // Adjust global brightness (0 = off, 255 = max)
  FastLED.setBrightness(50);

  // Push the updates to the physical LEDs
  FastLED.show();
  delay(500);
}

*/


int main() {
  app_main();
  return 0;
}