
#pragma once

struct GLFWwindow;

extern GLFWwindow* window;
// Polled every frame
extern int mouseX;
extern int mouseY;
extern bool mousePressed;

// Set by the callback, consumed by handle_input()
extern bool mouseClicked;
extern bool jumpTapped;
extern bool duckTapped;
extern bool escTapped;

void init_input(); // call once, after the window is created
void assign_input(); // assign the input to the variables when detect mouse or keyboard input

void handle_input_play();
void handle_input_pause();
void handle_input_win();
void handle_input_lose();
void handle_input_home();
void handle_input_settings();

//click to choose a lane 
//then  click to choose a player card 
//  if defense is selected, click to choose a position in the lane 
//if a player is not selevted then the next click would unselect the lane.
