#pragma once
#include "Player.h"
#include "ChipManager.h"

class BlackJack
{
public:
    static int GetTotalPoint(const Player& player);
    static bool IsBurst(const Player& player);
    static bool IsBlackJack(const Player& player);
    static bool ShouldDrawCard(const Player& dealer);
    static ChipResult Judge(const Player& player, const Player& dealer);
};
