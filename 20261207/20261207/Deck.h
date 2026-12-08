#pragma once
#include "Card.h"
#include <vector>
#include <memory>

class Deck
{
private:
    std::vector<std::unique_ptr<Card>> cards;

public:
    void CreateDeck();
    std::unique_ptr<Card> DrawCard();
    int GetCardCount();
};
