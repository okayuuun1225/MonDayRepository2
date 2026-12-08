#include "Game.h"
#include "Config.h"

#include <iostream>
#include <limits>
#include <utility>

Game::Game()
{
}

Game::~Game()
{
}

void Game::InitializeGame()
{
    std::cout << "GAMESTART" << std::endl;

    for (int i = 0; i < Config::INITTAL_HAND_COUNT; i++)
    {
        player.AddCard(deck.DrawCard());
        dealer.AddCard(deck.DrawCard());
    }

    player.DisplayCards();
    dealer.DisplayCards();
}

int Game::GetPlayerChoice()
{
    std::cout << "カードを引きますか？(1:引く, 0:引かない): ";
    std::cout << "入力:";

    int choice = 0;
    std::cin >> choice;

    return choice;
}

void Game::PlayerTurn()
{
    std::cout << "PLAYER TURN\n";

    while (true)
    {
        int total = player.GetTotalPoint();

        if (total > Config::BLACKJACK_POINT)
        {
            std::cout << "Burst" << std::endl;
            return;
        }

        int choice = GetPlayerChoice();

        if (std::cin.eof() || std::cin.bad())
        {
            return;
        }

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "無効な入力です。" << std::endl;
            continue;
        }

        if (choice == Config::CHOICE_HIT)
        {
            auto card = deck.DrawCard();

            if (card == nullptr)
            {
                std::cout << "山札が空です。" << std::endl;
                return;
            }

            player.AddCard(std::move(card));
            player.DisplayCards();
        }
        else if (choice == Config::CHOICE_STAND)
        {
            std::cout << "カードを引くことをやめます。\n";
            return;
        }
        else
        {
            std::cout << "数字の入力に誤りがあります。\n";
        }
    }
}

void Game::DealerTurn()
{
    std::cout << "ディーラーのターンです。" << std::endl;

    while (dealer.ShouldDrawCard())
    {
        auto card = deck.DrawCard();

        if (card == nullptr)
        {
            std::cout << "山札が空です。" << std::endl;
            return;
        }

        dealer.AddCard(std::move(card));
        std::cout << "ディーラーがカードを引きました。" << std::endl;
        dealer.DisplayCards();
    }
}

void Game::Juge()
{
    int playerTotal = player.GetTotalPoint();
    int dealerTotal = dealer.GetTotalPoint();

    player.DisplayCards();
    dealer.DisplayCards();
    std::cout << "\n";

    if (playerTotal > Config::BLACKJACK_POINT)
    {
        std::cout << "プレイヤーがバーストしました。ディーラーの勝利です。" << std::endl;
    }
    else if (dealerTotal > Config::BLACKJACK_POINT)
    {
        std::cout << "ディーラーがバーストしました。プレイヤーの勝利です。" << std::endl;
    }
    else if (playerTotal > dealerTotal)
    {
        std::cout << "プレイヤーの勝利です。" << std::endl;
    }
    else if (playerTotal < dealerTotal)
    {
        std::cout << "ディーラーの勝利です。" << std::endl;
    }
    else
    {
        std::cout << "引き分けです。" << std::endl;
    }
}

void Game::Update()
{
    std::cout << "=============================\n";
    std::cout << "=======BLACKJACK START=======\n";
    std::cout << "=============================\n";

    deck.CreateDeck();
    InitializeGame();
    PlayerTurn();

    if (player.GetTotalPoint() <= Config::BLACKJACK_POINT)
    {
        DealerTurn();
    }

    Juge();
}
