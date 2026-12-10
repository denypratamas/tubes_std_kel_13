#include "balatro.h"

namespace {
    
    bool isNodeInJokerList(JokerList L, adrJoker target) {
    adrJoker current = L.first;

    while (current != nullptr) {
        if (current == target) {
            return true;
        }
        current = current->next;
    }

    return false;
}

    const char* jokerEffectName(JokerEffect effect) {
    switch (effect) {
        case ADD_CHIPS:
            return "ADD_CHIPS";
        case ADD_MULT:
            return "ADD_MULT";
        case MULTIPLY_MULT:
            return "MULTIPLY_MULT";
        default:
            return "UNKNOWN_EFFECT";
    }
}


}