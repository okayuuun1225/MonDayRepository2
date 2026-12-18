#include "BlackJack.h"
#include "Config.h"

// 手札の合計点数を取得する
int BlackJack::GetTotalPoint(const Player& player)
{
    int total = 0;
    int aceCount = 0;

    for (const auto& card : player.GetHands())
    {
        total += card->GetPoint();

        if (card->GetIsAce())
        {
            aceCount++;
        }
    }

    while (aceCount > 0 && total + (Config::ACE_POINT_ELEVEN - Config::ACE_POINT_ONE)
        <= Config::BLACKJACK_POINT)
    {
        total += Config::ACE_POINT_ELEVEN - Config::ACE_POINT_ONE;
        aceCount--;
    }

    return total;
}

// バースト判定
bool BlackJack::IsBurst(const Player& player)
{
    return GetTotalPoint(player) > Config::BLACKJACK_POINT;
}

// ブラックジャック判定
bool BlackJack::IsBlackJack(const Player& player)
{
    return player.GetCardCount() == Config::INITTAL_HAND_COUNT
        && GetTotalPoint(player) == Config::BLACKJACK_POINT;
}

bool BlackJack::ShouldDrawCard(const Player& dealer)
{
    return GetTotalPoint(dealer) <= Config::DEALER_DRAW_LIMIT;
}

// 勝敗判定
ChipResult BlackJack::Judge(const Player& player, const Player& dealer)
{
    if (IsBlackJack(player) && IsBlackJack(dealer))
    {
        return ChipResult::Draw;
    }
    else if (IsBlackJack(player))
    {
        return ChipResult::BlackJack;
    }
    else if (IsBlackJack(dealer) || IsBurst(player))
    {
        return ChipResult::Lose;
    }
    else if (IsBurst(dealer))
    {
        return ChipResult::Win;
    }

    int playerTotal = GetTotalPoint(player);
    int dealerTotal = GetTotalPoint(dealer);

    if (playerTotal > dealerTotal)
    {
        return ChipResult::Win;
    }
    else if (playerTotal < dealerTotal)
    {
        return ChipResult::Lose;
    }

    return ChipResult::Draw;
}
