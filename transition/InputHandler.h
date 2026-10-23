


int mouseX,  mouseY;
bool mousePressed,
        keyWPressed,
        keySPressed,
        keyESCPressed;

void assign_input(); // assign the input to the variables when detect mouse or keyboard input
void handle_input(); //decide acton based on the input. if w then jump.

//click to choose a lane 
//then  click to choose a player card 
//  if defense is selected, click to choose a position in the lane 
//if a player is not selevted then the next click would unselect the lane.
