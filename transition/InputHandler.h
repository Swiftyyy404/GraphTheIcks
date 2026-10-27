
#pragma once

struct GLFWwindow;

extern GLFWwindow* window;
// Polled every frame
extern int mouseX;
extern int mouseY;
extern bool mousePressed;
extern bool keyWPressed;
extern bool keySPressed;
extern bool keyESCPressed;

// Set by the callback, consumed by handle_input()
extern bool mouseClicked; // true until handle_input() uses it

void init_input(); // call once, after the window is created
void assign_input(); // assign the input to the variables when detect mouse or keyboard input
void handle_input(); //decide acton based on the input. if w then jump.

//click to choose a lane 
//then  click to choose a player card 
//  if defense is selected, click to choose a position in the lane 
//if a player is not selevted then the next click would unselect the lane.
