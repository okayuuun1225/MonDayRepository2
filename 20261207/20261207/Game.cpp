#include "Game.h"
#include "Config.h"
#include "BlackJack.h"

#include <iostream>
#include <limits>
#include <utility>

// ゲームの初期化
Game::Game() : chipManager(Config::CHIP_START_COUNT)
{
}

Game::~Game()
{
}

bool Game::BetChips()
{
    // 正しい枚数が入力されるまで繰り返す
    while (true)
    {
        std::cout << "所持チップ: " << chipManager.GetChips() << "枚\n";
        std::cout << "賭けるチップの枚数: ";

        // 賭ける枚数を入力する
        int betChips;
        std::cin >> betChips;

        // 入力が終了した場合
        if (std::cin.eof() || std::cin.bad())
        {
            return false;
        }

        // 数字以外が入力された場合
        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "数字を入力してください。\n";
            continue;
        }

        // 所持チップより多い枚数や0以下は賭けられない
        if (!chipManager.PlaceBet(betChips))
        {
            std::cout << "1枚以上、所持チップ以下で入力してください。\n";
            continue;
        }

        // 正常にチップを賭けられた
        return true;
    }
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

        if (total >= Config::BLACKJACK_POINT)
        {
            if (BlackJack::IsBurst(player))
            {
                std::cout << "Burst" << std::endl;
            }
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
    player.DisplayCards();
    dealer.DisplayCards();
    std::cout << "\n";

    ChipResult result = BlackJack::Judge(player, dealer);

    switch (result)
    {
    case ChipResult::Win:
        std::cout << "プレイヤーの勝利です。" << std::endl;
        break;
    case ChipResult::BlackJack:
        std::cout << "ブラックジャック！プレイヤーの勝利です。" << std::endl;
        break;
    case ChipResult::Draw:
        std::cout << "引き分けです。" << std::endl;
        break;
    case ChipResult::Lose:
        std::cout << "ディーラーの勝利です。" << std::endl;
        break;
    }

    chipManager.Settle(result);
}

void Game::Update()
{
    std::cout << "=============================\n";
    std::cout << "=======BLACKJACK START=======\n";
    std::cout << "=============================\n";

    // チップがなくなるまでゲームを繰り返す
    while (!chipManager.IsGameOver())
    {
        if (!BetChips())
        {
            return;
        }

        player.ClearHands();
        dealer.ClearHands();
        deck.CreateDeck();
        InitializeGame();

        // 初期手札でブラックジャックなら勝敗判定へ
        if (!BlackJack::IsBlackJack(player) && !BlackJack::IsBlackJack(dealer))
        {
            PlayerTurn();

            if (std::cin.eof() || std::cin.bad())
            {
                return;
            }

            if (!BlackJack::IsBurst(player))
            {
                DealerTurn();
            }
        }

        Juge();
        std::cout << "所持チップ: " << chipManager.GetChips() << "枚\n";
    }

    std::cout << "ゲーム終了" << std::endl;
}
