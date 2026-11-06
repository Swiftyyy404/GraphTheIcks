#include <state/Card.h>

Card::Card(int _cost) {
    cost = _cost;
}

int Card::getCost() const {
    return cost;
}

void Card::updateBuyable(int coins, bool allowed) {
    buyable = allowed && coins >= cost;
    if (!buyable) {
        deselect();
        unhover();
    }
}

void Card::select() {
    if (buyable) selected = true;
}
void Card::deselect() {
    selected = false;
}
void Card::hover() {
    if (buyable) hovered = true;
}
void Card::unhover() {
    hovered = false;
}
