#pragma once
#include "Card.h"
#include <vector>
#include <memory>

class Player
{
private:
    std::vector<std::unique_ptr<Card>> hands;

public:
    void AddCard(std::unique_ptr<Card> card);
    void DisplayCards() const;
    int GetTotalPoint() const;
    int GetCardCount() const;
    void ClearHands();
    const std::vector<std::unique_ptr<Card>>& GetHands() const;
};
