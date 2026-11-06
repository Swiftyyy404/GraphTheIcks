#pragma once

#include <state/Card.h>
#include <State.h>

Card::Card(int _cost) {
    cost = _cost;
}

int Card::getCost() const {
    return cost;
}

void Card::setBuyable(bool b) {
    buyable = b;
}

bool Card::isBuyable() {
    return buyable && coin_count >= cost;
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
