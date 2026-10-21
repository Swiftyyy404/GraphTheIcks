class InputHandler {
    int mouse_x, mouse_y;           // location of the mouse
    bool pressed_w, 
         pressed_s,
         mouse_click,
         pressed_esc;

    // set the flags above
    // get the mouse coordinates
    // find out whether W, S, ESC were pressed
    // find out whether the mouse is clicked or not
    void get_input();


    // if W clicked, use a jump action on the players in the selected lanes
    // if mouse is on a lane and mouse is clicked, toogle the selected_lane
    // if mouse is on a lane and mouse is NOT clicked, toogle the hovered_lane
    // if esc is pressed, go to the SETTING state
    // etc..
    void handle_input();
};