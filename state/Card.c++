#include <state/Card.h>

void Card::select() {
    selected = true;
}
void Card::deselect() {
    selected = false;
}
void Card::hover() {
    hovered = true;
}
void Card::unhover() {
    hovered = false;
}