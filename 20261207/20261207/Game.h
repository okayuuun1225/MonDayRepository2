#pragma once
#include "Deck.h"
#include "Delaer.h"
#include "Player.h"
#include "ChipManager.h"

class Game
{
private:
    Deck deck;
    Delaer dealer;
    Player player;

    ChipManager chipManager;
    bool BetChips();

    void InitializeGame();
    void PlayerTurn();
    void DealerTurn();
    void Juge();

public:
    Game();
    ~Game();

    void Update();
    int GetPlayerChoice();
};
