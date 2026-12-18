#include "Deck.h"
#include "Config.h"
#include "Card.h"

#include <memory>
#include <algorithm>
#include <random>
#include <utility>

void Deck::CreateDeck()
{
    cards.clear();
    for (int suit = 0; suit < Config::SUIT_COUNT; suit++)
    {
        for (int rank = 1; rank <= Config::CARD_COUNT_PER_SUIT; rank++)
        {
            std::string name = Config::SUIT_NAMES[suit];
            int point = rank;

            bool isAce = false;

            if (rank == Config::ACE_RANK)
            {
                name += "のA";
                point = Config::ACE_POINT_ONE;
                isAce = true;
            }
            else if (rank >= Config::JACK_RANK)
            {
                if (rank == Config::JACK_RANK)
                {
                    name += "のJ";
                }
                else if (rank == Config::QUEEN_RANK)
                {
                    name += "のQ";
                }
                else if (rank == Config::KING_RANK)
                {
                    name += "のK";
                }

                point = Config::FACE_CARD_POINT;
            }
            else
            {
                name += "の" + std::to_string(rank);
            }

            cards.push_back(std::make_unique<Card>(name, point, isAce));
        }
    }

    std::random_device rd;
    std::mt19937 engine(rd());
    std::shuffle(cards.begin(), cards.end(), engine);
}

std::unique_ptr<Card> Deck::DrawCard()
{
    if (cards.empty())
    {
        return nullptr;
    }

    auto card = std::move(cards.back());
    cards.pop_back();
    return card;
}

int Deck::GetCardCount()
{
    return static_cast<int>(cards.size());
}
