### To compile:

```sh
cmake --build build --target OpenGLStarter
```

### To run:

```powershell
.\build\OpenGLStarter.exe
```

written by wissam (without ai wallahy)

im writing this as i go so some new information will be added every now and then

# This is a readme file for the team to read

please make sure you understand every detail in this file before continuing with the project

## The game model will be represented as states & transitions

### For example:

We are currently at State:

```text
S = {
    coins = 30
    current_time = 0.4s
    current_wave = 2
    Players = // list of players and their coordinates
    Enemies = // list of enemies and their coordinates
    Arrows = // list of arrows and their coordinates
    selected_lane = // lanes we have selected
    coin_positions = // list of coordinates of coins
        .
        .
        .
}
```

**Our state should hold all the information we need to be able to draw a frame**

So the high level idea of the code will look something like this:

```text
while (true) {
    S <- get_current_state()
    render(S)

    wait for input or the tick time:

    S <- new state depending on the input
}
```

## The question becomes is that given that we are at a state S, how do we then transition

### Here are some examples for the transitions:

#### If no input:

Next state will be the same as the last, except for the players  
Update players coordinates a little to the right  
Update enemy coordinates a little to the left

#### If some player is at the same coordinate as a coin

Next state will be without that coin, and with an incremented coin count

etc...
