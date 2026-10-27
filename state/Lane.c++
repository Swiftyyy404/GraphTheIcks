#include <state/Lane.h>

void Lane::select() {
    selected = true;
}
void Lane::deselect() {
    selected = false;
}
void Lane::hover() {
    hovered = true;
}
void Lane::unhover() {
    hovered = false;
}